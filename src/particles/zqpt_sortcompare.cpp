// Compares two Squirrel objects using either default ordering or a user-supplied comparator closure.
#include "tier0/platform.h"

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        float number;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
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

struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    ObjectPtr lastError;

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }
};
extern "C" void Raise_1410833A0(VM*, const char*, ...);
extern "C" byte Compare_14109AAE0(VM*, const ObjectPtr&, const ObjectPtr&, int*);
extern "C" int Call_141065280(VM*, int, int, int);
extern "C" void Miles_SetStackSize_1410641B0(VM*, int);
}

// The array slot in the comparator ABI is unused. Only the two elements are read.
// @decomp va=0x140b20340 symbol=SortCompare_140B20340 status=cleaned name=SortCompare subsys=particles
extern "C" DECOMP_NOINLINE bool SortCompare_140B20340(VM* vm, void*, const ObjectPtr& a,
    const ObjectPtr& b, int index, int* result)
{
    if (index < 0)
        return Compare_14109AAE0(vm, a, b, result) != 0;
    int count = vm->top - vm->bottom;
    vm->Push(vm->base[index - 1]);
    vm->Push(vm->root);
    vm->Push(a);
    vm->Push(b);
    if (Call_141065280(vm, 3, 1, 0) < 0)
    {
        if (vm->lastError.type != 0x8000010)
            Raise_1410833A0(vm, "compare func failed");
        return false;
    }
    ObjectPtr& value = vm->stack[vm->top - 1];
    if (value.type & 0x4000000)
        *result = value.type == 0x5000004 ? int(value.number) : value.integer;
    Miles_SetStackSize_1410641B0(vm, count);
    return true;
}
