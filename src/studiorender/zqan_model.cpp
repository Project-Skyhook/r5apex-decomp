// Animation: returns the active model from the actor's active weapon.
#include "decomp_types.h"

namespace
{
struct Actor
{
    u8 pad[0x1434];
    int config;
    u8 gap[0x16B8 - 0x1438];
    u8* data;
    u8 pad2[0x173C - 0x16C0];
    int models[4];
    u8 pad3[0x2806 - 0x174C];
    u16 flags;
};

extern "C" Actor* GetActiveWeapon_1407D0870(Actor*);
extern "C" int GetWeaponModel_140A357D0(Actor*);
}

// @decomp va=0x1407d4390 symbol=GetActiveModel_1407D4390 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE int GetActiveModel_1407D4390(Actor* self)
{
    auto* weapon = GetActiveWeapon_1407D0870(self);
    if (weapon)
    {
        if ((weapon->config >= 0 && weapon->data[(s64(weapon->config) << 8) + 0x581D8]) || weapon->flags)
            return GetWeaponModel_140A357D0(weapon);
        const int model = self->models[*reinterpret_cast<int*>(weapon->data + 0x284)];
        if (model != -1)
            return model;
    }
    return self->models[0];
}
