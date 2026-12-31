#pragma once
#include "game/client/entity_handle_lookup.h"

namespace ClientHandles
{
union LocalPlayerHandle
{
    u32 value;
    struct { u16 index, serial; } fields;
};

extern "C" LocalPlayerHandle g_LocalPlayer_14172E9CC;

template <bool StageIndex = false>
static FORCEINLINE u8* ResolveLocalPlayer()
{
    u32 handle;
    _addcarry_u32(0, g_LocalPlayer_14172E9CC.value, 0, &handle);
    if (handle == ~0u)
        return nullptr;

    u32 index = handle;
    if (StageIndex)
        _addcarry_u32(0, handle, 0, &index);
    const auto& entry = g_ClientEntList_141F33F58[u16(index)];
    return entry.serial == static_cast<const volatile LocalPlayerHandle&>(g_LocalPlayer_14172E9CC).fields.serial ? entry.entity : nullptr;
}
}
