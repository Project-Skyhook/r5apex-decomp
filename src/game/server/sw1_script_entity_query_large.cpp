// Server script entity query.
#include <intrin.h>
#include "tier0/platform.h"

namespace ServerKeyFields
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

using namespace ServerKeyFields;

extern "C" Variant* ReadEntity_140C352F0(Variant*, void*);
extern "C" void* GetEntity_141056980(VM*, Argument*, void*);
extern "C" byte g_EntityClass_1423A29D0;

// @decomp va=0x140c87240 symbol=ScriptEntityQuery_140C87240 status=cleaned name=ScriptEntityQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntityQuery_140C87240(VM* vm)
{
    Variant result;
    void* entity;
    {
        Argument arg = vm->args[1];
        entity = GetEntity_141056980(vm, &arg, &g_EntityClass_1423A29D0);
    }
    return PushResult(vm, ReadEntity_140C352F0(&result, entity));
}
