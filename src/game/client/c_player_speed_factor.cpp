// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

#include "mathlib/vector.h"
#include <math.h>

namespace
{
struct Entry
{
    void* entity;
    u32 serial;
    byte pad[20];
};
extern "C" Entry g_EntityList_141F33F58[];
struct Player
{
    byte pad[0x98];
    int flags;
    byte pad1[0x118 - 0x9c];
    u32 parent;
    byte pad2[0x3dc - 0x11c];
    u32 vehicle;
    byte pad3[0x1a68 - 0x3e0];
    float speed;
};

static FORCEINLINE void* Resolve(const u32& handle)
{
    if (static_cast<int>(handle) == -1)
        return nullptr;
    const auto& entry = g_EntityList_141F33F58[handle & 0xffff];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}

// @decomp va=0x14067e9c0 symbol=SpeedFactor_14067E9C0 status=cleaned name=SpeedFactor subsys=client_entities
extern "C" DECOMP_NOINLINE float SpeedFactor_14067E9C0(Player* player)
{
    if (Resolve(player->vehicle))
        return 0.f;
    if (player->flags & 0x200)
        return 0.f;
    if (Resolve(player->parent))
        return 0.f;
    float speed = float(fabs(double(player->speed)));
    float t = (speed - 250.f) / 1750.f;
    return 0.f + (t < 0.f ? 0.f : 1.f < t ? 1.f : t);
}
