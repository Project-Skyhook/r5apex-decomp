#pragma once

#include "game/client/local_player_handle.h"
#include "tier0/index_bits.h"

namespace ClientHandles
{
static FORCEINLINE u8* ResolveLocalByIndex(const LocalPlayerHandle& handle)
{
    if (handle.value == ~0u)
        return nullptr;

    const unsigned index = IndexOps::ThroughCarry<unsigned>(handle.fields.index);
    const auto& entry = g_ClientEntList_141F33F58[index];
    return entry.serial == handle.fields.serial ? static_cast<u8*>(entry.entity) : nullptr;
}
}
