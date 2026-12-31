#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct StudioBone
{
    byte pad[0x98];
    int procedure;
    byte reserved[0x1c];
};

struct StudioModel
{
    byte pad[0xa4];
    int boneOffset;
};

struct ModelContext
{
    byte pad[8];
    StudioModel* model;
    byte reserved[0x38];
    FORCEINLINE unsigned BoneFlags(int bone) const
    {
        return reinterpret_cast<const unsigned*>(this + 1)[bone];
    }
};

static_assert(sizeof(ModelContext) == 0x48, "Bone flag array offset");
static_assert(sizeof(StudioBone) == 0xb8, "Studio bone stride");

extern "C" void AxisInterp_1401D72E0(StudioBone*, int, void*);
extern "C" void QuatInterp_1401D7640(StudioBone*, int, void*);
extern "C" void AimAt_1401D7C10(StudioBone*, int, void*, ModelContext*);
extern "C" void CalcBone_1401D86A0(StudioBone*, int, void*);
}

// @decomp va=0x1401d8c10 symbol=CalcProceduralBone_1401D8C10 status=cleaned name=CalcProceduralBone subsys=engine_core
extern "C" DECOMP_NOINLINE bool CalcProceduralBone_1401D8C10(ModelContext* context, int bone, void* matrices)
{
    StudioModel* model = context->model;
    StudioBone* bones = reinterpret_cast<StudioBone*>(reinterpret_cast<byte*>(model) + model->boneOffset);
    if (!(context->BoneFlags(bone) & 4))
        goto reject;

    switch (bones[bone].procedure)
    {
    case 1:
        AxisInterp_1401D72E0(bones, bone, matrices);
        return true;
    case 2:
        QuatInterp_1401D7640(bones, bone, matrices);
        return true;
    case 3:
        AimAt_1401D7C10(bones, bone, matrices, nullptr);
        return true;
    case 4:
        _ReadWriteBarrier();
        AimAt_1401D7C10(bones, bone, matrices, context);
        return true;
    case 6:
        CalcBone_1401D86A0(bones, bone, matrices);
        return true;
    case 7:
        return true;
    default:
        goto reject;
    }
reject:
    return false;
}
