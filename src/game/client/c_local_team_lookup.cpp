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

static FORCEINLINE Entity* LocalPlayer()
{
    const u32 handle = g_Local_14172E9CC.raw;
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    return slot.serial == g_Local_14172E9CC.parts.serial ? slot.entity : nullptr;
}

struct Entity
{
    byte reserved[0x38];
    int index;
    byte gap[0x3f0 - 0x3c];
    int team;
};
struct Team { byte reserved[0xa14]; int id; };
extern "C" Team** g_Teams_16447CB18;
extern "C" int g_TeamCount_16447CB30;
extern "C" Team* GetPlayerTeam_1406CE2F0(int);

static FORCEINLINE Team* FindTeam(Entity* self)
{
    for (int i = 0; i < g_TeamCount_16447CB30; ++i)
    {
        if (g_Teams_16447CB18[i]->id == self->team)
            return g_Teams_16447CB18[i];
    }
    return nullptr;
}
}

// @decomp va=0x14061e3d0 symbol=IsOnLocalTeam_14061E3D0 status=cleaned name=IsOnLocalTeam subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsOnLocalTeam_14061E3D0(Entity* self)
{
    Team* team = FindTeam(self);
    Entity* local = LocalPlayer();
    return team == (local ? GetPlayerTeam_1406CE2F0(local->index) : nullptr);
}
