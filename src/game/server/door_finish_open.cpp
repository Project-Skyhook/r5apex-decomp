// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    u8 reserved[0x10];
    float m_flCurTime;
    u8 reserved14[0x64];
    u8* m_pEdicts;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void BeamThink_140D418A0(u8*);
extern "C" void ThinkStateB_140D40F40(u8*);
extern "C" void EntSetNextThink_140B5CEC0(u8*, float, void*);
extern "C" void ResetState_140D649B0(u8*);

static FORCEINLINE void MarkEdictChanged(u8* ent)
{
    s16 index = *reinterpret_cast<s16*>(ent + 0x58);
    if (index != -1)
        _InterlockedOr16(reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + 0x40) + index, 0x200);
}
}

// @decomp va=0x140d40dd0 size=258 symbol=Door_FinishOpen_140D40DD0 status=cleaned name=sub_140d40dd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Door_FinishOpen_140D40DD0(u8* self)
{
    *reinterpret_cast<s32*>(self + 0xbc0) = 1;
    if (*reinterpret_cast<float*>(self + 0xbd8) != 0.0f || (u8(*reinterpret_cast<u32*>(self + 0x5b4) >> 3) & 1))
    {
        *reinterpret_cast<void (**)(u8*)>(self + 0x38) = ThinkStateB_140D40F40;
        EntSetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->m_flCurTime, nullptr);
        return;
    }
    u32 fx = *reinterpret_cast<u32*>(self + 0xc8);
    if (fx & 0x20u)
    {
        u32 nextFx = fx & ~0x20u;
        if (fx != nextFx)
        {
            MarkEdictChanged(self);
            *reinterpret_cast<u32*>(self + 0xc8) = nextFx;
        }
    }
    s16 idx = *reinterpret_cast<s16*>(self + 0x58);
    u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
    _InterlockedAnd16(reinterpret_cast<short*>(pFlags), static_cast<short>(0xffbf));
    ResetState_140D649B0(self);
    *reinterpret_cast<void (**)(u8*)>(self + 0x38) = BeamThink_140D418A0;
    EntSetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->m_flCurTime, nullptr);
    *reinterpret_cast<float*>(self + 0xb1c) = gpGlobals_14D4EC368->m_flCurTime;
}
