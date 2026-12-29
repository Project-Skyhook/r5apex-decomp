// @decomp-flags /fp:precise
// Server color correction entity enable/disable fade-think transitions.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    u8 pad[0x10];
    float time;
    u8 reserved[0x30];
    float interval;
    u8 gap[0x30];
    short* flags;
};

struct Context
{
    u8 pad[0x18];
    int tick;
    u8 reserved[4];
};

struct ColorCorrection
{
    u8 pad[0x58];
    u16 index;
    u8 reserved[0x3e];
    Context* contexts;
    u8 gap[0xa70];
    float fadeInDuration, fadeOutDuration;
    float fadeInWeight, fadeOutWeight;
    float fadeInStart, fadeOutStart;
    float maxWeight;
    u8 unknown;
    bool enabled;
    u8 master;
    bool clientSide;
    u8 tail[0xc];
    float weight;
};

extern "C" Globals* g_entityList_14D4EC368;
extern "C" int FindContext_140B5CCB0(ColorCorrection*, const char*);
extern "C" int AddContext_140B5CD50(ColorCorrection*, const char*);
extern "C" void CheckThink_140B5D0B0(ColorCorrection*, bool);

template<class T>
static FORCEINLINE void Set(ColorCorrection* self, T& field, const T& value)
{
    if (field != value)
    {
        int index = self->index;
        if (short(index) != -1)
            _InterlockedOr16(g_entityList_14D4EC368->flags + short(index) + 32, 0x200);
        field = value;
    }
}

static FORCEINLINE void Schedule(ColorCorrection* self, Globals* globals, const char* context)
{
    float interval = globals->interval;
    float time = globals->time + interval;
    int tick = time == -1.0f ? -1 : int(time / interval + 0.5f);
    int index = FindContext_140B5CCB0(self, context);
    if (index == -1)
        index = AddContext_140B5CD50(self, context);
    if (self->contexts[index].tick != tick)
        self->contexts[index].tick = tick;
    CheckThink_140B5D0B0(self, tick != -1);
}
}

// @decomp va=0x140d32dd0 symbol=ColorCorrection_Enable_140D32DD0 status=cleaned name=ColorCorrection_Enable subsys=server_and_world
extern "C" DECOMP_NOINLINE void ColorCorrection_Enable_140D32DD0(ColorCorrection* self)
{
    Set(self, self->enabled, true);
    if (self->fadeInDuration > 0.0f)
    {
        if (self->clientSide || (self->enabled && self->weight >= self->maxWeight))
            return;
        Set(self, self->enabled, true);
        Globals* globals = g_entityList_14D4EC368;
        self->fadeInStart = globals->time;
        self->fadeInWeight = self->weight;
        Schedule(self, globals, "ColorCorrectionFadeInThink");
    }
    else
        Set(self, self->weight, self->maxWeight);
}

// @decomp va=0x140d32f70 symbol=ColorCorrection_Disable_140D32F70 status=cleaned name=ColorCorrection_Disable subsys=server_and_world
extern "C" DECOMP_NOINLINE void ColorCorrection_Disable_140D32F70(ColorCorrection* self)
{
    Set(self, self->enabled, false);
    if (self->fadeOutDuration > 0.0f)
    {
        if (self->clientSide || (!self->enabled && self->weight <= 0.0f))
            return;
        Set(self, self->enabled, false);
        Globals* globals = g_entityList_14D4EC368;
        self->fadeOutStart = globals->time;
        self->fadeOutWeight = self->weight;
        Schedule(self, globals, "ColorCorrectionFadeOutThink");
    }
    else
        Set(self, self->weight, 0.0f);
}
