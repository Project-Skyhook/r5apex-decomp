#include "tier0/platform.h"


namespace
{
struct Entity;
struct Slot
{
    Entity* entity;
    u32 serial;
    byte reserved[20];
};
union Handle
{
    u32 raw;
    struct { u16 index; u16 serial; } parts;
};
extern "C" Slot g_Slots_141F33F58[];
extern "C" volatile Handle g_Local_14172E9CC;
extern "C" byte __ImageBase;
static FORCEINLINE Entity* Resolve(const volatile Handle& source)
{
    const u32 handle = source.raw;
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    return slot.serial == source.parts.serial ? slot.entity : nullptr;
}
}

// @decomp va=0x14074cd60 symbol=GetIndexedPlayer_14074CD60 status=cleaned name=GetIndexedPlayer subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* GetIndexedPlayer_14074CD60(int index)
{
    const u32* localMask = reinterpret_cast<const u32*>(reinterpret_cast<uintptr_t>(&__ImageBase) + 0x2447f760);
    Entity* const* players = reinterpret_cast<Entity* const*>(reinterpret_cast<uintptr_t>(&__ImageBase) + 0xd474df0);
    if (localMask[static_cast<s64>(index) >> 5] & (1u << (index & 31)))
        return Resolve(g_Local_14172E9CC);
    return players[index];
}
