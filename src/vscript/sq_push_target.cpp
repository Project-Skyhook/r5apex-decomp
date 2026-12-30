#include <cstring>
#include <intrin.h>
#include <new>
#include "tier0/platform.h"

namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    RefCounted* ref;
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr(const ObjectPtr& other) : Object{0x01000001, 0, nullptr}
    {
        *this = static_cast<const Object&>(other);
    }

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Local
{
    ObjectPtr name;
    alignas(8) byte metadata[8];
    u32 start, end;
    int index;
    int slot;
    FORCEINLINE Local(const Local& other, const void* storage, const int& input) : name(other.name)
    {
        std::memcpy(metadata, storage, sizeof(metadata));
        index = input;
        start = other.start;
        end = other.end;
        slot = other.slot;
    }
    FORCEINLINE Local() : start(0), end(0), slot(-1) {}
};

static_assert(sizeof(Local) == 40, "Local slot layout");

template<class T>
struct Vector
{
    int context;
    T* data;
    u32 count;
    u32 capacity;
    FORCEINLINE T& Top() { return data[count - 1]; }
    FORCEINLINE void Pop() { data[--count].~T(); }
};
struct State
{
    byte pad[0x4320];
    Vector<Local> locals;
    Vector<int> targets;
    Vector<int> free;
    int maxStack;
    byte reserved[0x9c];
    u32 position;
};
extern "C" void* Resize_14108D990(void*, u32, u32, int);

extern "C" void Push_141083240(Vector<int>*, const int* __restrict);
extern "C" void Error_141084F60(State*, const char*, ...);

static FORCEINLINE int AllocStack(State* state, bool force, const int& requestedTarget)
{
    auto& free = state->free;
    auto& locals = state->locals;
    if (free.count && !force)
    {
        u32 index = free.data[free.count - 1];
        locals.data[index].slot = -1;
        --free.count;
        return index;
    }
    u32 index = locals.count;
    Local local;
    // A temporary slot has no bound local. Copy only the object representation
    // of its reserved storage, which has no defined value at this point.
    alignas(8) byte reserved[8];
    if (locals.capacity <= locals.count)
    {
        u32 requested = locals.count * 2;
        u32 capacity = requested ? requested : 4;
        locals.data = static_cast<Local*>(Resize_14108D990(
            locals.data, locals.capacity * sizeof(Local), capacity * sizeof(Local), locals.context));
        locals.capacity = capacity;
    }
    new (&locals.data[locals.count++]) Local(local, &reserved, requestedTarget);
    if (locals.count > state->maxStack)
    {
        if (state->maxStack > 255)
            Error_141084F60(state, "internal compiler error: too many locals");
        state->maxStack = locals.count;
    }
    return index;
}
}

// @decomp va=0x141085560 symbol=PushTarget_141085560 status=cleaned name=SQFuncState::PushTarget subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int PushTarget_141085560(State* state, int target)
{
    int result = target;
    if (target >= 0)
    {
        Push_141083240(&state->targets, &target);
        return result;
    }
    int index = AllocStack(state, target == -2, target);
    target = index;
    Push_141083240(&state->targets, &target);
    return index;
}
