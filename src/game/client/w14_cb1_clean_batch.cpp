// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <emmintrin.h>
#include <xmmintrin.h>

namespace W14CB1CleanBatch
{

struct GlobalVarsSim
{
    u8  pad_00[0x28];
    f32 m_flCurTime;
};

struct PlayerState
{
    u8  pad_00[0x16A8];
    f32 m_flVal_16A8;
    u8  pad_16AC[0x1190];
    f32 m_flVal_283C;
    f32 m_flVal_2840;
};

struct EntWithTimers
{
    u8  pad_00[0x1308];
    f32 m_flTimeA;
    f32 m_flTimeB;
};

extern "C"
{
    extern __m128 One_141312BB0;
    extern GlobalVarsSim* g_pGlobals_14171F448;
    extern void* g_pObj_14D415040;
    extern s32 g_arrCount_168592DD4;
    extern u64 g_arr_168590E00[];

    void sub_1408ddb70(const char* fmt, ...);
}

static FORCEINLINE f32 MaxF(f32 a, f32 b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE u8* AlignPtr8(u8* p)
{
    uintptr_t addr = reinterpret_cast<uintptr_t>(p);
    addr += static_cast<u32>(-static_cast<s32>(addr) & 7);
    return reinterpret_cast<u8*>(addr);
}

// @decomp va=0x1407b4f30 symbol=ReadPairRecip_1407B4F30 status=matched name=sub_1407b4f30 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* ReadPairRecip_1407B4F30(u8* p)
{
    p = AlignPtr8(p);
    f32 a = *reinterpret_cast<f32*>(p + 0x10);
    f32 b = *reinterpret_cast<f32*>(p + 0x14);
    u8* out = *reinterpret_cast<u8**>(p + 8);
    __m128 ab = _mm_unpacklo_ps(_mm_set_ss(a), _mm_set_ss(b));
    ab = _mm_movelh_ps(ab, ab);
    _mm_storel_epi64(reinterpret_cast<__m128i*>(out + 8), _mm_castps_si128(ab));
    __m128 inv = _mm_div_ps(One_141312BB0, ab);
    _mm_storel_epi64(reinterpret_cast<__m128i*>(out + 0x10), _mm_castps_si128(inv));
    return p + 0x18;
}

// @decomp va=0x1407d4850 symbol=SetTimer_1407D4850 status=matched name=sub_1407d4850 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetTimer_1407D4850(PlayerState* self, f32 delay)
{
    self->m_flVal_16A8 = MaxF(0.0f, delay) + g_pGlobals_14171F448->m_flCurTime;
}

// @decomp va=0x14086e820 symbol=GetClamped2840_14086E820 status=matched name=sub_14086e820 subsys=client_entities
extern "C" DECOMP_NOINLINE f32 GetClamped2840_14086E820(const PlayerState* self)
{
    f32 v = self->m_flVal_2840;
    f32 m = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(v), _mm_set_ss(-1.0f)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(m), _mm_set_ss(1.0f)));
}

// @decomp va=0x14086e7f0 symbol=GetClamped283C_14086E7F0 status=matched name=sub_14086e7f0 subsys=client_entities
extern "C" DECOMP_NOINLINE f32 GetClamped283C_14086E7F0(const PlayerState* self)
{
    f32 v = self->m_flVal_283C;
    f32 m = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(v), _mm_set_ss(-1.0f)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(m), _mm_set_ss(1.0f)));
}

// @decomp va=0x14084c230 symbol=IsExpired_14084C230 status=matched name=sub_14084c230 subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsExpired_14084C230(const EntWithTimers* self)
{
    return g_pGlobals_14171F448->m_flCurTime >= MaxF(self->m_flTimeA, self->m_flTimeB);
}

// @decomp va=0x14082d590 symbol=UnlockAchievement_14082D590 status=matched name=sub_14082d590 subsys=client_entities
extern "C" DECOMP_NOINLINE void UnlockAchievement_14082D590(s32 id)
{
    if (id < 0)
    {
        sub_1408ddb70("achievementId CANNOT be negative");
        return;
    }
    typedef void (*Fn)(void*, s32);
    void** vt = *reinterpret_cast<void***>(g_pObj_14D415040);
    reinterpret_cast<Fn>(vt[0x528 / 8])(g_pObj_14D415040, id);
}

// @decomp va=0x1407844a0 symbol=PushSlot_1407844A0 status=matched name=sub_1407844a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PushSlot_1407844A0(void* unused, u64 val)
{
    if (g_arrCount_168592DD4 < 15)
        g_arr_168590E00[g_arrCount_168592DD4++] = val;
}

} // namespace W14CB1CleanBatch
