#pragma once

#include "game/server/entity_handle_lookup.h"

namespace ServerHandles
{
struct ParentHandle
{
    u32 index;

    FORCEINLINE bool IsValid() const
    {
        if (index == ~0u)
            return false;
        auto& slot = g_EntInfoList_14241F1A8[u16(index)];
        return slot.serial == index >> 16 && slot.entity;
    }

    FORCEINLINE u8* GetAssigned() const
    {
        auto& slot = g_EntInfoList_14241F1A8[u16(index)];
        return slot.serial != index >> 16 ? nullptr : slot.entity;
    }
};
}
