// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
extern "C" void*          g_pModelInfo_14d4ec360;
extern "C" float Entity_GetCycleRate_140b4d060(void* ent, s32 seq);
extern "C" void  CBaseAnimating_LockStudioHdr_140B4F170(void* ent);
extern "C" u8    Studio_IsSeqLooping_140b416e0(void* hdr, s32 seq);

// @decomp va=0x140b47640 symbol=Entity_ComputeAnimCycle_140B47640 status=cleaned name=sub_140b47640 subsys=particles
extern "C" DECOMP_NOINLINE float Entity_ComputeAnimCycle_140B47640(u8* self, float curTime)
{
    float dt = curTime - *reinterpret_cast<float*>(self + 0xfec);
    float rate = Entity_GetCycleRate_140b4d060(self, *reinterpret_cast<s32*>(self + 0xfe0));
    float delta = rate * dt * *reinterpret_cast<float*>(self + 0xff4);
    s32 seq = *reinterpret_cast<s32*>(self + 0xfe0);
    if (!*reinterpret_cast<void**>(self + 0xfd8))
    {
        void** vtbl = *reinterpret_cast<void***>(g_pModelInfo_14d4ec360);
        if (reinterpret_cast<void* (*)(void*, s32)>(vtbl[1])(
                g_pModelInfo_14d4ec360, *reinterpret_cast<s16*>(self + 0xde)))
            CBaseAnimating_LockStudioHdr_140B4F170(self);
    }
    u8* hdr = *reinterpret_cast<u8**>(self + 0xfd8);
    if (!hdr || !*reinterpret_cast<void**>(hdr + 0x08))
        hdr = nullptr;
    float res;
    if (Studio_IsSeqLooping_140b416e0(hdr, seq) & 1)
    {
        double d = static_cast<double>(delta);
        res = static_cast<float>(d - static_cast<s32>(d));
        if (0.0f > res)
            res += 1.0f;
    }
    else
    {
        float c = delta + *reinterpret_cast<float*>(self + 0xff0);
        res = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(c), _mm_setzero_ps()), _mm_set_ss(1.0f)));
    }
    return res;
}
