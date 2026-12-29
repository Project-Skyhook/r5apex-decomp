// @decomp-flags /d2SSAOptimizer-
// Server networked entity handle field setters.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;

struct Entity { void* table; u32 handle; };
struct Entry { Entity* entity; u32 serial; u8 reserved[36]; };
extern "C" Entry g_Entries_14241F1A8[];

template<size_t IndexOffset>
static FORCEINLINE void Assign(u8* self, Entity* value)
{
    u32* field = reinterpret_cast<u32*>(self + IndexOffset);
    u32 handle = *field;
    Entity* current;
    if (handle != 0xffffffff)
    {
        Entry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == (handle >> 16))
            current = entry.entity;
        else
            current = nullptr;
    }
    else
        current = nullptr;
    if (current != value)
    {
        int index = *reinterpret_cast<u16*>(self + 0x58);
        if ((short)index != -1)
            _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
        if (value)
        {
            *field = value->handle;
            return;
        }
        *field = 0xffffffff;
    }
}
}

// @decomp va=0x141038200 symbol=SetCombatHandle_141038200 status=cleaned name=SetCombatHandle_1038200 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetCombatHandle_141038200(u8* self, Entity* value)
{
    Assign<0x6664>(self, value);
}

// @decomp va=0x14101f280 symbol=SetCombatHandle_14101F280 status=cleaned name=SetCombatHandle_101F280 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetCombatHandle_14101F280(u8* self, Entity* value)
{
    Assign<0x1588>(self, value);
}
