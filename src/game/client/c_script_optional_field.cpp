#include <intrin.h>
#include "tier0/platform.h"

namespace
{

struct Value { u32 type; };
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 pad[8];
    int hasError;
};
struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Argument
{
    u32 type;
    u32 component;
    union
    {
        char* string;
        float number;
        int integer;
        SQRefCounted* ref;
        u64 raw;
    };
    const char* Text() const { return string + 0x40; }
};
static_assert(sizeof(Argument) == 0x10, "Argument size");

struct VM
{
    u8 reserved[0x58];
    Argument* args;
    SharedState* shared;
    u8 pad68[0x10];
    u32 top;
    u8 pad7c[0x0c];
    Argument* stack;
};

struct Variant { Value* object; u32 count; u16 flags; u16 type; };

extern "C"
{
    void HandleError_141055B50(void*, VM*);
    void PushObject_141059A60(VM*, Variant*);
    void ReleaseObject_140B34440(void*, Value*);
    void FreeValue_14117FCF0(Value*, u64);

    Variant* ReadField2Opt_140787130(Variant*, const Argument*, const char*);
}

static FORCEINLINE int PushResult(VM* vm, const Variant* result)
{
    alignas(16) Variant arg = *result;
    PushObject_141059A60(vm, &arg);
    if (arg.type == 0x23)
    {
        Value* old = arg.object;
        if (old && (arg.flags & 2))
        {
            if (old->type & 0x08000000)
                ReleaseObject_140B34440(reinterpret_cast<u8*>(vm->shared) + 0x4050, old);
            _ReadWriteBarrier();
            if (arg.flags & 1)
                FreeValue_14117FCF0(old, 8);
        }
    }
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

}

extern "C" {

// @decomp va=0x1407ad940 symbol=Script_ReadOptionalField status=cleaned name=Script_ReadOptionalField subsys=client_entities
DECOMP_NOINLINE int Script_ReadOptionalField(VM* vm)
{
    Variant result;
    const Variant* output;
    {
        const Argument* __restrict args = vm->args;
        Argument first = args[1];
        const char* key = args[2].Text();
        output = ReadField2Opt_140787130(&result, first.type == 0x01000001u ? nullptr : &first, key);
    }
    return PushResult(vm, output);
}
}
