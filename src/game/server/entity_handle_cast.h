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
}
