#include "game/client/entity_handle_lookup.h"

namespace
{
struct GlobalVars
{
    byte reserved[0x10];
    s32 currentTimeBits;
};

extern "C" GlobalVars* g_ClientGlobals_14171F448;
extern "C" void ResetParent_14061AE90(u8*, u8*, s32, s32);

static FORCEINLINE u8* ResolveParent(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = ClientHandles::g_ClientEntList_141F33F58[handle & 0xffffu];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}
}

// @decomp va=0x14063eee0 symbol=ResetTitanClientState_14063EEE0 status=cleaned name=ResetTitanClientState subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetTitanClientState_14063EEE0(u8* __restrict self)
{
    self[0x1a93] = 1;
    self[0x1a94] = 1;
    self[0x1a90] = 0;
    self[0x1a91] = 0;
    self[0x1a92] = 0;
    *reinterpret_cast<s32*>(self + 0x1aa8) = g_ClientGlobals_14171F448->currentTimeBits;
    *reinterpret_cast<s32*>(self + 0x1abc) = 0;
    *reinterpret_cast<float*>(self + 0x1ac0) = -1.0f;
    const auto& parent = *reinterpret_cast<const u32*>(self + 0x1a40);
    return ResetParent_14061AE90(ResolveParent(parent), nullptr, 0, 0);
}
