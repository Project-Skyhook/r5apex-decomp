// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: TurretThink implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ThinkSlot
{
    void (*callback)(byte*);
    byte data[0x10];
    int tick;
    int lastTick;
};

struct GlobalState
{
    byte pad[0x10];
    float time;
    byte gap1[0x1c];
    float frameTime;
    byte gap2[0x10];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void UpdateThink_140B5D0B0(byte*, bool);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_140B5CCB0(self, name);
    if (index == -1)
        index = RegisterThink_140B5CD50(self, name);
    return index;
}

static FORCEINLINE void Reschedule(byte* self, const char* name)
{
    float time = g_ThinkGlobals_14D4EC368->time;
    int tick = time == -1.0f ? -1 : int(0.5f + time / g_ThinkGlobals_14D4EC368->interval);
    int index = GetIndex(self, name);
    if (Field<ThinkSlot*>(self, 0x98)[index].tick != tick)
        Field<ThinkSlot*>(self, 0x98)[index].tick = tick;
    UpdateThink_140B5D0B0(self, tick != -1);
}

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

extern "C" void AdvanceAnimation_140B44880(byte*, float, bool);
extern "C" void WeaponThink_141005120(Entity*);

// @decomp va=0x140fbce30 symbol=TurretThink_140FBCE30 status=cleaned name=TurretThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TurretThink_140FBCE30(byte* self)
{
    Reschedule(self, "TurretThink");
    if (self[0xdc0])
        AdvanceAnimation_140B44880(self, Field<float>(self, 0xfe4), true);

    int i = 0;
    size_t left = 9;
    for (const u32* weapons = reinterpret_cast<const u32*>(self + 0x1690); left; ++i, ++weapons, --left)
    {
        if (unsigned(i) >= 9)
            continue;
        Entity* weapon = Resolve(*weapons);
        if (weapon)
            WeaponThink_141005120(weapon);
    }
}
