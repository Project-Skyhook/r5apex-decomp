#include "tier0/memalloc.h"
#include <intrin.h>
#include <new>
#include "tier0/platform.h"
#include <string.h>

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

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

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
    void* type;
    int start, end, slot, flags;

    FORCEINLINE Local& operator=(const Local& src)
    {
        name = static_cast<const Object&>(src.name);
        type = src.type;
        start = src.start;
        slot = src.slot;
        end = src.end;
        flags = src.flags;
        return *this;
    }
};

extern "C" u64 g_ByContext_14D4F3900[];
extern "C" u64 g_Allocated_14D4F38F8;
struct List
{
    int context;
    Local* base;
    u32 count, capacity;

    FORCEINLINE void Append(const Local& value)
    {
        if (capacity <= count)
        {
            unsigned n = 2 * count;
            n = n ? n : 4;
            auto old = base;
            unsigned bytes = unsigned(n * sizeof(Local));
            unsigned oldBytes = unsigned(capacity * sizeof(Local));

            g_ByContext_14D4F3900[context] += size_t(bytes) - oldBytes;
            g_Allocated_14D4F38F8 += size_t(bytes) - oldBytes;
            auto mem = MemAlloc_Get();
            base = static_cast<Local*>(mem->ReallocImpl(old, bytes));
            capacity = n;

        }
        _ReadBarrier();
        auto entry = new (base + count++) Local;
        *entry = value;
    }
};

struct Compiler
{
    byte pad[0x4320];
    List stack;
    byte reserved[0x4408 - 0x4338];
    int instructions;
    byte extra[0x4430 - 0x440c];
    List locals;
};
extern "C" void SQFuncState_PopLocal(Compiler*);
}

// @decomp va=0x1410858b0 symbol=PopLocals_1410858B0 status=cleaned name=SQFuncState::SetStackSize subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void PopLocals_1410858B0(Compiler* __restrict state, int top)
{
    for (int i = int(state->stack.count); i > top; --i)
    {
        Local value;
        value = state->stack.base[state->stack.count - 1];
        if (value.name.type != 0x01000001)
        {
            value.end = state->instructions - 1;
            value.flags = -1;
            state->locals.Append(value);
        }
        SQFuncState_PopLocal(state);
    }
}
