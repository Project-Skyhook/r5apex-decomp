// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Wave 2D Batch 3: Exact matches promoted from server_and_world (< 400 B).

#include "tier0/platform.h"

namespace AgW2DBatch3
{

struct Vec3 { float x, y, z; };

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float curtime; // +0x10
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;

    Vec3* GetEyePos_140E9B940(u8* self, Vec3* out);
    bool CheckRange_140EC8C30(u8* self, u8* target, Vec3* eye, float frac, bool flag);
}

// @decomp va=0x140d70fb0 size=180 status=cleaned symbol=AI_CheckEnemyInRange_140D70FB0
extern "C" DECOMP_NOINLINE s32 AI_CheckEnemyInRange_140D70FB0(u8* self)
{
    if (!*reinterpret_cast<void**>(self + 0x5ED8))
        return 0x71;
    using GetTargetFn = u8* (__fastcall*)(u8*);
    u8* target = (*reinterpret_cast<GetTargetFn**>(self))[0x3F8 / 8](self);
    if (!target)
        return 0;
    u32 flags = *reinterpret_cast<u32*>(self + 0x5A34);
    if (!(u8(flags >> 6) & 1))
        return 0;
    if (u8(flags >> 24) & 1)
        return 0;
    *reinterpret_cast<float*>(self + 0x5D08) = gpGlobals_14D4EC368->curtime;
    Vec3 eye;
    Vec3* pEye = GetEyePos_140E9B940(self, &eye);
    if (!CheckRange_140EC8C30(self, target, pEye, 0.5f, true))
        return 0;
    *reinterpret_cast<float*>(target + 0x220) = gpGlobals_14D4EC368->curtime;
    return 0x38;
}

} // namespace AgW2DBatch3
