// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

struct EntityState {
    u32 f00, f04, f08, f0C, f10, f14, f18;
    f32 f1C, f20;
    u32 pad24;
    u64 q28, q30, q38, q40, q48, q50;
};
extern "C" {
    u8* LookupSub_141020BF0(void* ctx);
    extern u32 g_Off_142386DD0, g_Off_142386C68, g_Off_142386FC0, g_Off_1423877F8, g_Off_142387810;
    extern u32 g_Off_142387F38, g_Off_142386A88, g_Off_1423880F8, g_Off_142387888, g_Off_142387FC0, g_Off_1423872C0;
}

// @decomp va=0x140b8f130 status=cleaned subsys=particles symbol=CaptureEntityState_140B8F130
extern "C" DECOMP_NOINLINE void CaptureEntityState_140B8F130(void* ctx, u8* ent, EntityState* out)
{
    u8* sub = LookupSub_141020BF0(ctx);
    const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(ent));
    ent = reinterpret_cast<u8*>(_mm_cvtsi128_si64(address));
    f32 v20;
    if (sub)
    {
        out->f00 = *reinterpret_cast<u32*>(sub + 0x2738);
        out->f04 = *reinterpret_cast<u32*>(sub + 0x2734);
        out->f1C = *reinterpret_cast<f32*>(sub + 0x273C);
        v20 = *reinterpret_cast<f32*>(sub + 0x2740);
    }
    else
    {
        out->f00 = 0;
        out->f04 = 0;
        out->f1C = 10.0f;
        v20 = 10.0f;
    }
    out->f20 = v20;
    out->f08 = *reinterpret_cast<u32*>(ent + g_Off_142386DD0);
    out->f0C = *reinterpret_cast<u32*>(ent + g_Off_142386C68);
    out->f10 = *reinterpret_cast<u32*>(ent + g_Off_142386FC0);
    out->f18 = *reinterpret_cast<u32*>(ent + g_Off_1423877F8);
    out->f14 = *reinterpret_cast<u32*>(ent + g_Off_142387810);
    out->q28 = *reinterpret_cast<u64*>(ent + g_Off_142387F38);
    out->q30 = *reinterpret_cast<u64*>(ent + g_Off_142386A88);
    out->q38 = *reinterpret_cast<u64*>(ent + g_Off_1423880F8);
    out->q40 = *reinterpret_cast<u64*>(ent + g_Off_142387888);
    out->q48 = *reinterpret_cast<u64*>(ent + g_Off_142387FC0);
    out->q50 = *reinterpret_cast<u64*>(ent + g_Off_1423872C0);
}
