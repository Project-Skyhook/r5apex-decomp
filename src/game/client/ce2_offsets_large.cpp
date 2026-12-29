#include "tier0/platform.h"

struct PlayerOffsetVector
{
    float x, y, z;
    void operator+=(const PlayerOffsetVector& value)
    {
        x += value.x;
        y += value.y;
        z += value.z;
    }
};

struct PlayerOffsets
{
    char pad[0x2F7C];
    PlayerOffsetVector translation;
    PlayerOffsetVector rotation;
};

// @decomp va=0x14067c150 symbol=Player_AddOffsets status=matched name=sub_14067c150 subsys=client_entities
extern "C" void Player_AddOffsets(PlayerOffsets* self, const PlayerOffsetVector& translation, const PlayerOffsetVector& rotation)
{
    self->translation += translation;
    self->rotation += rotation;
}
