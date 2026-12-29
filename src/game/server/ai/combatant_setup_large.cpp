// Server CAI_Combatant spawn and offset target helpers.
#include "tier0/platform.h"

namespace AICombatant
{
struct Collision
{
    byte base[0x28];
    int flags;
};
struct Vector { float x, y, z; };
struct Entity
{
    void** methods;
    byte base[0x320];
    Collision collision;
    byte pad[0x15fc - 0x354];
    Vector offset;
    byte pad2[0x5a38 - 0x1608];
    u32 state;
    byte pad3[0x5bf8 - 0x5a3c];
    u32 capabilities;
    byte pad4[0x5e94 - 0x5bfc];
    int selector;
    byte pad5[0x6790 - 0x5e98];
    u64 data[2];
    int count;
    byte pad6[0x6a74 - 0x67a4];
    int lower, upper;
};
extern void SetType_140B72690(Collision*, int);
extern void SetFlags_140B72A90(Collision*, int);
extern void SetMoveType_140CFA4A0(Entity*, int, int);
}
using namespace AICombatant;

// @decomp va=0x140ef3030 symbol=AI_Combatant_Spawn_140EF3030 status=cleaned name=CAI_Combatant::Spawn subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_Combatant_Spawn_140EF3030(Entity* self)
{
    SetType_140B72690(&self->collision, 11);
    SetFlags_140B72A90(&self->collision, self->collision.flags | 0x10);
    SetMoveType_140CFA4A0(self, 3, 0);
    self->capabilities |= 0x35a40b;
    self->data[0] = 0;
    self->offset.x = 0;
    self->offset.y = 0;
    self->offset.z = 55;
    self->data[1] = 0;
    self->count = 0;
    self->lower = 2;
    self->upper = 3;
    self->selector = 102;
    using Finish = void (*)(Entity*);
    reinterpret_cast<Finish>(self->methods[385])(self);
}

// @decomp va=0x140ea4d80 symbol=AI_SetOffsetTarget_140EA4D80 status=cleaned name=AI_SetOffsetTarget subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetOffsetTarget_140EA4D80(Entity* self, byte* target)
{
    using Offset = const Vector* (*)(Entity*);
    using Apply = void (*)(Entity*, const Vector&, float, float, float);
    Vector offset = *reinterpret_cast<Offset>(self->methods[426])(self);
    const Vector& origin = *reinterpret_cast<Vector*>(target + 0x56c);
    Vector point{offset.x + origin.x, offset.y + origin.y, offset.z + origin.z};
    reinterpret_cast<Apply>(self->methods[441])(self, point, 0.7f, 3.0f, 0.5f);
    self->state |= 4;
}
