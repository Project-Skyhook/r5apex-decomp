// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_Player::vfunc_12 (PlayerDrawModel).
// ---------------------------------------------------------------------------

namespace PlayerRender
{
struct Angles
{
    float pitch, yaw, roll;
};

struct Player
{
    byte pad[0x164];
    Angles angles;
};

extern "C" void Invalidate_1407D7E40(Player*, int);
extern "C" int DrawModel_1405F1050(byte*, void*, int, void*);
extern "C" int *g_DrawPlayers_141F1A908;

static FORCEINLINE void SetAngles(Player *self, float pitch, float yaw, float roll)
{
    if (pitch != self->angles.pitch || yaw != self->angles.yaw || roll != self->angles.roll)
    {
        Invalidate_1407D7E40(self, 2);
        self->angles.pitch = pitch;
        self->angles.yaw = yaw;
        self->angles.roll = roll;
    }
}

// @decomp va=0x140681360 symbol=PlayerDrawModel_140681360 status=cleaned name=C_Player::vfunc_12 subsys=client_entities
extern "C" int PlayerDrawModel_140681360(byte *renderable, void *context, int flags, void *data)
{
    auto self = reinterpret_cast<Player*>(renderable - 0x10);
    Angles saved = *reinterpret_cast<Angles*>(renderable + 0x154);
    SetAngles(self, 0.0f, saved.yaw, saved.roll);
    if (!g_DrawPlayers_141F1A908[27])
        return 0;

    int result = DrawModel_1405F1050(renderable, context, flags, data);
    SetAngles(self, saved.pitch, saved.yaw, saved.roll);
    return result;
}
}
