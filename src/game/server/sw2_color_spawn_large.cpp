// Server CColorCorrection color correction spawn.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* g_Globals_14D4EC368;

struct ColorCorrection;
struct Methods
{
    void* slots[24];
    void (*precache)(ColorCorrection*);
};
struct ColorCorrection
{
    Methods* methods;
    byte pad[0x58 - 8];
    short index;
    byte reserved[0x98 - 0x5a];
    struct Think { void (*fn)(ColorCorrection*); byte pad[16]; int tick; int last; };
    Think* contexts;
    byte gap[0x328 - 0xa0];
    byte collision[0x5b4 - 0x328];
    unsigned spawnFlags;
    byte reserved2[0xb2c - 0x5b8];
    bool startDisabled, enabled, master, clientSide;
    byte reserved3[12];
    float weight;

    template<class T>
    FORCEINLINE void Set(T& target, const T& value)
    {
        if (target != value)
        {
            if (index != -1)
                _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
            target = value;
        }
    }
};
extern "C" void SetSolid_140B72690(void*, int);
extern "C" void Finish_140CFA810(ColorCorrection*);
extern "C" int Lookup_140B5CCB0(ColorCorrection*, const char*);
extern "C" int Add_140B5CD50(ColorCorrection*, const char*);
extern "C" void SetTick_140B5D0B0(ColorCorrection*, bool);
extern "C" void FadeIn_140D32AB0(ColorCorrection*);
extern "C" void FadeOut_140D32C50(ColorCorrection*);

static FORCEINLINE void SetThink(ColorCorrection* self, const char* context, void (*fn)(ColorCorrection*))
{
    int index = Lookup_140B5CCB0(self, context);
    if (index == -1)
        index = Add_140B5CD50(self, context);
    self->contexts[index].fn = fn;
    self->contexts[index].tick = -1;
    SetTick_140B5D0B0(self, false);
}
}

// @decomp va=0x140d32800 symbol=ColorCorrectionSpawn_140D32800 status=cleaned name=CColorCorrection::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ColorCorrectionSpawn_140D32800(ColorCorrection* self)
{
    self->methods->precache(self);
    SetSolid_140B72690(self->collision, 0);
    SetThink(self, "ColorCorrectionFadeInThink", FadeIn_140D32AB0);
    SetThink(self, "ColorCorrectionFadeOutThink", FadeOut_140D32C50);
    if (self->startDisabled)
    {
        self->Set(self->enabled, false);
        self->Set(self->weight, 0.0f);
    }
    else
    {
        self->Set(self->enabled, true);
        self->Set(self->weight, 1.0f);
    }
    self->Set(self->master, (self->spawnFlags & 1) != 0);
    self->Set(self->clientSide, (self->spawnFlags & 2) != 0);
    Finish_140CFA810(self);
}
