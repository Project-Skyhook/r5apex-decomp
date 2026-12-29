// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <emmintrin.h>
#include <xmmintrin.h>

namespace W14CB1ExtraBatch
{

struct PlayerFov
{
    u8  pad_00[0x2240];
    u8* m_pScriptData;
};

extern "C"
{
    f32 sub_1408610c0(PlayerFov* self, u8* out);
    f32 sub_140683d90(PlayerFov* self);
}

static FORCEINLINE f32 ClampSS(f32 v, f32 lo, f32 hi)
{
    f32 m = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(v), _mm_set_ss(lo)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(m), _mm_set_ss(hi)));
}

// @decomp va=0x1407b4eb0 symbol=RuiMarkDirty_1407B4EB0 status=matched name=sub_1407b4eb0 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* RuiMarkDirty_1407B4EB0(u8* p)
{
    uintptr_t addr = reinterpret_cast<uintptr_t>(p);
    addr += static_cast<u32>(-static_cast<s32>(addr) & 7);
    p = reinterpret_cast<u8*>(addr);
    u8* obj = *reinterpret_cast<u8**>(p + 8);
    if (obj[0x18] == 0)
        obj[0x18] = 1;
    return p + 0x10;
}

// @decomp va=0x140861560 symbol=C_Player__GetFOV status=matched name=C_Player::GetFOV subsys=client_entities
extern "C" DECOMP_NOINLINE f32 C_Player__GetFOV(PlayerFov* self)
{
    u8 tmp;
    f32 base = sub_1408610c0(self, &tmp);
    f32 mult = sub_140683d90(self);
    return ClampSS(mult * base, 1.0f, 179.0f);
}

} // namespace W14CB1ExtraBatch
