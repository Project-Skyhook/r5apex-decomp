// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Lightning
{
    byte pad[0x5b4];
    u32 spawnFlags;
    byte gap[0xbc0 - 0x5b8];
    int m_active;
    byte gap2[0xbd8 - 0xbc4];
    float m_life;
};

struct Laser
{
    byte pad[0xc8];
    u32 m_fEffects;
};

extern "C" void UpdateLightning_140D42B00(Lightning*);
extern "C" void TurnOnLightning_140D40DD0(Lightning*);
extern "C" void Entity_ClearTimer_140D40EE0(Lightning*);
extern "C" void StrikeOnce_140D41080(Lightning*);
extern "C" void Door_HideWithChild_140D43B80(Laser*);
extern "C" void ClearFlagAndStartThink_140D43BF0(Laser*);
}

// @decomp va=0x140d40d50 size=36 symbol=ActivateLightning_140D40D50 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ActivateLightning_140D40D50(Lightning* self)
{
    if (self->m_life == 0.0f && !(byte(self->spawnFlags >> 3) & 1))
        UpdateLightning_140D42B00(self);
}

// @decomp va=0x140d40d80 size=14 symbol=Lightning_InputTurnOn_140D40D80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Lightning_InputTurnOn_140D40D80(Lightning* self)
{
    if (!self->m_active)
        TurnOnLightning_140D40DD0(self);
}

// @decomp va=0x140d40d90 size=14 symbol=Lightning_InputTurnOff_140D40D90 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Lightning_InputTurnOff_140D40D90(Lightning* self)
{
    if (self->m_active)
        Entity_ClearTimer_140D40EE0(self);
}

// @decomp va=0x140d40da0 size=18 symbol=Lightning_InputToggle_140D40DA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Lightning_InputToggle_140D40DA0(Lightning* self)
{
    if (self->m_active)
        Entity_ClearTimer_140D40EE0(self);
    else
        TurnOnLightning_140D40DD0(self);
}

// @decomp va=0x140d40dc0 size=5 symbol=Lightning_InputStrikeOnce_140D40DC0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Lightning_InputStrikeOnce_140D40DC0(Lightning* self)
{
    StrikeOnce_140D41080(self);
}

// @decomp va=0x140d43b20 size=18 symbol=Laser_InputTurnOn_140D43B20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Laser_InputTurnOn_140D43B20(Laser* self)
{
    if ((byte(self->m_fEffects >> 5) & 1))
        ClearFlagAndStartThink_140D43BF0(self);
}

// @decomp va=0x140d43b40 size=18 symbol=Laser_InputTurnOff_140D43B40 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Laser_InputTurnOff_140D43B40(Laser* self)
{
    if (!(byte(self->m_fEffects >> 5) & 1))
        Door_HideWithChild_140D43B80(self);
}

// @decomp va=0x140d43b60 size=22 symbol=Laser_InputToggle_140D43B60 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Laser_InputToggle_140D43B60(Laser* self)
{
    if (!(byte(self->m_fEffects >> 5) & 1))
        Door_HideWithChild_140D43B80(self);
    else
        ClearFlagAndStartThink_140D43BF0(self);
}
