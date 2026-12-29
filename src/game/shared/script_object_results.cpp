// Squirrel native thunks returning object/entity query results.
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

extern "C" Variant* GetObject_140981F70(void*, Variant*);

// @decomp va=0x1409c11f0 symbol=ScriptReadObject_1409C11F0 status=cleaned name=ScriptReadObject_1409C11F0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_1409C11F0(VM* vm)
{
    return Read<GetObject_140981F70>(vm);
}

extern "C" Variant* GetObject_14097F910(void*, Variant*);

// @decomp va=0x1409c20d0 symbol=ScriptReadObject_1409C20D0 status=cleaned name=ScriptReadObject_1409C20D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_1409C20D0(VM* vm)
{
    return Read<GetObject_14097F910>(vm);
}

extern "C" Variant* GetObject_14097F860(void*, Variant*);

// @decomp va=0x1409c21a0 symbol=ScriptReadObject_1409C21A0 status=cleaned name=ScriptReadObject_1409C21A0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_1409C21A0(VM* vm)
{
    return Read<GetObject_14097F860>(vm);
}

extern "C" Variant* GetObject_14097F6E0(void*, Variant*);

// @decomp va=0x1409c23d0 symbol=ScriptReadObject_1409C23D0 status=cleaned name=ScriptReadObject_1409C23D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_1409C23D0(VM* vm)
{
    return Read<GetObject_14097F6E0>(vm);
}

extern "C" Variant* GetObject_14097F600(void*, Variant*);

// @decomp va=0x1409c24a0 symbol=ScriptReadObject_1409C24A0 status=cleaned name=ScriptReadObject_1409C24A0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_1409C24A0(VM* vm)
{
    return Read<GetObject_14097F600>(vm);
}

extern "C" Variant* GetObject_14097AC30(void*, Variant*);

// @decomp va=0x1409c3a60 symbol=ScriptReadObject_1409C3A60 status=cleaned name=ScriptReadObject_1409C3A60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_1409C3A60(VM* vm)
{
    return Read<GetObject_14097AC30>(vm);
}

extern "C" Variant* GetObject_140A55A60(void*, Variant*);

// @decomp va=0x140a654e0 symbol=ScriptReadObject_140A654E0 status=cleaned name=ScriptReadObject_140A654E0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_140A654E0(VM* vm)
{
    return Read<GetObject_140A55A60>(vm);
}

extern "C" Variant* GetObject_140A552D0(void*, Variant*);

// @decomp va=0x140a65990 symbol=ScriptReadObject_140A65990 status=cleaned name=ScriptReadObject_140A65990 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_140A65990(VM* vm)
{
    return Read<GetObject_140A552D0>(vm);
}

extern "C" Variant* GetObject_140A54F50(void*, Variant*);

// @decomp va=0x140a65b40 symbol=ScriptReadObject_140A65B40 status=cleaned name=ScriptReadObject_140A65B40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_140A65B40(VM* vm)
{
    return Read<GetObject_140A54F50>(vm);
}

extern "C" Variant* GetObject_1410188A0(void*, Variant*);

// @decomp va=0x1410255d0 symbol=ScriptReadObject_1410255D0 status=cleaned name=ScriptReadObject_1410255D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_1410255D0(VM* vm)
{
    return Read<GetObject_1410188A0>(vm);
}

extern "C" Variant* GetObject_141018300(void*, Variant*);

// @decomp va=0x141025ac0 symbol=ScriptReadObject_141025AC0 status=cleaned name=ScriptReadObject_141025AC0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptReadObject_141025AC0(VM* vm)
{
    return Read<GetObject_141018300>(vm);
}
