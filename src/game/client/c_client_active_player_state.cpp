#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[0x2c0 / 8];
        int (*GetTeam)(Entity*);
    }* methods;
    byte reserved[0x30];
    int index;
    byte gap[0x2188 - 0x3c];
    Vector position;
};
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
extern "C" volatile Handle g_Active_141732B04;

static FORCEINLINE Entity* Resolve(const volatile Handle& source)
{
    const u32 handle = source.raw;
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    return slot.serial == source.parts.serial ? slot.entity : nullptr;
}
extern "C" bool Friendly_14082D9C0(int, int);
extern "C" void GetPosition_14086B1F0(Entity*, Vector*, void*);
extern "C" byte g_Flags_1681A0A80[];
}

// @decomp va=0x14061d440 symbol=HasActivePlayer_14061D440 status=cleaned name=HasActivePlayer subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasActivePlayer_14061D440()
{
    Entity* active = Resolve(g_Active_141732B04);
    if (!active || !g_Flags_1681A0A80[static_cast<s64>(active->index) - 1])
        return false;
    if (Resolve(g_Local_14172E9CC))
        return true;
    return false;
}

// @decomp va=0x140905250 symbol=GetTeamOpacity_140905250 status=cleaned name=GetTeamOpacity subsys=client_entities
extern "C" DECOMP_NOINLINE float GetTeamOpacity_140905250(Entity* other)
{
    Entity* local = Resolve(g_Local_14172E9CC);
    if (!local)
        return 1.0f;
    if (other)
    {
        int team = other->methods->GetTeam(other);
        if (Friendly_14082D9C0(local->methods->GetTeam(local), team))
            return 1.0f;
    }
    return 0.0f;
}

// @decomp va=0x14071b8d0 symbol=UpdateActivePosition_14071B8D0 status=cleaned name=UpdateActivePosition subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateActivePosition_14071B8D0(void*, void* source)
{
    Entity* active = Resolve(g_Active_141732B04);
    if (active)
    {
        Vector position;
        GetPosition_14086B1F0(active, &position, source);
        active->position.x = position.x;
        active->position.y = position.y;
        active->position.z = position.z;
    }
}
