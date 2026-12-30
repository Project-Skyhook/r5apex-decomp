#include "mathlib/vector.h"

namespace
{
struct ConVar
{
    u8 _pad00[0x68];
    float m_fValue; // 0x68
};

struct CBaseEntity
{
    u8 _pad00[0x230];
    u32 m_iEFlags;       // 0x230
    u8 _pad234[0x21c];
    Vector origin;
    u8 _pad45C[0x5944];
    float m_flRefZ;      // 0x5DA0
    u8 _pad5DA4[0x8B4];
    s32 m_nVisScore;     // 0x6658
    u8 m_bDisabled;      // 0x665C
};

extern "C" void UpdateAbsPosition_140D00790(CBaseEntity*);
extern "C" ConVar* g_LowerLimit_14234B888;
extern "C" ConVar* g_UpperLimit_14234BB88;
extern "C" u32 g_HeightOffset_142387AE0;

struct CVisHelper
{
    u8 _pad00[0x08];
    CBaseEntity* m_pEntity; // 0x08
    u8 _pad10[0x08];
    u8* m_pParams;               // 0x18
};

static FORCEINLINE Vector GetOrigin(CBaseEntity* ent)
{
    if (static_cast<u8>(ent->m_iEFlags >> 11) & 1)
        UpdateAbsPosition_140D00790(ent);
    return ent->origin;
}

}

// @decomp va=0x140ba2aa0 symbol=GetVisibilityFactor status=cleaned name=GetVisibilityFactor subsys=particles
extern "C" DECOMP_NOINLINE float GetVisibilityFactor(CVisHelper* self)
{
    if (self->m_pEntity->m_bDisabled)
        return 0.0f;

    float maxHeight = *reinterpret_cast<const float*>(self->m_pParams + g_HeightOffset_142387AE0);
    if (maxHeight >= 0.0f)
    {
        Vector position = GetOrigin(self->m_pEntity);
        if ((position.z - self->m_pEntity->m_flRefZ) >= maxHeight)
            return 0.0f;
    }

    float score = static_cast<float>(self->m_pEntity->m_nVisScore);
    float lo = g_LowerLimit_14234B888->m_fValue;
    if (lo >= score)
        return 1.0f;

    float hi = g_UpperLimit_14234BB88->m_fValue;
    if (!(score < hi))
        return 0.0f;
    return (score - lo) / (hi - lo);
}
