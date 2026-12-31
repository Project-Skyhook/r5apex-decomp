#pragma once
#include "game/server/entity_handle_lookup.h"

namespace ServerHandles
{
// Use the low word of the handle as the slot and validate the serial before returning the entity.
template<class T>
static FORCEINLINE T* ResolveSlot(u32 handle, u16 index)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_EntInfoList_14241F1A8[index];
    return entry.serial == (handle >> 16) ? reinterpret_cast<T*>(entry.entity) : nullptr;
}
}
