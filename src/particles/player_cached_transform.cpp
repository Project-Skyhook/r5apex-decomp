// @decomp-flags /d2SSAOptimizer- /fp:precise
#include "mathlib/vector.h"

extern "C" Vector g_cachedPos_16a31ddd0;
extern "C" Vector g_cachedAng_16a316f88;
extern "C" void Player_GetFallbackPos_140be1970(u8* self, Vector* out, bool flag);
extern "C" void Player_GetFallbackAng_140be0a20(u8* self, Vector* out);

// @decomp va=0x140be8300 symbol=Player_GetCachedPosStatic_140BE8300 status=cleaned name=sub_140be8300 subsys=particles
extern "C" DECOMP_NOINLINE Vector* Player_GetCachedPosStatic_140BE8300(u8* self)
{
    u8* sub = *reinterpret_cast<u8**>(self + 0x6578);
    if (!sub)
        sub = self + 0x639c;
    if (sub[0x18a])
    {
        g_cachedPos_16a31ddd0.x = *reinterpret_cast<float*>(sub + 0x190);
        g_cachedPos_16a31ddd0.y = *reinterpret_cast<float*>(sub + 0x194);
        g_cachedPos_16a31ddd0.z = *reinterpret_cast<float*>(sub + 0x198);
        return &g_cachedPos_16a31ddd0;
    }
    Vector tmp;
    Player_GetFallbackPos_140be1970(self, &tmp, true);
    g_cachedPos_16a31ddd0 = tmp;
    return &g_cachedPos_16a31ddd0;
}

// @decomp va=0x140be83a0 symbol=Player_GetCachedAngStatic_140BE83A0 status=cleaned name=sub_140be83a0 subsys=particles
extern "C" DECOMP_NOINLINE Vector* Player_GetCachedAngStatic_140BE83A0(u8* self)
{
    u8* sub = *reinterpret_cast<u8**>(self + 0x6578);
    if (!sub)
        sub = self + 0x639c;
    if (sub[0x18a])
    {
        g_cachedAng_16a316f88.x = *reinterpret_cast<float*>(sub + 0x19c);
        g_cachedAng_16a316f88.y = *reinterpret_cast<float*>(sub + 0x1a0);
        g_cachedAng_16a316f88.z = *reinterpret_cast<float*>(sub + 0x1a4);
        return &g_cachedAng_16a316f88;
    }
    Vector tmp;
    Player_GetFallbackAng_140be0a20(self, &tmp);
    g_cachedAng_16a316f88 = tmp;
    return &g_cachedAng_16a316f88;
}
