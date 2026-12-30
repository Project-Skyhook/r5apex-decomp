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
    // Only named locals use the source information and index.
    union { void* info; };
    u32 start, end;
    union { int index; };
    int slot;

    FORCEINLINE Local() : start(0), end(0), slot(-1) {}
};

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
    u32 maxStack;
    byte reserved[0x9c];
    u32 position;
};
extern "C" void* Resize_14108D990(void*, u32, u32, int);

extern "C" void Error_141084F60(State*, const char*, ...);

static FORCEINLINE void PopLocal(State* state)
{
    auto& locals = state->locals;
    auto& free = state->free;
    Local& local = state->locals.Top();
    if (local.slot >= 0)
    {
        state->locals.data[u32(free.Top())].slot = local.slot;
        free.data[u32(local.slot)] = free.Top();
        free.Pop();
    }
    u32 count = state->locals.count;
    _ReadBarrier();
    locals.count = count - 1;
    state->locals.data[count - 1].~Local();
}

}

// @decomp va=0x141085360 symbol=SQFuncState_PopLocal status=cleaned name=SQFuncState::PopLocal subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQFuncState_PopLocal(State* state)
{
    PopLocal(state);
}

// @decomp va=0x1410856e0 symbol=PopTarget_1410856E0 status=cleaned name=SQFuncState::PopTarget subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int PopTarget_1410856E0(State* state)
{
    int target = state->targets.Top();
    state->targets.Pop();
    auto& locals = state->locals;
    auto& free = state->free;
    if (target > 0 && locals.data[u32(target)].name.type == 0x01000001)
    {
        locals.data[u32(target)].slot = free.count;
        if (free.capacity <= free.count)
        {
            u32 size = free.count * 2;
            u32 requested = size ? size : 4;
            free.data = static_cast<int*>(Resize_14108D990(
                free.data, free.capacity * sizeof(int), requested * sizeof(int), free.context));
            free.capacity = requested;
        }
        new (&free.data[free.count++]) int(target);
        while (state->locals.Top().slot >= 0)
            PopLocal(state);
    }
    return target;
}

// @decomp va=0x141085f60 symbol=SQFuncState_PushLocalVariable status=cleaned name=SQFuncState::PushLocalVariable subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int SQFuncState_PushLocalVariable(State* state, const Object* name, void* info)
{
    int index = state->locals.count;
    Local local;
    if (name->type & 0x08000000u)
        ++name->ref->refs;
    local.index = state->locals.count;
    local.info = info;
    _ReadBarrier();
    static_cast<Object&>(local.name) = *name;
    local.start = state->position;
    local.slot = -1;
    local.end = 0;
    if (state->locals.capacity <= state->locals.count)
    {
        u32 size = state->locals.count * 2;
        u32 requested = size ? size : 4;
        state->locals.data = static_cast<Local*>(Resize_14108D990(
            state->locals.data, state->locals.capacity * sizeof(Local), requested * sizeof(Local), state->locals.context));
        state->locals.capacity = requested;
    }
    new (&state->locals.data[state->locals.count++]) Local(local);
    if (state->locals.count > state->maxStack)
        state->maxStack = state->locals.count;
    return index;
}

// @decomp va=0x141085410 symbol=AllocStack_141085410 status=cleaned name=SQFuncState::AllocStack subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int AllocStack_141085410(State* state, bool force)
{
    auto& free = state->free;
    if (free.count && !force)
    {
        u32 index = free.data[free.count - 1];
        state->locals.data[index].slot = -1;
        --free.count;
        return index;
    }
    u32 index = state->locals.count;
    Local local;
    if (state->locals.capacity <= state->locals.count)
    {
        u32 requested = state->locals.count * 2;
        u32 capacity = requested ? requested : 4;
        state->locals.data = static_cast<Local*>(Resize_14108D990(
            state->locals.data, state->locals.capacity * sizeof(Local), capacity * sizeof(Local), state->locals.context));
        state->locals.capacity = capacity;
    }
    new (&state->locals.data[state->locals.count++]) Local(local);
    unsigned current = state->locals.count;

    int limit = static_cast<volatile State*>(state)->maxStack;
    if (current > _mm_cvtsi128_si32(_mm_cvtsi32_si128(limit)))
    {
        if (limit > 255)
        {
            Error_141084F60(state, "internal compiler error: too many locals");
            current = state->locals.count;
        }
        state->maxStack = current;
    }
    return index;
}
