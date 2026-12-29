// Server script read weapon, script read setting, script smooth vector, and related helpers.
#include <intrin.h>
#include "tier0/platform.h"

namespace ServerQueryObject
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

extern "C" bool GetReceiver_1410586E0(VM*, void**);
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

using namespace ServerQueryObject;

extern "C" Variant* ReadWeapon_140C48310(Variant*, const char*);

// @decomp va=0x140c82e90 symbol=ScriptReadWeapon_140C82E90 status=cleaned name=ScriptReadWeapon subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptReadWeapon_140C82E90(VM* vm)
{
    Variant result;
    return PushResult(vm, ReadWeapon_140C48310(&result, vm->args[1].Text()));
}

extern "C" Variant* ReadSetting_140C47B00(Variant*, const char*, const char*);

// @decomp va=0x140c83170 symbol=ScriptReadSetting_140C83170 status=cleaned name=ScriptReadSetting subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptReadSetting_140C83170(VM* vm)
{
    Variant result;
    return PushResult(vm, ReadSetting_140C47B00(&result, vm->args[1].Text(), vm->args[2].Text()));
}

extern "C" Variant* SmoothVector_140C5C300(Variant*, const void*, const void*, const void*, float, float);

// @decomp va=0x140c837b0 symbol=ScriptSmoothVector_140C837B0 status=cleaned name=ScriptSmoothVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptSmoothVector_140C837B0(VM* vm)
{
    Variant result;
    return PushResult(vm, SmoothVector_140C5C300(&result, &vm->args[1].component, &vm->args[2].component,
                            &vm->args[3].component, vm->args[4].Float(), vm->args[5].Float()));
}

extern "C" Variant* SmoothFloat_140C5BF90(Variant*, float, float, float, float, float);

// @decomp va=0x140c838b0 symbol=ScriptSmoothFloat_140C838B0 status=cleaned name=ScriptSmoothFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptSmoothFloat_140C838B0(VM* vm)
{
    Variant result;
    return PushResult(vm, SmoothFloat_140C5BF90(&result, vm->args[1].Float(), vm->args[2].Float(),
                            vm->args[3].Float(), vm->args[4].Float(), vm->args[5].Float()));
}
