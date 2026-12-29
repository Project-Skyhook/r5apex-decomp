// Particles: client and server implementations for submit string.
#include "tier0/platform.h"

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    u32 type, padding;
    Ref* ref;

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct Shared
{
    u8 pad[0x4258];
    void* target;
};
struct VM
{
    u8 pad[0x58];
    Value* args;
    Shared* shared;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
extern "C" void SubmitString_140B29370(void*, const char*);
extern "C" void SubmitString_140B296E0(void*, const char*);

static FORCEINLINE const char* StringArgument(VM* vm)
{
    const char* result = "";
    Value* arg = &vm->args[1];
    if (u32(arg->type) != 0x08000010)
    {
        Value tmp;
        tmp.type = 0x01000001;
        tmp.padding = 0;
        tmp.ref = nullptr;
        SQVM_Throw_14109AED0(vm, arg, &tmp);
        SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", tmp.Text());
        if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
            tmp.ref->Release();
    }
    else
        result = arg->Text();
    return result;
}
}

// @decomp va=0x140b24440 symbol=SubmitString_140B24440 status=cleaned name=SubmitString subsys=particles
extern "C" DECOMP_NOINLINE int SubmitString_140B24440(VM* vm)
{
    void* target = vm->shared->target;
    SubmitString_140B29370(target, StringArgument(vm));
    return 0;
}

// @decomp va=0x140b24500 symbol=SubmitString_140B24500 status=cleaned name=SubmitString subsys=particles
extern "C" DECOMP_NOINLINE int SubmitString_140B24500(VM* vm)
{
    void* target = vm->shared->target;
    SubmitString_140B296E0(target, StringArgument(vm));
    return 0;
}

