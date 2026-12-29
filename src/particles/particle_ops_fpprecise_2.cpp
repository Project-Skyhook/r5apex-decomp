// @decomp-flags /fp:precise
// Particle entity highlight color and collision bounds vector queries.
#include "tier0/platform.h"
#include <string.h>

namespace AgW4mParticlesFp
{
struct Vec3
{
    f32 x, y, z;
};

struct HighlightParams
{
    u8 pad_00[0x120];
    Vec3 m_Colors[16];

    DECOMP_NOINLINE Vec3 GetColor(s32 contextId, s32 slot) const;
};
} // namespace AgW4mParticlesFp

extern "C" const char g_szHighlightCtxErr_141433EF0[];
extern "C" void Highlight_Warn_1408DDB70(const char* fmt, ...);

// @decomp va=0x140b5a4b0 symbol=?GetColor@HighlightParams@AgW4mParticlesFp@@QEBA?AUVec3@2@HH@Z status=cleaned name=Highlight_GetColor subsys=particles
DECOMP_NOINLINE AgW4mParticlesFp::Vec3 AgW4mParticlesFp::HighlightParams::GetColor(s32 contextId, s32 slot) const
{
    Vec3 result;
    if (u32(contextId) <= 7u)
        result = m_Colors[slot + contextId * 2];
    else
    {
        Highlight_Warn_1408DDB70(g_szHighlightCtxErr_141433EF0, 8, contextId);
        memset(&result, 0, sizeof(result));
    }
    return result;
}

namespace AgW4mColBounds
{
struct Vec3
{
    f32 x, y, z;
};

struct EntState
{
    u8 pad00[0x230];
    u32 flags230;
    u8 pad234[0x45c - 0x234];
    Vec3 vec45c;
};

struct ColProp
{
    u8 pad00[0x08];
    EntState* owner;

    DECOMP_NOINLINE Vec3 GetBoundsVec();
};
} // namespace AgW4mColBounds

extern "C" AgW4mColBounds::Vec3 g_vecZero_167215070;
extern "C" bool ColProp_IsValid_140B75320(AgW4mColBounds::ColProp* self);
extern "C" void Ent_UpdateBounds_140D00790(AgW4mColBounds::EntState* ent);

// @decomp va=0x140b72d00 symbol=?GetBoundsVec@ColProp@AgW4mColBounds@@QEAA?AUVec3@2@XZ status=cleaned name=CCollisionProperty::vfunc_16 subsys=particles
DECOMP_NOINLINE AgW4mColBounds::Vec3 AgW4mColBounds::ColProp::GetBoundsVec()
{
    if (ColProp_IsValid_140B75320(this))
    {
        EntState* ent = owner;
        if (static_cast<u8>(ent->flags230 >> 11) & 1u)
            Ent_UpdateBounds_140D00790(ent);
        return ent->vec45c;
    }
    return g_vecZero_167215070;
}
