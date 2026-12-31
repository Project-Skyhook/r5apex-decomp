#pragma once

#include "tier0/pointer_bits.h"

namespace PlayerRecovery
{
struct GlobalVars
{
    byte pad[16];
    float time;
};
extern "C" float Powf_1411C57C0(float, float);
extern "C" u32 g_OffTime_1423878d0;
extern "C" u32 g_OffMin_142386250;
extern "C" u32 g_OffMax_142386698;
extern "C" u32 g_OffExp_1423856d0;
extern "C" u32 g_OffScale_1423859b8;

static FORCEINLINE float Scale(u8* base, float elapsed, float duration, float amount, float minimum, float maximum)
{
    float fraction = (amount >= maximum) ? 1.0f : ((amount - minimum) / (maximum - minimum));
    float t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(elapsed / duration)));
    float remaining = 1.0f - Powf_1411C57C0(t, *reinterpret_cast<float*>(base + g_OffExp_1423856d0));
    float scale = *reinterpret_cast<float*>(PointerOps::ThroughCarry(base + g_OffScale_1423859b8));
    return 1.0f - remaining * fraction * (1.0f - scale);
}
}
