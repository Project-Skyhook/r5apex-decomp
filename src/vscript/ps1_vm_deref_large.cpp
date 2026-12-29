// Source Engine vscript: DerefInc implementation.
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

struct VM;
extern "C" bool Get_1410A1780(VM*, Object&, Object&, ObjectPtr&, bool, bool);
extern "C" void IndexError_1410834B0(VM*, Object&, Object&);
extern "C" bool ArithOp_141098F20(VM*, int, ObjectPtr&, const Object&, const Object&);
extern "C" void Set_1410A1C90(VM*, Object&, Object&, const Object&, bool);
}

// @decomp va=0x14109c1a0 symbol=DerefInc_14109C1A0 status=cleaned name=DerefInc subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool DerefInc_14109C1A0(VM* vm, int op, Object& self, Object& key, const Object& rhs)
{
    ObjectPtr value;
    if (!Get_1410A1780(vm, self, key, value, false, true))
    {
        IndexError_1410834B0(vm, self, key);
        return false;
    }

    ObjectPtr result;
    if (!ArithOp_141098F20(vm, op, result, value, rhs))
        return false;
    Set_1410A1C90(vm, self, key, result, true);
    return true;
}
