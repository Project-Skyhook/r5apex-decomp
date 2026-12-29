// Client script read weapon, script read setting, script smooth vector, and related helpers.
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

extern "C" Variant* ReadWeapon_1408B41C0(Variant*, const char*);
extern "C" Variant* ReadSetting_1408B3990(Variant*, const char*, const char*);

// @decomp va=0x1408f5a40 symbol=ScriptReadWeapon_1408F5A40 status=cleaned name=sub_1408f5a40 subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptReadWeapon_1408F5A40(VM* vm)
{
    Variant result;
    return PushResult(vm, ReadWeapon_1408B41C0(&result, vm->args[1].Text()));
}

// @decomp va=0x1408f5d20 symbol=ScriptReadSetting_1408F5D20 status=cleaned name=sub_1408f5d20 subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptReadSetting_1408F5D20(VM* vm)
{
    Variant result;
    return PushResult(vm, ReadSetting_1408B3990(&result, vm->args[1].Text(), vm->args[2].Text()));
}
