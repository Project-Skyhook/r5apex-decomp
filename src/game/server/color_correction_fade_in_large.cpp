// Server CColorCorrection fade-in think update.
// @decomp-flags /fp:precise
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
    u8 tail[0xe];
    float weight;
};

extern "C" Globals* g_entityList_14D4EC368;
extern "C" int FindContext_140B5CCB0(ColorCorrection*, const char*);
extern "C" int AddContext_140B5CD50(ColorCorrection*, const char*);
extern "C" void CheckThink_140B5D0B0(ColorCorrection*, bool);
extern "C" void SetNextThink_140B5CEC0(ColorCorrection*, float, const char*);

static FORCEINLINE void Stop(ColorCorrection* self, const char* context)
{
    int index = FindContext_140B5CCB0(self, context);
    if (index == -1)
        index = AddContext_140B5CD50(self, context);
    if (self->contexts[index].tick != -1)
        self->contexts[index].tick = -1;
    CheckThink_140B5D0B0(self, false);
}

static FORCEINLINE float Clamp(float value, float low, float high)
{
    if (value < low)
        return low;
    return high < value ? high : value;
}

static FORCEINLINE void SetWeight(ColorCorrection* self, float weight)
{
    if (_mm_cvtss_f32(_mm_load_ss(&self->weight)) != weight)
    {
        int index = self->index;
        if (short(index) != -1)
            _InterlockedOr16(g_entityList_14D4EC368->flags + short(index) + 32, 0x200);
        self->weight = weight;
    }
}
}

// @decomp va=0x140d32ab0 symbol=ColorCorrection_FadeInThink_140D32AB0 status=cleaned name=ColorCorrection_FadeInThink subsys=server_and_world
extern "C" DECOMP_NOINLINE void ColorCorrection_FadeInThink_140D32AB0(ColorCorrection* __restrict self)
{
    const char* context = "ColorCorrectionFadeInThink";
    float duration = self->fadeInDuration;
    if (duration <= 0.0f || self->weight >= self->maxWeight || !self->enabled ||
        self->maxWeight == 0.0f || self->fadeInWeight >= self->maxWeight)
    {
        Stop(self, context);
        return;
    }

    if (self->fadeInWeight > 0.0f)
    {
        float ratio = Clamp(self->fadeInWeight / self->maxWeight, 0.0f, 0.99f);
        duration = float(duration * (1.0 - ratio));
    }

    float fraction = Clamp((g_entityList_14D4EC368->time - self->fadeInStart) / duration, 0.0f, 1.0f);
    float start = Clamp(self->fadeInWeight, 0.0f, 1.0f);
    self->fadeInWeight = start;
    SetWeight(self, start + (self->maxWeight - start) * fraction);
    SetNextThink_140B5CEC0(self, g_entityList_14D4EC368->time + g_entityList_14D4EC368->interval, context);
}
