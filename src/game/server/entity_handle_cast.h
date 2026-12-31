#pragma once
#include "game/server/entity_handle_lookup.h"

namespace ServerHandles
{
template<class T>
static FORCEINLINE T* ResolveEntity(const u32& handle)
{
    const u32 id = handle;
    if (handle == ~0u)
        return nullptr;
    if (g_EntInfoList_14241F1A8[u16(handle)].serial == handle >> 16)
        return reinterpret_cast<T*>(g_EntInfoList_14241F1A8[u16(id)].entity);
    return nullptr;
}

template<class T>
static FORCEINLINE T* ResolveByIndex(u32 handle)
{
    u32 index;
    _addcarry_u32(0, handle, 0, &index);
    if (handle == ~0u)
        return nullptr;
    const Entry& slot = g_EntInfoList_14241F1A8[u16(index)];
    return slot.serial == handle >> 16 ? reinterpret_cast<T*>(slot.entity) : nullptr;
}
}
