// @decomp-flags /fp:precise
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine circular easing helpers and temp entity break model dispatch
// ---------------------------------------------------------------------------

struct Vec3E2W8
{
    float x, y, z;
};

struct TEBreakModelW8
{
    u8       pad_00[0x18];
    Vec3E2W8 m_vecOrigin;     // +0x18
    Vec3E2W8 m_vecSize;       // +0x24
    Vec3E2W8 m_vecVelocity;   // +0x30
    Vec3E2W8 m_angRotation;   // +0x3c
    s32      m_nRandomization;// +0x48
    s32      m_nModelIndex;   // +0x4c
    s32      m_nCount;        // +0x50
    float    m_flLife;        // +0x54
    s32      m_nFlags;        // +0x58
};

struct TempEntsSysVtblE2W8
{
    u8 pad_00[0x38];
    void (*BreakModel)(void* pThis, const Vec3E2W8* pos, const Vec3E2W8* size,
        const Vec3E2W8* vel, const Vec3E2W8* ang, float rnd,
        float flLife, s32 nCount, s32 nModel, s32 nFlags);
};

struct TempEntsSysE2W8
{
    TempEntsSysVtblE2W8* vtbl;
};

extern "C"
{
    extern TempEntsSysE2W8 g_TempEnts_6D1810;
    float SqrtF_E2W8(float x);
}

extern "C" {

// @decomp va=0x1406b5990 symbol=EaseInCircScalar_6B5990 status=cleaned name=C_NPC_SentryTurret::vfunc_10 subsys=client_entities
float EaseInCircScalar_6B5990(float b, float c, float t, float d)
{
    t /= d;
    return b - (SqrtF_E2W8(1.0f - t * t) - 1.0f) * c;
}

// @decomp va=0x1406b5a40 symbol=EaseInOutCircScalar_6B5A40 status=cleaned name=C_NPC_SentryTurret::vfunc_12 subsys=client_entities
float EaseInOutCircScalar_6B5A40(float b, float c, float t, float d)
{
    float halfD = d * 0.5f;
    t /= halfD;
    if (t < 1.0f)
        return b - (SqrtF_E2W8(1.0f - t * t) - 1.0f) * (c * 0.5f);
    t -= 2.0f;
    return (SqrtF_E2W8(1.0f - t * t) + 1.0f) * (c * 0.5f) + b;
}

// @decomp va=0x1406d1810 symbol=CTEBreakModel_vfunc9_W8 status=cleaned name=C_TEBreakModel::vfunc_9 subsys=client_entities
void CTEBreakModel_vfunc9_W8(TEBreakModelW8* pThis)
{
    g_TempEnts_6D1810.vtbl->BreakModel(
        &g_TempEnts_6D1810,
        &pThis->m_vecOrigin,
        &pThis->m_vecSize,
        &pThis->m_vecVelocity,
        &pThis->m_angRotation,
        static_cast<float>(pThis->m_nRandomization),
        pThis->m_flLife,
        pThis->m_nCount,
        pThis->m_nModelIndex,
        pThis->m_nFlags);
}

} // extern "C"
