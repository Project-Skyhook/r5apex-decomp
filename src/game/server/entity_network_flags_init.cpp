// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    u8 reserved[0x78];
    u8* m_pEdicts;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void NotifyEdict_140D649B0(u8*);
}

// @decomp va=0x140cfaa40 size=105 symbol=InitializeEntityNetworkFlags_140CFAA40 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitializeEntityNetworkFlags_140CFAA40(u8* self)
{
    auto idx = *reinterpret_cast<s16*>(self + 0x58);
    // Publish the index before notifying the edict of each flag change.
    *reinterpret_cast<volatile s32*>(self + 0x70) = (idx != -1) ? idx : 0;

    u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(*reinterpret_cast<s16*>(self + 0x58)) * 2 + 0x40);
    _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x10);
    NotifyEdict_140D649B0(self);
    u16* pFlags2 = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(*reinterpret_cast<s16*>(self + 0x58)) * 2 + 0x40);
    _InterlockedOr16(reinterpret_cast<short*>(pFlags2), 0x20);
    NotifyEdict_140D649B0(self);
}
