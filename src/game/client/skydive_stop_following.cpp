// @decomp-ltcg
#include "tier0/platform.h"

namespace ClientSkydive
{
struct Player;
struct Vector { float x, y, z; };
struct Methods
{
    void* reserved[0x550/8];
    Player* (*asPlayer)(void*);
};
struct Entity { Methods* methods; };
struct Slot { Entity* entity; u32 serial; byte pad[20]; };
struct Player
{
    byte data[0x118];
    u32 parent;
    byte pad[0x14c-0x11c];
    Vector origin;
    byte pad2[0x7fc-0x158];
    bool attached;
    byte pad3[0x4098-0x7fd];
    int state;
    byte pad4[0x40b0-0x409c];
    float start;
    float reserved;
    float speed;
    float target;
    byte pad5[0x10];
    float pitch, yaw;
    bool following;
    Vector velocity;
};

extern "C" Slot g_Entities_141F33F58[];
extern "C" void Update_1407C31C0(Player*);
extern "C" void CalcAbsolutePosition_14061F810(Player*);
extern "C" void Move_1408DF6F0(Player*, int, int, const Vector*, const Vector*);
extern "C" void SetParent_14061AE90(Player*, Entity*, int, int);
extern "C" void AngleVector_14042C150(const Vector*, Vector*);

static FORCEINLINE Player* Parent(u32 handle)
{
    if (handle != 0xffffffff)
    {
        Slot& slot = g_Entities_141F33F58[u16(handle)];
        if (slot.serial == handle >> 16 && slot.entity)
            return slot.entity->methods->asPlayer(slot.entity);
    }
    return nullptr;
}

static FORCEINLINE const Vector* Origin(Player* player)
{
    CalcAbsolutePosition_14061F810(player);
    return &player->origin;
}

// @decomp va=0x1408711a0 symbol=StopFollowing_1408711A0 status=cleaned name=StopFollowing subsys=client_entities
extern "C" DECOMP_NOINLINE void StopFollowing_1408711A0(Player* self)
{
    if (!self->attached || !self->state || !self->following)
        return;
    Update_1407C31C0(self);
    Player* parent = Parent(self->parent);
    if (parent)
    {
        Move_1408DF6F0(self, 0, 0, Origin(parent), Origin(self));
        self->start = parent->start;
        self->speed = parent->speed;
        self->target = parent->target;
        self->pitch = parent->pitch;
        self->yaw = parent->yaw;
    }
    else
    {
        Move_1408DF6F0(self, 0, 0, Origin(self), Origin(self));
    }
    SetParent_14061AE90(self, nullptr, 0, 0);
    self->following = false;
    Vector angles{self->pitch, self->yaw, 0.f}, forward;
    AngleVector_14042C150(&angles, &forward);
    const float speed = self->speed;
    forward.x = forward.x * speed;
    forward.y = forward.y * speed;
    forward.z = forward.z * speed;
    self->velocity.z = forward.z;
    self->velocity.x = forward.x;
    self->velocity.y = forward.y;
}
}
