#include "tier0/wide_bits.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "game/server/entity_handle_lookup.h"

static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

extern "C" u8* g_NetworkRules_14D4ECEF8;

// @decomp va=0x140b626c0 symbol=LookupNetworkSlot_140B626C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 LookupNetworkSlot_140B626C0(u32 id)
{
    const size_t index = size_t(id) >> 8;
    const size_t slot = u8(id);
    u32 handle = reinterpret_cast<u32*>(g_NetworkRules_14D4ECEF8 + 0xb80)[index];
    u8* entity = ResolveOwner(handle);
    if (entity)
        return reinterpret_cast<u32*>(PointerOps::ThroughSimd(entity) + 0xb14)[slot];
    return 0x3fff;
}

// @decomp va=0x140b62720 symbol=LookupNetworkEntity_140B62720 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE u8* LookupNetworkEntity_140B62720(u32 id)
{
    const size_t index = size_t(id) >> 8;
    const size_t slot = u8(id);
    u32 handleInput = reinterpret_cast<u32*>(g_NetworkRules_14D4ECEF8 + 0xb80)[index];
    const u32 handle = IndexOps::ThroughCarry(handleInput);
    auto entity = ResolveOwner(handle);
    if (entity)
        return ResolveOwner(reinterpret_cast<u32*>(entity + 0xf14)[WideOps::ThroughSimd(slot)]);
    return nullptr;
}
