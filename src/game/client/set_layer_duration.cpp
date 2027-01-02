// @decomp-flags /fp:precise
// @decomp-flags /d2SSAOptimizerCFG- /Os
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Weapon
{
    byte reserved[0x29c0];
    int slot;
};
struct Player
{
    byte reserved[0x257c];
    float start[8];
    float duration[8];
    byte padding[0x3068 - 0x25bc];
    void* state;
};
struct Globals
{
    byte reserved[16];
    float time;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" void ResetLayer_1408700B0(Player*, int);
}

// @decomp va=0x14086fe50 symbol=SetLayerDuration_14086FE50 status=cleaned name=SetLayerDuration subsys=client_entities
extern "C" DECOMP_NOINLINE void SetLayerDuration_14086FE50(Player* self, Weapon* weapon, int, float duration)
{
    int slot = weapon->slot;
    u32 layer;
    _addcarry_u32(0, slot, 1, &layer);
    if (self->state)
    {
        if (duration <= 0.f)
            return ResetLayer_1408700B0(self, layer);
        self->start[slot] = g_Globals_14171F448->time;
        self->duration[slot] = duration;
    }
}
