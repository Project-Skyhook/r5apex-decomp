// @decomp-flags /fp:precise
#include "game/shared/entity_cone_collector.h"

namespace
{
extern "C" void** g_pTeamArr_165C56460;
extern "C" s32 g_TeamCount_165C56478;
extern "C" void UpdateAbsPosition_140D00790(void*);

struct Entity
{
    struct Methods
    {
        byte pad[0x2f0];
        bool (*CanCollect)(Entity*);
    }* methods;
    byte header[0x230 - 8];
    u32 flags;
    byte state[0x450 - 0x234];
    Vector origin;
    byte padding[0x594 - 0x45c];
    int team;
};

using ConeCollector = EntitySearch::ConeCollector<Entity>;

static FORCEINLINE void* GetTeamPtr(s32 id)
{
    if (id >= 0 && id < g_TeamCount_165C56478)
        return g_pTeamArr_165C56460[id];
    return nullptr;
}
}

// @decomp va=0x140bf9560 symbol=ConeCollector_Visit_140BF9560 status=cleaned name=ConeCollector::Visit subsys=particles
extern "C" DECOMP_NOINLINE bool ConeCollector_Visit_140BF9560(ConeCollector* self, Entity* ent)
{
    if (!ent->methods->CanCollect(ent))
        return true;
    void* teamA = GetTeamPtr(ent->team);
    void* teamB = GetTeamPtr(self->owner->team);
    if (teamA == teamB)
        return true;
    if (static_cast<u8>(ent->flags >> 11) & 1)
        UpdateAbsPosition_140D00790(ent);
    return EntitySearch::Collect(self, ent, ent->origin);
}
