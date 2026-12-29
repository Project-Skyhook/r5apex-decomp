// Source Engine game/shared: ResolveZiplineEntity implementation.
#include "tier0/platform.h"
#include <intrin.h>

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x140fd8910 symbol=ResolveZiplineEntity_140FD8910 status=cleaned name=ResolveZiplineEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Entity* ResolveZiplineEntity_140FD8910(byte* entity)
{
    using Check = bool (*)(byte*);
    if ((*reinterpret_cast<Check**>(entity))[0x310 / 8](entity))
        return Resolve(*reinterpret_cast<u32*>(entity + 0xe64));
    if ((*reinterpret_cast<Check**>(entity))[0x318 / 8](entity))
        return Resolve(*reinterpret_cast<u32*>(entity + 0xb18));
    if ((*reinterpret_cast<Check**>(entity))[0x320 / 8](entity))
        return Resolve(*reinterpret_cast<u32*>(entity + 0xc98));
    return nullptr;
}
