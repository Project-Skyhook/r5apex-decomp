#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetActiveWeapon, ResolveEntity, CheckCollision.
// ---------------------------------------------------------------------------

namespace ClientEntityLookup
{
struct Entry { byte* entity; u32 serial; byte reserved[20]; };
extern "C" Entry g_Entities_141F33F58[];
extern "C" void** g_EntityList_1421B3FA8;
extern "C" void CollisionChanged_1407F12F0(byte*);

static FORCEINLINE byte* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_141F33F58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x1407d0870 symbol=GetActiveWeapon_1407D0870 status=cleaned name=GetActiveWeapon subsys=client_entities
extern "C" DECOMP_NOINLINE byte* GetActiveWeapon_1407D0870(byte* player)
{
    struct Inventory { byte data[0x44]; u32 handles[3]; };
    using Query = Inventory* (*)(byte*);
    Inventory* weapons = (*reinterpret_cast<Query**>(player))[0x850 / 8](player);
    for (u32 handle : weapons->handles)
        if (byte* weapon = Resolve(handle))
            return weapon;
    return nullptr;
}

// @decomp va=0x1408019a0 symbol=ResolveEntity_1408019A0 status=cleaned name=ResolveEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void* ResolveEntity_1408019A0(byte* object)
{
    using Lookup = void* (*)(void*, int*);
    using GetEntity = void* (*)(void*);
    int handle = *reinterpret_cast<int*>(object + 0x50);
    void* entry = reinterpret_cast<Lookup>(g_EntityList_1421B3FA8[3])(&g_EntityList_1421B3FA8, &handle);
    if (entry)
        return (*static_cast<GetEntity**>(entry))[6](entry);
    return nullptr;
}

// @decomp va=0x140801be0 symbol=CheckCollision_140801BE0 status=cleaned name=CheckCollision subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckCollision_140801BE0(byte* entity, byte* other, int group, int mask)
{
    using Query = bool (*)(byte*);
    if ((other && ((*reinterpret_cast<Query**>(other))[0x620 / 8](other)
        || Resolve(*reinterpret_cast<u32*>(entity + 0x43c)) == other))
        || ((mask & 0xeb0000) && !(*reinterpret_cast<int*>(entity + 0x4dc) & mask)))
        return false;
    if (*reinterpret_cast<int*>(entity + 0x4d8) == 1 && !(mask & 0x4000000))
        return false;
    if (other && !(*reinterpret_cast<volatile u64*>(other + 0x9e8) & *reinterpret_cast<u64*>(entity + 0x9e8)))
        return false;
    return true;
}
}
