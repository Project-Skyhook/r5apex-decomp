// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine vscript: Multiply implementation.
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
