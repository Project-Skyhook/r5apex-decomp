// Source Engine vscript: PostInc implementation.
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
    union
    {
        RefCounted* ref;
        int integer;
        float number;
    };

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
extern "C" const char* TypeName_140B2BD50(u32);
extern "C" void Raise_1410833A0(VM*, const char*, ...);
extern "C" void Set_1410A1C90(VM*, Object&, Object&, const Object&, bool);
}

// @decomp va=0x14109c500 symbol=PostInc_14109C500 status=cleaned name=PostInc subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool PostInc_14109C500(VM* vm, ObjectPtr& original, Object& self, Object& key, int step)
{
    ObjectPtr value;
    if (!Get_1410A1780(vm, self, key, original, false, true))
    {
        IndexError_1410834B0(vm, self, key);
        return false;
    }
    if (original.type == 0x05000002)
    {
        value.flags = 0;
        value.type = 0x05000002;
        value.integer = original.integer + step;
    }
    else if (original.type == 0x05000004)
    {
        value.flags = 0;
        value.type = 0x05000004;
        value.number = original.number + step;
    }
    else
    {
        Raise_1410833A0(vm, "Cannot increment or decrement %s", TypeName_140B2BD50(original.type));
        return false;
    }
    Set_1410A1C90(vm, self, key, value, true);
    return true;
}
