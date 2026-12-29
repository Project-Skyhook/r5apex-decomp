// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine vscript: Subtract, Divide, and Modulo implementations.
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
