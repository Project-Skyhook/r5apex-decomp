// Source Engine vscript: SQVM::DeleteSlot implementation.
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

    FORCEINLINE ObjectPtr(RefCounted* value, u32 tag) : Object{tag, 0, value}
    {
        ++value->refs;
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
struct VM;
extern "C" void Raise_1410833A0(VM*, const char*, ...);

static DECOMP_NOINLINE const char* TypeName_140B2BD50(s32 nType)
{
    switch (nType)
    {
    case 0x00000000: return "var";
    case 0x00040000: return "vector";
    case 0x01000001: return "null";
    case 0x01000008: return "bool";
    case 0x04000000: return "float or int";
    case 0x05000002: return "int";
    case 0x05000004: return "float";
    case 0x08000010: return "string";
    case 0x08000040: return "array";
    case 0x08000100: return "function";
    case 0x08000200: return "function";
    case 0x08000400: return "asset";
    case 0x08001000: return "thread";
    case 0x08002000: return "function";
    case 0x08004000: return "class";
    case 0x08010000: return "weakref";
    case 0x08080000: return "unimplemented function";
    case 0x08100000: return "structdef";
    case 0x08200000: return "struct instance";
    case 0x0a000020: return "table";
    case 0x0a000080: return "userdata";
    case 0x00000800: return "userdata";
    case 0x0a008000: return "instance";
    case 0x0a400000: return "entity";
    default: return nullptr;
    }
}

extern "C" __declspec(noalias) bool Lookup_140B373C0(RefCounted*, const Object&, ObjectPtr&);
extern "C" void Remove_140B36B60(RefCounted*, const Object&);
extern "C" void IndexError_1410834B0(VM*, const Object&, const Object&);
}

// @decomp va=0x1410a2380 symbol=DeleteSlot_1410A2380 status=cleaned name=SQVM::DeleteSlot subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool DeleteSlot_1410A2380(VM* vm, ObjectPtr self, ObjectPtr key, ObjectPtr& result)
{
    switch (static_cast<int>(self.type))
    {
    case 0x0a000020:
    case 0x0a000080:
    case 0x0a008000:
    case 0x0a400000:
    {
        ObjectPtr value;
        if (self.type == 0x0a000020)
        {
            if (Lookup_140B373C0(self.ref, key, value))
            {
                Remove_140B36B60(self.ref, key);
                result = static_cast<const Object&>(value);
                return true;
            }
            IndexError_1410834B0(vm, self, key);
            return false;
        }
        Raise_1410833A0(vm, "cannot delete a slot from %s", TypeName_140B2BD50(self.type));
        return false;
    }
    default:
        Raise_1410833A0(vm, "attempt to delete a slot from a %s", TypeName_140B2BD50(self.type));
        return false;
    }
}
