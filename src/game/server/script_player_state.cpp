// @decomp-flags /fp:precise
// Server script bindings mutating player state fields and numeric amounts.
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptPlayerState
{
struct Value
{
    u32 type, extra;
    union { int integer; float number; void* object; };
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
};

struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
extern "C" bool SQ_GetNetEntity_1410586E0(VM*, u8**);
extern "C" void SQ_ReportNetError_141055B50(void*, VM*);

static FORCEINLINE bool NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
    {
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
        return true;
    }
    return false;
}

static FORCEINLINE int Finish(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_ReportNetError_141055B50(shared->errorHandler, vm);
    return -1;
}
extern "C" void UpdateState_140B55190(u8*, bool);

template<int State, bool force>
static FORCEINLINE int SetState(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8* flag = entity + 0x170e;
    if (*flag != State)
    {
        if (NetworkStateChanged(flag - 0x170e))
            entity = receiver;
        *flag = State;
    }
    int* state = reinterpret_cast<int*>(entity + 0x1704);
    if (*state != State)
    {
        if (NetworkStateChanged(reinterpret_cast<u8*>(state) - 0x1704))
            entity = receiver;
        *state = State;
        float* amount = reinterpret_cast<float*>(entity + 0x1708);
        if (*amount != -1.0f)
        {
            if (NetworkStateChanged(reinterpret_cast<u8*>(amount) - 0x1708))
                entity = receiver;
            *amount = -1.0f;
        }
        UpdateState_140B55190(entity, force);
    }
    return Finish(vm);
}

template<int State, bool force>
static FORCEINLINE int SetStateAndAmount(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8* flag = entity + 0x170e;
    if (*flag != State)
    {
        if (NetworkStateChanged(flag - 0x170e))
            entity = receiver;
        *flag = State;
    }
    float* amount = reinterpret_cast<float*>(entity + 0x1708);
    bool equal = *amount == -1.0f;
    int* state = reinterpret_cast<int*>(entity + 0x1704);
    int old = *state;
    if (*state != State || !equal)
    {
        if (old != State)
        {
            if (NetworkStateChanged(reinterpret_cast<u8*>(state) - 0x1704))
                entity = receiver;
            *state = State;
        }
        if (*amount != -1.0f)
        {
            if (NetworkStateChanged(reinterpret_cast<u8*>(amount) - 0x1708))
                entity = receiver;
            *amount = -1.0f;
        }
        UpdateState_140B55190(entity, force);
    }
    return Finish(vm);
}
}
using namespace ScriptPlayerState;

// @decomp va=0x140e79140 symbol=SQ_SetState_140E79140 status=cleaned name=SQ_SetState_140E79140 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetState_140E79140(VM* vm)
{
    return SetState<0, false>(vm);
}

// @decomp va=0x140e79270 symbol=SQ_SetState_140E79270 status=cleaned name=SQ_SetState_140E79270 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetState_140E79270(VM* vm)
{
    return SetState<1, false>(vm);
}

// @decomp va=0x140e79400 symbol=SQ_SetStateAndAmount_140E79400 status=cleaned name=SQ_SetStateAndAmount_140E79400 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetStateAndAmount_140E79400(VM* vm)
{
    return SetStateAndAmount<0, false>(vm);
}

// @decomp va=0x140e79550 symbol=SQ_SetStateAndAmount_140E79550 status=cleaned name=SQ_SetStateAndAmount_140E79550 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetStateAndAmount_140E79550(VM* vm)
{
    return SetStateAndAmount<0, true>(vm);
}

// @decomp va=0x140e796a0 symbol=SQ_SetStateAndAmount_140E796A0 status=cleaned name=SQ_SetStateAndAmount_140E796A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetStateAndAmount_140E796A0(VM* vm)
{
    return SetStateAndAmount<1, false>(vm);
}

// @decomp va=0x140e797e0 symbol=SQ_SetStateAndAmount_140E797E0 status=cleaned name=SQ_SetStateAndAmount_140E797E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetStateAndAmount_140E797E0(VM* vm)
{
    return SetStateAndAmount<1, true>(vm);
}
