// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// CSpriteOriented::WorldSpaceSurroundingBounds: computes world-space AABB from sprite scale and model dimensions.
#include "tier0/platform.h"

namespace SpriteOrientedV15
{
struct Vector
{
    float x, y, z;
};

struct ModelInfo
{
    void** vtbl;
};

struct Sprite
{
    byte pad00[0xde];
    s16 m_nModelIndex;     // +0xde
    byte padE0[0x150];
    u32 m_iEFlags;         // +0x230
    byte pad234[0x21c];
    Vector m_vecAbsOrigin; // +0x450
    byte pad45C[0x6d4];
    float m_flScale;       // +0xb30
    byte padB34[0x04];
    u8 m_bUseRawScale;     // +0xb38
};

extern "C" ModelInfo* g_pModelInfo_14D4EC360;
extern "C" void CalcAbsPos_140D00790(Sprite* self);

using GetModelFn = void* (*)(ModelInfo*, s32);
using GetDimFn = s32 (*)(ModelInfo*, void*);

static __forceinline const Vector& GetAbsOrigin(Sprite* self)
{
    if (u8(self->m_iEFlags >> 11) & 1)
        CalcAbsPos_140D00790(self);
    return self->m_vecAbsOrigin;
}
} // namespace SpriteOrientedV15

// @decomp va=0x140c31cd0 symbol=CSpriteOriented_WorldSpaceSurroundingBounds_140C31CD0 status=cleaned name=CSpriteOriented::vfunc_15 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSpriteOriented_WorldSpaceSurroundingBounds_140C31CD0(
    SpriteOrientedV15::Sprite* self, SpriteOrientedV15::Vector* pVecMins, SpriteOrientedV15::Vector* pVecMaxs)
{
    using namespace SpriteOrientedV15;
    float radius = self->m_flScale * 0.5f;
    if (!self->m_bUseRawScale)
    {
        s32 modelIdx = self->m_nModelIndex;
        void* m1 = reinterpret_cast<GetModelFn>(g_pModelInfo_14D4EC360->vtbl[0x08 / 8])(
            g_pModelInfo_14D4EC360, modelIdx);
        float w = static_cast<float>(reinterpret_cast<GetDimFn>(g_pModelInfo_14D4EC360->vtbl[0x100 / 8])(
            g_pModelInfo_14D4EC360, m1));
        void* m2 = reinterpret_cast<GetModelFn>(g_pModelInfo_14D4EC360->vtbl[0x08 / 8])(
            g_pModelInfo_14D4EC360, self->m_nModelIndex);
        float h = static_cast<float>(reinterpret_cast<GetDimFn>(g_pModelInfo_14D4EC360->vtbl[0x108 / 8])(
            g_pModelInfo_14D4EC360, m2));
        radius *= (w >= h) ? w : h;
    }

    pVecMins->x = -radius;
    pVecMins->y = -radius;
    pVecMins->z = -radius;
    pVecMaxs->x = radius;
    pVecMaxs->y = radius;
    pVecMaxs->z = radius;

    const Vector& org1 = GetAbsOrigin(self);
    pVecMins->x += org1.x;
    pVecMins->y += org1.y;
    pVecMins->z += org1.z;

    const Vector& org2 = GetAbsOrigin(self);
    pVecMaxs->x += org2.x;
    pVecMaxs->y += org2.y;
    pVecMaxs->z += org2.z;
}
