// @decomp-ltcg
// Animation subsystem (studiorender) - LTCG small function exact-match unit (< 400 B).
#include "tier0/platform.h"

// Non-annotated helper stub preserving caller register usage across the call.
static DECOMP_NOINLINE void AngleVectors_14042C3A0(const f32* ang, f32* fwd, f32* right, f32* up)
{
    fwd[0] = ang[0]; right[0] = ang[1]; up[0] = ang[2];
    fwd[1] = ang[1]; right[1] = ang[2]; up[1] = ang[0];
    fwd[2] = ang[2]; right[2] = ang[0]; up[2] = ang[1];
}

// =============================================================================
// 0x1407fb280: Effect_SetAngles_1407FB280 (140 B)
// Converts Euler angles to basis vectors and forwards them to the active effect slot.
// =============================================================================
struct EffectSlot_7fb280
{
    u32 handle;
    u8 pad04[0x1c];
    void* obj;
};
static_assert(sizeof(EffectSlot_7fb280) == 0x28, "EffectSlot_7fb280");

extern "C" EffectSlot_7fb280 g_effectSlots_1647CCFD0[];
extern "C" void Effect_SetBasis_1405A8BF0(void* obj, s32 a2, const f32* fwd, const f32* right, const f32* up);

// @decomp va=0x1407fb280 symbol=Effect_SetAngles_1407FB280 status=cleaned name=Effect_SetAngles_1407FB280 subsys=animation
extern "C" DECOMP_NOINLINE void Effect_SetAngles_1407FB280(u32 handle, s32 param, const f32* ang)
{
    u32 idx = handle & 0xffffu;
    if (idx >= 0x4b0u)
        return;
    EffectSlot_7fb280& s = g_effectSlots_1647CCFD0[idx];
    if (s.handle != handle || !s.obj)
        return;
    f32 a[3] = { ang[0], ang[1], ang[2] };
    f32 fwd[3], right[3], up[3];
    AngleVectors_14042C3A0(a, fwd, right, up);
    Effect_SetBasis_1405A8BF0(s.obj, param, fwd, right, up);
}
