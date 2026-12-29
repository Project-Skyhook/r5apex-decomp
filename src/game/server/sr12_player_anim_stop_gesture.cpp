// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

struct CGlobalVarsBase
{
    u8 pad_00[0x10];
    float m_flCurTime;
    u8 pad_14[0x78 - 0x14];
    u16* m_pEdictFlags;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" void sub_140BFBF50(void* self, s32 slot);

// @decomp va=0x140bfb7a0 symbol=CPlayer_Anim_StopGesture_140BFB7A0 status=cleaned name=CPlayer::Anim_StopGesture subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_Anim_StopGesture_140BFB7A0(u8* self, s32 slot, float val)
{
    if (val <= 0.0f)
    {
        sub_140BFBF50(self, slot);
        return;
    }
    s16 idx = *reinterpret_cast<const s16*>(self + 0x58);
    if (idx != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->m_pEdictFlags + idx + 0x20), 0x200);
    *reinterpret_cast<float*>(self + 0x61B4 + static_cast<s64>(slot) * 4) = gpGlobals_14D4EC368->m_flCurTime;
    s16 idx2 = *reinterpret_cast<const s16*>(self + 0x58);
    if (idx2 != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->m_pEdictFlags + idx2 + 0x20), 0x200);
    *reinterpret_cast<float*>(self + 0x61D4 + static_cast<s64>(slot) * 4) = val;
}
