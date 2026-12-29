// Animation: retrieves an actor's offhand entry.
#include "decomp_types.h"

namespace
{
struct Entry
{
    void* entity;
    u32 serial;
    u8 pad[20];
};
extern "C" Entry g_Entries_141F33F58[];
}

// @decomp va=0x1407cf7c0 symbol=Anim_GetOffhand_1407CF7C0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void* Anim_GetOffhand_1407CF7C0(u8* self, u32 index)
{
    const s8 slot = reinterpret_cast<s8*>(self + 0x1716)[index];
    if (slot == -1)
        return nullptr;
    using GetInventory = u8* (*)(u8*);
    auto* inventory = (*reinterpret_cast<GetInventory**>(self))[0x850 / 8](self);
    if (u8(slot) >= 6)
        return nullptr;
    const u32 handle = reinterpret_cast<u32*>(inventory + 0x2C)[slot];
    if (handle != ~0u)
    {
        const auto& entry = g_Entries_141F33F58[u16(handle)];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}
