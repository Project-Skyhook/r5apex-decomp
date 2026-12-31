// @decomp-flags /d2SSAOptimizer- /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct NetChanState
{
    u8 pad00[0x3a0];
    u8* sub3a0;    // +0x3a0
    u8 pad3a8[0x08];
    s32 signonState;  // +0x3b0
    u8 pad3b4[0x5a1 - 0x3b4];
    u8 flag5a1;    // +0x5a1
    u8 pad5a2[0x06];
    s32 outTick;   // +0x5a8
    float outTime; // +0x5ac
    s32 tickRate;   // +0x5b0
};
static_assert(offsetof(NetChanState, outTick) == 0x5a8, "Frame tick offset");
static_assert(offsetof(NetChanState, outTime) == 0x5ac, "Frame time offset");

struct NetRate { u8 reserved[0x6c]; s32 value; };
extern "C" const float g_NetTickUpdate_141845000;
extern "C" NetRate* g_NetTickRateA_141841d58;
extern "C" NetRate* g_NetTickRateB_141843018;
extern "C" const float g_NetFrameScale_141740d60;
extern "C" const double g_NetFrameBias_14b37c838;
}

namespace ag_u2 { struct ClientObj310; }

// @decomp va=0x1403079f0 size=212 symbol=Client_SendUpdateB310 status=cleaned name=Net_UpdateFrameTime subsys=network
extern "C" DECOMP_NOINLINE void __fastcall Client_SendUpdateB310(ag_u2::ClientObj310* client, s32 tickOffset)
{
    auto* self = reinterpret_cast<NetChanState*>(client);
    // Keep the integer bits in the low lane until the packed conversion.
    float rate = g_NetTickUpdate_141845000;
    const bool updateTick = rate != 0.0f;
    const bool stateIsActive = self->signonState == 8;
    self->flag5a1 = 0;
    if (stateIsActive)
    {
        s32 ticks = self->tickRate;
        if (ticks < 1)
            ticks = 1;
        if (updateTick)
            self->outTick = static_cast<s32>(static_cast<u32>(ticks) + tickOffset);
        rate = _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(ticks)));
        goto convert;
    }
    if (self->sub3a0 && (*reinterpret_cast<s32*>(self->sub3a0 + 0x38) > 0 ||
                       *reinterpret_cast<s32*>(self->sub3a0 + 0x110) > 0))
    {
        if (updateTick)
            self->outTick = static_cast<s32>(static_cast<u32>(g_NetTickRateA_141841d58->value) + tickOffset);
        rate = _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(g_NetTickRateA_141841d58->value)));
    }
    else
    {
        if (updateTick)
            self->outTick = static_cast<s32>(static_cast<u32>(g_NetTickRateB_141843018->value) + tickOffset);
        rate = _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(g_NetTickRateB_141843018->value)));
    }
convert:
    const __m128 scaled = _mm_mul_ss(
        _mm_cvtepi32_ps(_mm_castps_si128(_mm_set_ss(rate))),
        _mm_move_ss(_mm_setzero_ps(), _mm_set_ss(g_NetFrameScale_141740d60)));
    const double biasedScalar = static_cast<double>(_mm_cvtss_f32(scaled)) + g_NetFrameBias_14b37c838;
    const __m128d biased = _mm_set_sd(biasedScalar);
    self->outTime = _mm_cvtss_f32(_mm_cvtpd_ps(biased));
}
