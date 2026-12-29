// @decomp-flags /fp:precise
// Server script bindings updating networked entity flags, floats, and state fields.
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptFieldUpdates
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
extern "C" void UpdateValue_140CCCCA0(u8*);
extern "C" void Refresh_140B4E700(u8*);
extern "C" void Prepare_140CC91B0(u8*);
extern "C" void RaiseValue_140D0C0C0(u8*, int);
extern "C" void UpdateState_140B55190(u8*, bool);
}
using namespace ScriptFieldUpdates;

// @decomp va=0x140d14900 symbol=SQ_SetAndRaiseValue_140D14900 status=cleaned name=SQ_SetAndRaiseValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetAndRaiseValue_140D14900(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* arg = vm->args + 1;
    int value = arg->type == 0x5000002 ? arg->integer : static_cast<int>(arg->number);
    u8* entity = receiver;
    int* field = reinterpret_cast<int*>(entity + 0xabc);
    if (*field != value)
    {
        if (NetworkStateChanged(reinterpret_cast<u8*>(field) - 0xabc))
            entity = receiver;
        *field = value;
    }
    if (*reinterpret_cast<int*>(entity + 0xab8) < *field)
        RaiseValue_140D0C0C0(entity, *field);
    return Finish(vm);
}

// @decomp va=0x140d178c0 symbol=SQ_SetPairedFloat_140D178C0 status=cleaned name=SQ_SetPairedFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetPairedFloat_140D178C0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* arg = vm->args + 1;
    float value = arg->type == 0x5000004 ? arg->number : static_cast<float>(arg->integer);
    u8* entity = receiver;
    *reinterpret_cast<float*>(entity + 0x5bc) = value;
    float& field = *reinterpret_cast<float*>(entity + 0x5c4);
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140d21810 symbol=SQ_SetAndRefreshFloat_140D21810 status=cleaned name=SQ_SetAndRefreshFloat_140D21810 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetAndRefreshFloat_140D21810(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* arg = vm->args + 1;
    float value = arg->type == 0x5000004 ? arg->number : static_cast<float>(arg->integer);
    u8* entity = receiver;
    float* field = reinterpret_cast<float*>(entity + 0xff4);
    if (*field != value)
    {
        if (NetworkStateChanged(reinterpret_cast<u8*>(field) - 0xff4))
            entity = receiver;
        *field = value;
    }
    UpdateValue_140CCCCA0(entity);
    Refresh_140B4E700(entity);
    return Finish(vm);
}

// @decomp va=0x140d21990 symbol=SQ_SetAndRefreshFloat_140D21990 status=cleaned name=SQ_SetAndRefreshFloat_140D21990 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetAndRefreshFloat_140D21990(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* arg = vm->args + 1;
    float value = arg->type == 0x5000004 ? arg->number : static_cast<float>(arg->integer);
    u8* entity = receiver;
    float* field = reinterpret_cast<float*>(entity + 0xff4);
    if (*field != value)
    {
        if (NetworkStateChanged(reinterpret_cast<u8*>(field) - 0xff4))
            entity = receiver;
        *field = value;
    }
    UpdateValue_140CCCCA0(entity);
    return Finish(vm);
}

// @decomp va=0x140d22e70 symbol=SQ_EnableEntityFlag_140D22E70 status=cleaned name=SQ_EnableEntityFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_EnableEntityFlag_140D22E70(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    Prepare_140CC91B0(entity);
    if (entity[0xdc2] != 1)
    {
        NetworkStateChanged(entity);
        entity[0xdc2] = 1;
    }
    return Finish(vm);
}

// @decomp va=0x140e686a0 symbol=SQ_ClearFlag_140E686A0 status=cleaned name=SQ_ClearFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearFlag_140E686A0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* arg = vm->args + 1;
    int bit = arg->type == 0x5000002 ? arg->integer : static_cast<int>(arg->number);
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xb5c);
    u32 value = field & ~(1 << bit);
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e68750 symbol=SQ_SetFlag_140E68750 status=cleaned name=SQ_SetFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetFlag_140E68750(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* arg = vm->args + 1;
    int bit = arg->type == 0x5000002 ? arg->integer : static_cast<int>(arg->number);
    u8* entity = receiver;
    u32& field = *reinterpret_cast<u32*>(entity + 0xb5c);
    u32 value = field | (1 << bit);
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
    return Finish(vm);
}

// @decomp va=0x140e787b0 symbol=SQ_ResetEntityFlags_140E787B0 status=cleaned name=SQ_ResetEntityFlags subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ResetEntityFlags_140E787B0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    u8* first = entity + 0x6d44;
    if (*first)
    {
        if (NetworkStateChanged(first - 0x6d44))
            entity = receiver;
        *first = 0;
    }
    u8* second = entity + 0x6d45;
    if (*second)
    {
        if (NetworkStateChanged(second - 0x6d45))
            entity = receiver;
        *second = 0;
    }
    entity[0x6d54] = 0;
    return Finish(vm);
}

// @decomp va=0x140e78ff0 symbol=SQ_ChangeState_140E78FF0 status=cleaned name=SQ_ChangeState_140E78FF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ChangeState_140E78FF0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    int* state = reinterpret_cast<int*>(entity + 0x1704);
    if (*state != 0)
    {
        if (NetworkStateChanged(reinterpret_cast<u8*>(state) - 0x1704))
            entity = receiver;
        *state = 0;
        UpdateState_140B55190(entity, true);
    }
    return Finish(vm);
}

// @decomp va=0x140e790a0 symbol=SQ_ChangeState_140E790A0 status=cleaned name=SQ_ChangeState_140E790A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ChangeState_140E790A0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    int* state = reinterpret_cast<int*>(entity + 0x1704);
    if (*state != 2)
    {
        if (NetworkStateChanged(reinterpret_cast<u8*>(state) - 0x1704))
            entity = receiver;
        *state = 2;
        UpdateState_140B55190(entity, true);
    }
    return Finish(vm);
}
