// Source Engine vscript: SQVM::NewSlot implementation.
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

struct VM
{
    byte state[0x60];
    void* shared;
};
struct Class : RefCounted
{
    byte state[0xb8];
    bool locked;
};
extern "C" bool AddMember_141068110(Class*, void*, const Object&, const Object&, bool);
extern "C" void ToString_14109AED0(VM*, const Object&, ObjectPtr&);
extern "C" void Insert_140B37490(RefCounted*, const Object&, const Object&);
}

// @decomp va=0x1410a21c0 symbol=NewSlot_1410A21C0 status=cleaned name=SQVM::NewSlot subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool NewSlot_1410A21C0(VM* vm, Object& self, const Object& key, const Object& value, bool isStatic)
{
    if (key.type == 0x01000001)
    {
        Raise_1410833A0(vm, "null cannot be used as index");
        return false;
    }
    switch (static_cast<int>(self.type))
    {
    case 0x0a000020:
        Insert_140B37490(self.ref, key, value);
        break;
    case 0x08004000:
        if (!AddMember_141068110(static_cast<Class*>(self.ref), vm->shared, key, value, isStatic))
        {
            if (static_cast<Class*>(self.ref)->locked)
            {
                Raise_1410833A0(vm, "trying to modify a class that has already been instantiated");
                return false;
            }
            ObjectPtr name;
            ToString_14109AED0(vm, key, name);
            Raise_1410833A0(vm, "the property '%s' already exists", reinterpret_cast<const char*>(name.ref) + 0x40);
            return false;
        }
        break;
    case 0x0a008000:
    case 0x0a400000:
        Raise_1410833A0(vm, "class instances do not support the new slot operator");
        return false;
    case 0x08200000:
        Raise_1410833A0(vm, "Cannot create new slots on structs at runtime; use '=', or use a table if you need to dynamically add properties");
        return false;
    case 0x08000040:
        Raise_1410833A0(vm, "cannot create new slots in arrays; use = instead of <-", TypeName_140B2BD50(self.type));
        return false;
    default:
        Raise_1410833A0(vm, "cannot create new slots in type %s", TypeName_140B2BD50(self.type));
        return false;
    }
    return true;
}
