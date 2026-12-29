#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RemoveTrackedEntity.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    byte reserved[0x9dc];
    int listIndex;
};

extern "C" ClientEntity** g_TrackedEntities_164201428;
extern "C" int g_TrackedCount_164201440;
}

// @decomp va=0x140616820 symbol=RemoveTrackedEntity_140616820 status=cleaned name=RemoveTrackedEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveTrackedEntity_140616820(ClientEntity* entity)
{
    if (g_TrackedCount_164201440 > 0)
    {
        const int last = g_TrackedCount_164201440 - 1;
        if (entity->listIndex != last)
            g_TrackedEntities_164201428[entity->listIndex] = g_TrackedEntities_164201428[last];
        --g_TrackedCount_164201440;
    }

    if (entity->listIndex < g_TrackedCount_164201440)
        g_TrackedEntities_164201428[entity->listIndex]->listIndex = entity->listIndex;
    entity->listIndex = -1;
}

