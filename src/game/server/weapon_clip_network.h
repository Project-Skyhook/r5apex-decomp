#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkScript
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;

// The entity index is stored at a fixed displacement from each network variable.
static FORCEINLINE void MarkNetworkChange(const u8* indexAddress)
{
    int index = *reinterpret_cast<const u16*>(indexAddress);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
}
static FORCEINLINE void SetClip(u8* entity, u32 limit)
{
    const int count = *reinterpret_cast<int*>(entity + 0x1ac8);
    u32 value = count <= 0 ? 0 : count;
    if (limit < value)
        value = limit;
    u32& current = *reinterpret_cast<u32*>(entity + 0x1224);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}
}
