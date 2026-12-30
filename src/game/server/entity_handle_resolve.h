#pragma once
#include "game/server/entity_handle_lookup.h"

namespace ServerHandles
{
// Validate the complete handle before using its low word as a slot index.
static FORCEINLINE u8* ResolveHandle(const u32& handle)
{
    if (!IsAssigned(handle))
        return nullptr;
    const Entry& slot = g_EntInfoList_14241F1A8[handle & 0xffffu];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}
}
