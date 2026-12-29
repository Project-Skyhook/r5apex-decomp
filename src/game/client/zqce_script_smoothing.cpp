// Client script bindings: vector and float smoothing helpers.
#include <intrin.h>
#include "tier0/platform.h"

namespace ClientQueryObject
{
struct Value { u32 type; };
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 pad[8];
    int hasError;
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
    };

    float Float() const
    {
        return type == 0x05000004 ? number : static_cast<float>(integer);
    }
    const char* Text() const { return string + 0x40; }
};

struct VM
{
    u8 reserved[0x58];
    Argument* args;
    SharedState* shared;
};

extern "C" void HandleError_141055B50(void*, VM*);
struct Variant { Value* object; u32 count; u16 flags; u16 type; };
extern "C" void PushObject_141059A60(VM*, Variant*);
extern "C" void ReleaseObject_140B34440(void*, Value*);
extern "C" void FreeValue_14117FCF0(Value*, u64);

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

using namespace ClientQueryObject;

extern "C" Variant* SmoothVector_1408CCA90(Variant*, const void*, const void*, const void*, float, float);
extern "C" Variant* SmoothFloat_1408CC720(Variant*, float, float, float, float, float);

// @decomp va=0x1408f6620 symbol=ScriptSmoothVector_1408F6620 status=cleaned name=ScriptSmoothVector subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSmoothVector_1408F6620(VM* vm)
{
    Variant result;
    return PushResult(vm, SmoothVector_1408CCA90(&result, &vm->args[1].component, &vm->args[2].component,
                            &vm->args[3].component, vm->args[4].Float(), vm->args[5].Float()));
}

// @decomp va=0x1408f6720 symbol=ScriptSmoothFloat_1408F6720 status=cleaned name=ScriptSmoothFloat subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptSmoothFloat_1408F6720(VM* vm)
{
    Variant result;
    return PushResult(vm, SmoothFloat_1408CC720(&result, vm->args[1].Float(), vm->args[2].Float(),
                            vm->args[3].Float(), vm->args[4].Float(), vm->args[5].Float()));
}
