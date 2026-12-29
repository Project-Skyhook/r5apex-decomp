// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: GetPlayerMinBounds, GetPlayerMaxBounds, and CPlayer::vfunc_362 (GetPlayerBoundsHeight) implementations.
#include "tier0/platform.h"
#include <math.h>

namespace
{
struct Vector
{
    float x, y, z;
};

struct Player
{
    byte reserved[0x234];
    volatile unsigned flags;
    byte padding[0x5f08 - 0x238];
    byte* external;
    byte padding2[0x6280 - 0x5f10];
    int type;
    byte padding3[0x65fc - 0x6284];
    Vector mins;
    Vector maxs;
    Vector alternateMins;
    Vector alternateMaxs;
};

extern "C" unsigned g_MinOffset_142387D60;
extern "C" unsigned g_MaxOffset_142387E38;
extern "C" unsigned g_BoundsOffset_1423864AC;
}

// @decomp va=0x140bf76c0 symbol=GetPlayerMinBounds_140BF76C0 status=cleaned name=GetPlayerMinBounds subsys=particles
extern "C" DECOMP_NOINLINE Vector* GetPlayerMinBounds_140BF76C0(Player* player)
{
    if (player->type && player->type != 5)
        return reinterpret_cast<Vector*>(player->external + g_BoundsOffset_1423864AC + g_MinOffset_142387D60);
    if (byte(player->flags >> 1) & 1)
        return &player->alternateMins;
    return &player->mins;
}

// @decomp va=0x140bf7710 symbol=GetPlayerMaxBounds_140BF7710 status=cleaned name=GetPlayerMaxBounds subsys=particles
extern "C" DECOMP_NOINLINE Vector* GetPlayerMaxBounds_140BF7710(Player* player)
{
    if (player->type && player->type != 5)
        return reinterpret_cast<Vector*>(player->external + g_BoundsOffset_1423864AC + g_MaxOffset_142387E38);
    if (byte(player->flags >> 1) & 1)
        return &player->alternateMaxs;
    return &player->maxs;
}

// @decomp va=0x140bf7760 symbol=GetPlayerBoundsHeight_140BF7760 status=cleaned name=CPlayer::vfunc_362 subsys=particles
extern "C" DECOMP_NOINLINE float GetPlayerBoundsHeight_140BF7760(Player* player)
{
    const Vector* maxs;
    const Vector* mins;
    const int type = player->type;
    const unsigned offset = g_BoundsOffset_1423864AC;
    if (type && type != 5)
        maxs = reinterpret_cast<Vector*>(player->external + g_MaxOffset_142387E38 + offset);
    else if (byte(player->flags >> 1) & 1)
        maxs = &player->alternateMaxs;
    else
        maxs = &player->maxs;
    if (type && type != 5)
        mins = reinterpret_cast<Vector*>(player->external + g_MinOffset_142387D60 + offset);
    else if (byte(player->flags >> 1) & 1)
        mins = &player->alternateMins;
    else
        mins = &player->mins;
    const float x = (maxs->x - mins->x) * 0.0f;
    const float y = (maxs->y - mins->y) * 0.0f;
    const float z = maxs->z - mins->z;
    return float(fabs(double(x + y + z)));
}
