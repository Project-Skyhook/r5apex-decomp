// Server script bindings returning object/handle query results.
#include <intrin.h>
#include "tier0/platform.h"

namespace ScriptObject
{
struct Value { u32 type; };
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 pad[8];
    int hasError;
};
struct VM
{
    u8 reserved[0x60];
    SharedState* shared;
};

extern "C" bool GetReceiver_1410586E0(VM*, void**);
extern "C" void HandleError_141055B50(void*, VM*);
struct Variant { Value* object; u32 count; u16 flags; u16 type; };
extern "C" void PushObject_141059A60(VM*, Variant*);
extern "C" void ReleaseObject_140B34440(void*, Value*);
extern "C" void FreeValue_14117FCF0(Value*, u64);

template<Variant* (*ReadObject)(void*, Variant*)>
static FORCEINLINE int Read(VM* vm)
{
    void* entity;
    if (!GetReceiver_1410586E0(vm, &entity))
        return -1;
    Variant temp;
    alignas(16) Variant arg = *ReadObject(entity, &temp);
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

using namespace ScriptObject;

extern "C" Variant* GetObject_140B61430(void*, Variant*);

// @decomp va=0x140d144e0 symbol=ScriptReadObject_140D144E0 status=cleaned name=ScriptReadObject_140D144E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptReadObject_140D144E0(VM* vm)
{
    return Read<GetObject_140B61430>(vm);
}

extern "C" Variant* GetObject_140B612D0(void*, Variant*);

// @decomp va=0x140d145b0 symbol=ScriptReadObject_140D145B0 status=cleaned name=ScriptReadObject_140D145B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptReadObject_140D145B0(VM* vm)
{
    return Read<GetObject_140B612D0>(vm);
}

extern "C" Variant* GetObject_140E0D2C0(void*, Variant*);

// @decomp va=0x140e68030 symbol=ScriptReadObject_140E68030 status=cleaned name=ScriptReadObject_140E68030 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptReadObject_140E68030(VM* vm)
{
    return Read<GetObject_140E0D2C0>(vm);
}

extern "C" Variant* GetObject_140BF6640(void*, Variant*);

// @decomp va=0x140e70b00 symbol=ScriptReadObject_140E70B00 status=cleaned name=ScriptReadObject_140E70B00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptReadObject_140E70B00(VM* vm)
{
    return Read<GetObject_140BF6640>(vm);
}
