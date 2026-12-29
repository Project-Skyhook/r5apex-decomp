// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from ps1_arithmetic_large.cpp ---
namespace src_u0 {
// Source Engine vscript: Subtract, Divide, and Modulo implementations.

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
    union
    {
        struct { u32 type; float x, y, z; };
        struct
        {
            u32 tag, flags;
            union
            {
                RefCounted* ref;
                int integer;
                float number;
            };
        };
    };

    FORCEINLINE void SetVectorType()
    {
        u32 old = type;
        type = 0x40000;
        if ((old & 0x08000000) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM;
extern "C" void SetInt_140B1D230(Object&, int);
extern "C" double Fmod_1412018CC(double, double);
extern "C" void SetFloat_140B1D280(Object&, float);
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
}

// @decomp va=0x141099580 symbol=Subtract_141099580 status=cleaned name=Subtract subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Subtract_141099580(VM* vm, Object& result, const Object& a, const Object& b)
{
    if (a.type & b.type & 0x04000000)
    {
        if (a.type == 0x05000002)
        {
            if (b.type == 0x05000002)
            {
                SetInt_140B1D230(result, a.integer - b.integer);
                return true;
            }
            SetFloat_140B1D280(result, a.integer - b.number);
            return true;
        }
        if (b.type == 0x05000002)
        {
            SetFloat_140B1D280(result, a.number - b.integer);
            return true;
        }
        SetFloat_140B1D280(result, a.number - b.number);
        return true;
    }
    if (a.type == 0x40000 && b.type == 0x40000)
    {
        result.SetVectorType();
        result.x = a.x - b.x;
        result.y = a.y - b.y;
        result.z = a.z - b.z;
        return true;
    }
    Raise_1410833A0(vm, "arith op %c between '%s' and '%s'", '-', TypeName_140B2BD50(a.type), TypeName_140B2BD50(b.type));
    return false;
}

// @decomp va=0x141099900 symbol=Divide_141099900 status=cleaned name=Divide subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Divide_141099900(VM* vm, Object& result, const Object& a, const Object& b)
{
    if (a.type & b.type & 0x04000000)
    {
        if (a.type == 0x05000002)
        {
            if (b.type == 0x05000002)
            {
                if (!b.integer)
                {
                    Raise_1410833A0(vm, "division by zero");
                    return false;
                }
                SetInt_140B1D230(result, a.integer / b.integer);
                return true;
            }
            SetFloat_140B1D280(result, a.integer / b.number);
            return true;
        }
        if (b.type == 0x05000002)
        {
            SetFloat_140B1D280(result, a.number / b.integer);
            return true;
        }
        SetFloat_140B1D280(result, a.number / b.number);
        return true;
    }
    if (a.type == 0x40000 && (b.type & 0x04000000))
    {
        result.SetVectorType();
        float scale = b.type == 0x05000002 ? static_cast<float>(b.integer) : b.number;
        if (scale == 0.0f)
        {
            Raise_1410833A0(vm, "division by zero");
            return false;
        }
        scale = 1.0f / scale;
        result.x = a.x * scale;
        result.y = a.y * scale;
        result.z = a.z * scale;
        return true;
    }
    Raise_1410833A0(vm, "arith op %c between '%s' and '%s'", '/', TypeName_140B2BD50(a.type), TypeName_140B2BD50(b.type));
    return false;
}

// @decomp va=0x141099aa0 symbol=Modulo_141099AA0 status=cleaned name=Modulo subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Modulo_141099AA0(VM* vm, Object& result, const Object& a, const Object& b)
{
    if (a.type & b.type & 0x04000000)
    {
        if (a.type == 0x05000002)
        {
            if (b.type == 0x05000002)
            {
                if (!b.integer)
                {
                    Raise_1410833A0(vm, "modulo by zero");
                    return false;
                }
                SetInt_140B1D230(result, a.integer % b.integer);
            }
            else
                SetFloat_140B1D280(result, static_cast<float>(Fmod_1412018CC(a.integer, b.number)));
        }
        else if (b.type == 0x05000002)
            SetFloat_140B1D280(result, static_cast<float>(Fmod_1412018CC(a.number, b.integer)));
        else
            SetFloat_140B1D280(result, static_cast<float>(Fmod_1412018CC(a.number, b.number)));
        return true;
    }
    Raise_1410833A0(vm, "arith op %c between '%s' and '%s'", '%', TypeName_140B2BD50(a.type), TypeName_140B2BD50(b.type));
    return false;
}
} // namespace src_u0

// --- Merged from ps1_multiply_large.cpp ---
namespace src_u1 {
// Source Engine vscript: Multiply implementation.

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
    union
    {
        struct { u32 type; float x, y, z; };
        struct
        {
            u32 tag, flags;
            union
            {
                RefCounted* ref;
                int integer;
                float number;
            };
        };
    };

    FORCEINLINE void SetVectorType()
    {
        u32 old = type;
        type = 0x40000;
        if ((old & 0x08000000) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM;
extern "C" void SetInt_140B1D230(Object&, int);
extern "C" double Fmod_1412018CC(double, double);
extern "C" bool Concat_14109B490(VM*, const Object&, const Object&, Object&);
extern "C" void SetFloat_140B1D280(Object&, float);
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
}

// @decomp va=0x1410996f0 symbol=Multiply_1410996F0 status=cleaned name=Multiply subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Multiply_1410996F0(VM* vm, Object& result, const Object& a, const Object& b)
{
    if (a.type & b.type & 0x04000000)
    {
        if (a.type == 0x05000002)
        {
            int lhs = a.integer;
            if (b.type == 0x05000002)
            {
                SetInt_140B1D230(result, static_cast<const volatile Object&>(b).integer * lhs);
                return true;
            }
            SetFloat_140B1D280(result, lhs * b.number);
            return true;
        }
        else if (b.type == 0x05000002)
        {
            SetFloat_140B1D280(result, b.integer * a.number);
            return true;
        }
        SetFloat_140B1D280(result, static_cast<const volatile Object&>(b).number * a.number);
        return true;
    }
    if (a.type == 0x40000 && (b.type & 0x04000000))
    {
        result.SetVectorType();
        float scale = b.type == 0x05000002 ? static_cast<float>(b.integer) : b.number;
        result.x = a.x * scale;
        result.y = a.y * scale;
        result.z = a.z * scale;
        return true;
    }
    if (b.type == 0x40000 && (a.type & 0x04000000))
    {
        result.SetVectorType();
        float scale = a.type == 0x05000002 ? static_cast<float>(a.integer) : a.number;
        result.x = b.x * scale;
        result.y = b.y * scale;
        result.z = b.z * scale;
        return true;
    }
    Raise_1410833A0(vm, "arith op %c between '%s' and '%s'", '*', TypeName_140B2BD50(a.type), TypeName_140B2BD50(b.type));
    return false;
}
} // namespace src_u1

// --- Merged from ps1_vm_set_large.cpp ---
namespace src_u2 {
// Source Engine vscript: SQVM::Set implementation.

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
} // namespace src_u2
