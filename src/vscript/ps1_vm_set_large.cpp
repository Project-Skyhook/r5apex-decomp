// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine vscript: SQVM::Set implementation.
#include <intrin.h>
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
    union { RefCounted* ref; int integer; float number; };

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

    FORCEINLINE ObjectPtr(RefCounted* value, u32 tag) 
    {
        ref = value;
        type = tag;
        flags = 0;
        ++ref->refs;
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
    byte data[0x58];
    Object* base;
    byte stack[0x88];
    RefCounted* root;
};
struct Table : RefCounted
{
    byte data[0x30];
    RefCounted* delegate;
};
struct Array : RefCounted
{
    byte data[0x38];
    Object* elements;
    int size;
};
extern "C" void Assign_140B1D2D0(Object*, const Object&);
extern "C" bool TableSet_140B37A00(RefCounted*, const Object&, const Object&);
extern "C" bool InstanceSet_141061470(RefCounted*, const Object&, const Object&);

static FORCEINLINE bool SetArray(Array* array, int i, const Object& value)
{
    if (i < 0 || i >= array->size)
        return false;
    Assign_140B1D2D0(&array->elements[unsigned(i)], value);
    return true;
}
}

// @decomp va=0x1410a1c90 symbol=Set_1410A1C90 status=cleaned name=SQVM::Set subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Set_1410A1C90(VM* vm, const Object& self, const Object& key, const Object& value, bool fallback)
{
    switch (self.type)
    {
    case 0x0a000020:
        if (TableSet_140B37A00(self.ref, key, value))
            return true;
        if (RefCounted* delegate = static_cast<Table*>(self.ref)->delegate)
        {
            if (Set_1410A1C90(vm, ObjectPtr(delegate, 0x0a000020), key, value, false))
                return true;
        }
        break;
    case 0x0a008000:
    case 0x0a400000:
        if (InstanceSet_141061470(self.ref, key, value))
            return true;
        break;
    case 0x08000040:
        if (key.type == 0x05000002)
            return SetArray(static_cast<Array*>(self.ref), key.integer, value);
        if (key.type == 0x05000004)
        {
            int i = int(key.number);
            if (float(i) == key.number)
                return SetArray(static_cast<Array*>(self.ref), i, value);
            Raise_1410833A0(vm, "Cannot index %s with fractional float %g", TypeName_140B2BD50(self.type), key.number);
        }
        else
            Raise_1410833A0(vm, "Cannot index %s with %s", TypeName_140B2BD50(self.type), TypeName_140B2BD50(key.type));
        return false;
    case 0x08200000:
        Raise_1410833A0(vm, "Cannot index structs at runtime; declare the type of this variable");
        return false;
    default:
        Raise_1410833A0(vm, "Cannot set properties on a %s", TypeName_140B2BD50(self.type));
        return false;
    }
    if (fallback && vm->base->ref == self.ref && vm->base->type == self.type && vm->base->flags == self.flags)
        return TableSet_140B37A00(vm->root, key, value);
    return false;
}
