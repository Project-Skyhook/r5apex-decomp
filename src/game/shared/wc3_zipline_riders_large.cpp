// Source Engine game/shared: UpdateZiplineRiders implementation.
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

extern "C" void Update_140CF7B80(byte*);
extern "C" void Detach_140F9E990(Entity*);
extern "C" void Remove_14102BF40(byte*, Entity*);

// @decomp va=0x140fd3980 symbol=UpdateZiplineRiders_140FD3980 status=cleaned name=UpdateZiplineRiders subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateZiplineRiders_140FD3980(byte* self)
{
    Update_140CF7B80(self);
    int count = *reinterpret_cast<int*>(self + 0xe50);
    for (int i = count - 1; i >= 0; --i)
    {
        u32 handle = *reinterpret_cast<u32*>(self + 0xd58 + i * 0x20);
        Entity* rider = Resolve(handle);
        if (!rider)
            continue;
        using Check = bool (*)(Entity*);
        if (static_cast<Check*>(rider->methods)[0x380 / 8](rider))
            Detach_140F9E990(rider);
        else
            Remove_14102BF40(self + 0xb10, rider);
    }
}
