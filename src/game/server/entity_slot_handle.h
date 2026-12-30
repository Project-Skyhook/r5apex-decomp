#pragma once
#include "game/server/entity_handle_lookup.h"

namespace ServerHandles
{
struct SlotHandle
{
    u32 index;

    FORCEINLINE u32 Index() const
    {
        return index == ~0u ? 65535u : index & 65535u;
    }

    template<bool fallback = true>
    FORCEINLINE u8* Resolve() const
    {
        u32 id = index;
        if (id == ~0u)
            return nullptr;
        u32 slotIndex = fallback ? Index() : u16(index);
        auto& slot = g_EntInfoList_14241F1A8[slotIndex];
        return slot.serial == id >> 16 ? slot.entity : nullptr;
    }

    FORCEINLINE bool IsValid() const
    {
        u32 id = index;
        if (id == ~0u)
            return false;
        auto& slot = g_EntInfoList_14241F1A8[Index()];
        return slot.serial == id >> 16 && slot.entity;
    }

    FORCEINLINE u8* GetAssigned() const
    {
        auto& slot = g_EntInfoList_14241F1A8[Index()];
        return slot.serial != index >> 16 ? nullptr : slot.entity;
    }
};
}
