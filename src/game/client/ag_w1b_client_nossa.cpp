// @decomp-flags /d2SSAOptimizer-
// Client entities (no SSA optimizer): shared client CreateMove entry point
// and legacy particle effect binding transform builder.
#include "tier0/platform.h"

namespace AgW1bClientNoSSA
{

struct EntityHandle
{
    union
    {
        u32 raw;
        struct
        {
            u16 index;
            u16 serial;
        };
    };
};

struct EntHandleEntry
{
    u8* ptr;
    s32 serial;
    u8 pad[20];
};

struct Globals
{
    u8 pad[0x10];
    float m_flCurTime;
};

struct Matrix3x4
{
    union
    {
        float rows[3][4];
        u64 pairs[6];
    };
};

struct Vector
{
    float x, y, z;
};

struct BeamSubVtbl
{
    u8 pad[0x38];
    const Vector* (*GetOrigin)(void*);
};

struct BeamSub
{
    BeamSubVtbl* vtbl;
};

struct BeamObj
{
    u8 pad[0x90];
    BeamSub* sub;
};

extern "C"
{
    extern volatile EntityHandle g_GlobalHandle_141732B04;
    extern EntHandleEntry g_EntHandles_141F33F58[];
    extern u8 g_MoveFlag_14D40B3FB;
    extern float g_MoveCurTime_14D40BAD0;
    extern Globals* g_pGlobals_14171F448;
    extern Matrix3x4 g_BeamMat_16A2B5CB0;

    bool CreateMove_1406716A0(void* ent, float dt, void* cmd);
}

static __forceinline u8* LookupLocalB()
{
    u32 h = g_GlobalHandle_141732B04.raw;
    if (h != 0xffffffffu)
    {
        EntHandleEntry* e = &g_EntHandles_141F33F58[static_cast<u16>(h)];
        if (e->serial == g_GlobalHandle_141732B04.serial)
            return e->ptr;
    }
    return nullptr;
}

} // namespace AgW1bClientNoSSA

using namespace AgW1bClientNoSSA;

// @decomp va=0x1405ccde0 symbol=ClientModeShared_CreateMove_1405CCDE0 status=cleaned name=ClientModeShared::CreateMove subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientModeShared_CreateMove_1405CCDE0(void*, float dt, void* cmd)
{
    g_MoveFlag_14D40B3FB = 1;
    g_MoveCurTime_14D40BAD0 = g_pGlobals_14171F448->m_flCurTime;
    u8* ent = LookupLocalB();
    if (ent)
        return CreateMove_1406716A0(ent, dt, cmd);
    return true;
}

// @decomp va=0x14072cb50 symbol=CLegacyParticleEffectBinding_vfunc24_14072CB50 status=cleaned name=CLegacyParticleEffectBinding::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE Matrix3x4* CLegacyParticleEffectBinding_vfunc24_14072CB50(BeamObj* self)
{
    Matrix3x4& m = g_BeamMat_16A2B5CB0;
    m.pairs[0] = 0;
    m.pairs[2] = 0;
    m.pairs[5] = 0;
    m.rows[0][0] = 1.0f;
    m.rows[1][1] = 1.0f;
    m.rows[2][2] = 1.0f;
    m.pairs[1] = 0;
    m.pairs[3] = 0;
    m.pairs[4] = 0;
    const Vector* origin = self->sub->vtbl->GetOrigin(self->sub);
    m.rows[0][3] = origin->x;
    m.rows[1][3] = origin->y;
    m.rows[2][3] = origin->z;
    return &m;
}
