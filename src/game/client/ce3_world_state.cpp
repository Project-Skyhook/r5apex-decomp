#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: C_World::vfunc_9 (UpdateClientWorldState).
// ---------------------------------------------------------------------------

namespace
{
struct WorldState
{
    byte reserved[0xa14];
    u32 currentValue;
    u32 previousValue;
    byte reserved2[0xa48 - 0xa1c];
    volatile byte state;
    byte previousState;
    byte reserved3[0xa60 - 0xa4a];
    byte firstDirty;
    byte reserved4[7];
    float firstValues[4];
    byte secondDirty;
    byte reserved5[7];
    float secondValues[4];
};

struct SharedState
{
    byte reserved[0x19];
    byte worldState;
};

extern "C" WorldState* g_WorldState_168160A78;
extern "C" SharedState* g_SharedState_141720698;
extern "C" __m128 g_FirstWorldValues_142302FE0;
extern "C" __m128 g_SecondWorldValues_142302FF0;
extern "C" void WorldBaseChanged_14061B960(WorldState*, int, float, float);
}

// @decomp va=0x1406e7030 symbol=UpdateClientWorldState status=cleaned name=C_World::vfunc_9 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateClientWorldState(WorldState* self, int type, float previous, float current)
{
    const u32 value = self->currentValue;
    const auto* world = g_WorldState_168160A78;
    _ReadWriteBarrier();
    self->previousValue = value;
    if (self->previousState != self->state)
    {
        auto* shared = g_SharedState_141720698;
        shared->worldState = world->firstDirty;
        self->previousState = self->state;
    }

    if (self->firstDirty)
    {
        g_FirstWorldValues_142302FE0 = _mm_loadu_ps(world->firstValues);
        self->firstDirty = 0;
    }
    if (self->secondDirty)
    {
        g_SecondWorldValues_142302FF0 = _mm_loadu_ps(world->secondValues);
        self->secondDirty = 0;
    }

    WorldBaseChanged_14061B960(self, type, previous, current);
}
