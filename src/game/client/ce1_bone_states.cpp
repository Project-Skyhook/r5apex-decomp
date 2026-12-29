#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: InvalidateBoneStates.
// ---------------------------------------------------------------------------

namespace
{
struct BoneState
{
    byte reserved[0x48];
    unsigned flags;
    byte reserved4C[4];
};

struct BoneStates
{
    BoneState* entries;
    byte reserved[0x10];
    int count;
    byte reserved1C[4];
};

struct ClientAnimating
{
    byte reserved[0x1098];
    BoneStates boneStates[2];
    bool active;
};
}

// @decomp va=0x1405ee630 symbol=InvalidateBoneStates_1405EE630 status=cleaned name=InvalidateBoneStates subsys=client_entities
extern "C" DECOMP_NOINLINE void InvalidateBoneStates_1405EE630(ClientAnimating* entity)
{
    entity->active = false;
    for (int i = 0; i < entity->boneStates[0].count; ++i)
        entity->boneStates[0].entries[i].flags |= 0x7fffffff;
    for (int i = 0; i < entity->boneStates[1].count; ++i)
        entity->boneStates[1].entries[i].flags |= 0x7fffffff;
}


