#include "tier0/platform.h"
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client view-kick / punch smoothstep accumulators (8 entries)
// ---------------------------------------------------------------------------

struct Vec3KW8
{
    float x, y, z;
};

struct ConVarIntKW8
{
    u8  pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

struct ConVarFltKW8
{
    u8    pad_00[0x68];
    float m_flVal; // +0x68
};

struct IViewStateKW8;
struct IViewStateVtblKW8
{
    u8   pad_00[0x7b0];
    bool (*IsDisabled)(IViewStateKW8* pThis); // +0x7b0
    u8   pad_7b8[0x50];
    bool (*IsActive)(IViewStateKW8* pThis);   // +0x808
};
struct IViewStateKW8
{
    IViewStateVtblKW8* vtbl;
};

struct KickEntryKW8
{
    Vec3KW8 m_vecA;    // +0x00 (+0x3598)
    float   m_flB;     // +0x0c (+0x35a4)
    u8      pad_10[0x10];
    float   m_flC;     // +0x20 (+0x35b8)
    float   m_flD;     // +0x24 (+0x35bc)
    u8      pad_28[0x64];
    float   m_flTime;  // +0x8c (+0x3624)
    u8      pad_90[0x08];
};

struct KickOwnerKW8
{
    u8           pad_00[0x3598];
    KickEntryKW8 m_Entries[8]; // +0x3598, stride 0x98
};

extern "C"
{
    extern ConVarIntKW8*  g_pKickEnableA_KW8;
    extern ConVarIntKW8*  g_pKickEnableB_KW8;
    extern IViewStateKW8* g_pViewState_KW8;
    extern ConVarFltKW8*  g_pKickDur_KW8;
}

static __forceinline float MaxZeroKW8(float dt)
{
    __m128 a = _mm_set_ss(dt);
    __m128 b = _mm_set_ss(0.0f);
    return _mm_cvtss_f32(_mm_max_ss(a, b));
}

static __forceinline float SmoothStepInvKW8(float dt, float dur)
{
    float u = 1.0f - MaxZeroKW8(dt) / dur;
    float w = 3.0f - 2.0f * u;
    return w * (u * u);
}

static __forceinline float SmoothStepInv4KW8(float dt)
{
    float u = 1.0f - MaxZeroKW8(dt) * 4.0f;
    float w = 3.0f - 2.0f * u;
    return w * (u * u);
}

extern "C" {

// @decomp va=0x140679680 symbol=AccumKickVec_679680 status=cleaned name=sub_140679680 subsys=client_entities
void AccumKickVec_679680(KickOwnerKW8* pThis, Vec3KW8* pOut, float flCurTime)
{
    if (!g_pKickEnableA_KW8->m_nVal || !g_pKickEnableB_KW8->m_nVal)
        return;
    if (g_pViewState_KW8->vtbl->IsDisabled(g_pViewState_KW8))
        return;
    if (!g_pViewState_KW8->vtbl->IsActive(g_pViewState_KW8))
        return;

    float flDur = g_pKickDur_KW8->m_flVal;
    for (s32 i = 0; i < 8; ++i)
    {
        float dt = flCurTime - pThis->m_Entries[i].m_flTime;
        if (dt < flDur)
        {
            float w = SmoothStepInvKW8(dt, flDur);
            Vec3KW8 v;
            v.z = pThis->m_Entries[i].m_vecA.z * w;
            v.y = pThis->m_Entries[i].m_vecA.y * w;
            v.x = pThis->m_Entries[i].m_vecA.x * w;
            pOut->x += v.x;
            pOut->y += v.y;
            pOut->z += v.z;
        }
    }
}

// @decomp va=0x14067a1c0 symbol=AccumKickPair_67A1C0 status=cleaned name=sub_14067a1c0 subsys=client_entities
void AccumKickPair_67A1C0(KickOwnerKW8* pThis, float* pOutC, float* pOutD, float flCurTime)
{
    if (!g_pKickEnableA_KW8->m_nVal || !g_pKickEnableB_KW8->m_nVal)
        return;
    if (g_pViewState_KW8->vtbl->IsDisabled(g_pViewState_KW8))
        return;
    if (!g_pViewState_KW8->vtbl->IsActive(g_pViewState_KW8))
        return;

    float flDur = g_pKickDur_KW8->m_flVal;
    for (s32 i = 0; i < 8; ++i)
    {
        float dt = flCurTime - pThis->m_Entries[i].m_flTime;
        if (dt < flDur)
        {
            float w = SmoothStepInvKW8(dt, flDur);
            *pOutC += pThis->m_Entries[i].m_flC * w;
            *pOutD += pThis->m_Entries[i].m_flD * w;
        }
    }
}

} // extern "C"