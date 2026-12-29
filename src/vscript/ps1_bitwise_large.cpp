// Source Engine vscript: SQVM::BW_OP and SQVM::NEG_OP implementations.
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

// @decomp va=0x141098df0 symbol=Bitwise_141098DF0 status=cleaned name=SQVM::BW_OP subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Bitwise_141098DF0(VM* vm, u32 op, Object& result, const Object& a, const Object& b)
{
    int left = a.integer;
    int right = b.integer;
    if (a.type == 0x05000002 && b.type == 0x05000002)
    {
        switch (op)
        {
        case 0: SetInt_140B1D230(result, left & right); break;
        case 2: SetInt_140B1D230(result, left | right); break;
        case 3: SetInt_140B1D230(result, left ^ right); break;
        case 4: SetInt_140B1D230(result, left << right); break;
        case 5: SetInt_140B1D230(result, left >> right); break;
        case 6: SetInt_140B1D230(result, static_cast<u32>(left) >> right); break;
        default:
            Raise_1410833A0(vm, "internal vm error bitwise op failed");
            return false;
        }
        return true;
    }
    Raise_1410833A0(vm, "bitwise op between '%s' and '%s'", TypeName_140B2BD50(a.type), TypeName_140B2BD50(b.type));
    return false;
}

// @decomp va=0x14109a9f0 symbol=Negate_14109A9F0 status=cleaned name=SQVM::NEG_OP subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Negate_14109A9F0(VM* vm, Object& result, const Object& a)
{
    switch (static_cast<int>(a.type))
    {
    case 0x05000002:
        SetInt_140B1D230(result, -a.integer);
        return true;
    case 0x05000004:
        SetFloat_140B1D280(result, -a.number);
        return true;
    case 0x40000:
        result.SetVectorType();
        result.x = -a.x;
        result.y = -a.y;
        result.z = -a.z;
        return true;
    default:
        Raise_1410833A0(vm, "attempt to negate a %s", TypeName_140B2BD50(a.type));
        return false;
    }
}
