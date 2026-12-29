// @decomp-ltcg
// Source Engine particle operator helpers with LTCG register preservation.

#include "tier0/platform.h"

struct QAngle
{
    float x;
    float y;
    float z;
};

struct EmitterState
{
    u8    pad_00[0x10];
    s32   field10;
    float time14;
    u8    flag18;
    u8    flag19;
};

struct ParticleSys
{
    u8    pad_00[0x50];
    float curTime;
};

static volatile u64 g_partLtcgSink;

// Leaf helpers preserving r8/r9 across calls under LTCG.
static DECOMP_NOINLINE void sub_14042cfc0(const QAngle* ang, void* outMat)
{
    volatile float a = ang->x;
    volatile float b = ang->y;
    volatile float c = ang->z;
    float* m = static_cast<float*>(outMat);
    m[0] = a + b;
    m[1] = c;
    g_partLtcgSink = static_cast<u64>(reinterpret_cast<u64>(outMat));
}

static DECOMP_NOINLINE void sub_140b17ca0(ParticleSys* p, s32 cp, float t)
{
    g_partLtcgSink += static_cast<u64>(reinterpret_cast<u64>(p) + cp);
    volatile float fv = t;
    (void)fv;
}

extern "C" __declspec(dllexport) void __keep_ag_w4c_part_cops_ltcg(QAngle* a, void* b, ParticleSys* p, s32 cp, float t)
{
    sub_14042cfc0(a, b);
    sub_140b17ca0(p, cp, t);
}

// @decomp va=0x140af9430 symbol=C_OP_RenderModels_vfunc_1 status=cleaned name=C_OP_RenderModels::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_RenderModels_vfunc_1(u8* self)
{
    QAngle ang;
    ang.x = *reinterpret_cast<float*>(self + 0x1c8);
    ang.y = *reinterpret_cast<float*>(self + 0x1c4);
    ang.z = *reinterpret_cast<float*>(self + 0x1cc);
    sub_14042cfc0(&ang, self + 0x3e4);
    u8 v = self[0x3d4];
    self[0x3d6] = v;
}

// @decomp va=0x140aca130 symbol=C_OP_DistanceEmitter_vfunc_26 status=cleaned name=C_OP_DistanceEmitter::vfunc_26 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_DistanceEmitter_vfunc_26(u8* self, ParticleSys* sys, EmitterState* st)
{
    st->flag18 = 1;
    s32 cp = *reinterpret_cast<s32*>(self + 0x78);
    if (cp < 0)
    {
        st->flag19 = 0;
        st->field10 = 0;
        return;
    }
    sub_140b17ca0(sys, cp, sys->curTime);
    st->flag19 = 1;
    st->field10 = 0;
}

// @decomp va=0x140aca190 symbol=C_OP_DistanceEmitter_vfunc_27 status=cleaned name=C_OP_DistanceEmitter::vfunc_27 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_DistanceEmitter_vfunc_27(u8* self, ParticleSys* sys, EmitterState* st)
{
    st->time14 = sys->curTime;
    st->flag18 = 1;
    s32 cp = *reinterpret_cast<s32*>(self + 0x78);
    if (cp < 0)
    {
        st->flag19 = 0;
        st->field10 = 0;
        return;
    }
    sub_140b17ca0(sys, cp, sys->curTime);
    st->flag19 = 1;
    st->field10 = 0;
}
