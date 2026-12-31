#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise

namespace
{
struct GlobalVars
{
    byte pad[16];
    float curtime;
};
extern "C" float Powf_1411C57C0(float, float);
extern "C" GlobalVars* g_pGlobals_14d4ec368;
extern "C" u32 g_OffTime_1423878d0;
extern "C" u32 g_OffMin_142386250;
extern "C" u32 g_OffMax_142386698;
extern "C" u32 g_OffExp_1423856d0;
extern "C" u32 g_OffScale_1423859b8;
}

// @decomp va=0x140bf5200 symbol=Player_GetRecoveryScale_140BF5200 status=cleaned name=Player_GetRecoveryScale subsys=server_and_world
extern "C" DECOMP_NOINLINE float Player_GetRecoveryScale_140BF5200(u8* self)
{
    u8* base = *reinterpret_cast<u8**>(self + 0x5f08);
    float elapsed = g_pGlobals_14d4ec368->curtime - *reinterpret_cast<float*>(self + 0x621c);
    float duration = *reinterpret_cast<float*>(base + g_OffTime_1423878d0);
    if (elapsed >= duration)
        return 1.0f;
    float amount = *reinterpret_cast<float*>(self + 0x6220);
    float minimum = *reinterpret_cast<float*>(base + g_OffMin_142386250);
    if (minimum >= amount)
        return 1.0f;
    float maximum = *reinterpret_cast<float*>(base + g_OffMax_142386698);
    float fraction = (amount >= maximum) ? 1.0f : ((amount - minimum) / (maximum - minimum));
    float t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(elapsed / duration)));
    float remaining = 1.0f - Powf_1411C57C0(t, *reinterpret_cast<float*>(base + g_OffExp_1423856d0));
    float scale = *reinterpret_cast<float*>(PointerOps::ThroughCarry(base + g_OffScale_1423859b8));
    return 1.0f - remaining * fraction * (1.0f - scale);
}
