#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetViewPosition.
// ---------------------------------------------------------------------------

namespace
{
#pragma pack(push, 4)
struct Vector3
{
    union
    {
        double xy;
        struct { float x, y; };
    };
    union
    {
        unsigned zBits;
        float z;
    };
};
#pragma pack(pop)

struct ClientPlayer
{
    struct Methods
    {
        void* reserved[151];
        bool (*IsPlayer)(ClientPlayer*);
    }* methods;
    byte reserved08[0x14c - 8];
    Vector3 origin;
    byte reserved158[0x1ebc - 0x158];
    Vector3 angles;
    byte reserved1EC8[0x3a92 - 0x1ec8];
    bool useAdjustedAngles;
    bool adjustedAnglesValid;
};

struct EntitySlot
{
    ClientPlayer* entity;
    unsigned serial;
    byte reserved[20];
};

union EntityHandle
{
    unsigned value;
    struct
    {
        u16 index;
        u16 serial;
    } parts;
};

extern "C" const Vector3 g_ViewOrigin_164323548;
extern "C" const Vector3 g_ViewAngles_16434FEF8;
extern "C" EntityHandle g_LocalPlayer_14172E9CC;
extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" void ComputeOrigin_14061F810(ClientPlayer*);
extern "C" void ComputeViewAngles_140856C10(ClientPlayer*, Vector3*);

FORCEINLINE void Copy(Vector3& to, const Vector3& from)
{
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
}
}

// @decomp va=0x1405d6590 symbol=GetViewPosition_1405D6590 status=cleaned name=GetViewPosition subsys=client_entities
extern "C" DECOMP_NOINLINE void GetViewPosition_1405D6590(Vector3* position, Vector3* angles)
{
    Copy(*position, g_ViewOrigin_164323548);
    Copy(*angles, g_ViewAngles_16434FEF8);

    if (g_LocalPlayer_14172E9CC.value == 0xffffffff)
        return;

    const EntitySlot& slot = g_EntitySlots_141F33F58[g_LocalPlayer_14172E9CC.parts.index];
    if (slot.serial != g_LocalPlayer_14172E9CC.parts.serial)
        return;

    ClientPlayer* player = slot.entity;
    if (!player)
        return;

    ComputeOrigin_14061F810(player);
    Copy(*position, player->origin);

    Vector3 viewAngles;
    if (player->methods->IsPlayer(player) && player->useAdjustedAngles &&
        player->methods->IsPlayer(player) && player->adjustedAnglesValid)
    {
        ComputeViewAngles_140856C10(player, &viewAngles);
    }
    else
    {
        const double xy = player->angles.xy;
        const unsigned z = player->angles.zBits;
        viewAngles.xy = xy;
        viewAngles.zBits = z;
    }

    Copy(*angles, viewAngles);
}




