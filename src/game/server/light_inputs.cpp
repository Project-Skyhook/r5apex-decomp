#include "tier0/platform.h"

namespace
{
struct Light
{
    byte pad[0x5b4];
    u32 spawnFlags;
};

struct Spotlight
{
    byte pad[0xb10];
    bool m_bSpotlightOn;
    bool m_bEfficientSpotlight;
    byte gap[0xb3c - 0xb12];
    u32 m_hSpotlight;
};

extern "C" void CreateSpotlight(Spotlight*);
extern "C" void ClearPairContexts(Spotlight*);
extern "C" void ForceSpotlightUpdate_140DED3E0(Spotlight*);
extern "C" void TurnLightOn_140C94D80(Light*);
extern "C" void CommitStringAAndSetFlag_140C94E00(Light*);
}

// @decomp va=0x140c94e70 size=5 symbol=Light_InputTurnOn_140C94E70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Light_InputTurnOn_140C94E70(Light* self)
{
    TurnLightOn_140C94D80(self);
}

// @decomp va=0x140c94e80 size=5 symbol=Light_InputTurnOff_140C94E80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Light_InputTurnOff_140C94E80(Light* self)
{
    CommitStringAAndSetFlag_140C94E00(self);
}

// @decomp va=0x140c94e90 size=18 symbol=Light_InputToggle_140C94E90 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Light_InputToggle_140C94E90(Light* self)
{
    if (self->spawnFlags & 1)
        TurnLightOn_140C94D80(self);
    else
        CommitStringAAndSetFlag_140C94E00(self);
}

// @decomp va=0x140ded970 size=30 symbol=Spotlight_InputLightOn_140DED970 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Spotlight_InputLightOn_140DED970(Spotlight* self)
{
    if (!self->m_bSpotlightOn)
    {
        self->m_bSpotlightOn = true;
        if (self->m_bEfficientSpotlight)
            CreateSpotlight(self);
    }
}

// @decomp va=0x140ded990 size=30 symbol=Spotlight_InputLightOff_140DED990 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Spotlight_InputLightOff_140DED990(Spotlight* self)
{
    if (self->m_bSpotlightOn)
    {
        self->m_bSpotlightOn = false;
        if (self->m_bEfficientSpotlight)
            ClearPairContexts(self);
    }
}

// @decomp va=0x140deda10 size=5 symbol=Spotlight_InputForceUpdate_140DEDA10 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Spotlight_InputForceUpdate_140DEDA10(Spotlight* self)
{
    ForceSpotlightUpdate_140DED3E0(self);
}
