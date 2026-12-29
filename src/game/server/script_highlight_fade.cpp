// @decomp-flags /fp:precise
// Server script bindings updating entity highlight fade parameters.
#include "tier0/platform.h"
#include <intrin.h>

namespace HighlightFade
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
extern "C" bool EnableHighlight_140B5A1E0(u8*);
extern "C" void SetFade_140BC28B0(float, float*, float*, float*);
extern "C" void SetFade_140BC2800(float, float*, float*, float*);

template<void (*SetFade)(float, float*, float*, float*)>
static FORCEINLINE int SetFirstFade(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* arg = vm->args + 1;
    float value = arg->type == 0x5000004 ? arg->number : static_cast<float>(arg->integer);
    u8* entity = receiver;
    if (EnableHighlight_140B5A1E0(entity))
    {
        float* z = reinterpret_cast<float*>(entity + 0x210);
        if (NetworkStateChanged(entity))
            entity = receiver;
        float* y = reinterpret_cast<float*>(entity + 0x208);
        if (NetworkStateChanged(entity))
            entity = receiver;
        float* x = reinterpret_cast<float*>(entity + 0x200);
        NetworkStateChanged(entity);
        SetFade(value, x, y, z);
    }
    return Finish(vm);
}

template<void (*SetFade)(float, float*, float*, float*)>
static FORCEINLINE int SetSecondFade(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* arg = vm->args + 1;
    float value = arg->type == 0x5000004 ? arg->number : static_cast<float>(arg->integer);
    u8* entity = receiver;
    if (EnableHighlight_140B5A1E0(entity))
    {
        u8* source = entity;
        if (NetworkStateChanged(source))
        {
            entity = receiver;
            if (NetworkStateChanged(source))
                entity = receiver;
        }
        if (NetworkStateChanged(source))
            entity = receiver;
        SetFade(value,
            reinterpret_cast<float*>(entity + 0x204),
            reinterpret_cast<float*>(entity + 0x20c),
            reinterpret_cast<float*>(entity + 0x214));
    }
    return Finish(vm);
}
}
using namespace HighlightFade;

// @decomp va=0x140d15640 symbol=SQ_SetHighlightFade_140D15640 status=cleaned name=SQ_SetHighlightFade_140D15640 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetHighlightFade_140D15640(VM* vm)
{
    return SetSecondFade<SetFade_140BC28B0>(vm);
}

// @decomp va=0x140d15770 symbol=SQ_SetHighlightFade_140D15770 status=cleaned name=SQ_SetHighlightFade_140D15770 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetHighlightFade_140D15770(VM* vm)
{
    return SetFirstFade<SetFade_140BC28B0>(vm);
}

// @decomp va=0x140d15890 symbol=SQ_SetHighlightFade_140D15890 status=cleaned name=SQ_SetHighlightFade_140D15890 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetHighlightFade_140D15890(VM* vm)
{
    return SetSecondFade<SetFade_140BC2800>(vm);
}

// @decomp va=0x140d159c0 symbol=SQ_SetHighlightFade_140D159C0 status=cleaned name=SQ_SetHighlightFade_140D159C0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetHighlightFade_140D159C0(VM* vm)
{
    return SetFirstFade<SetFade_140BC2800>(vm);
}
