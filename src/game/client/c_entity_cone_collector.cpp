// @decomp-flags /fp:precise
#include "game/shared/entity_cone_collector.h"

namespace
{
struct Team
{
    byte pad[0xa14];
    int id;
};
extern "C" Team** g_Teams_16447CB18;
extern "C" int g_TeamCount_16447CB30;

struct Entity
{
    struct Methods
    {
        byte pad[0x40];
        const Vector* (*Origin)(Entity*);
        byte gap[0x4c0 - 0x48];
        bool (*CanCollect)(Entity*);
    }* methods;
    byte pad[0x3f0 - 8];
    int team;
};

using ConeCollector = EntitySearch::ConeCollector<Entity>;

static FORCEINLINE Team* GetTeamPtr(int id)
{
    for (int i = 0; i < g_TeamCount_16447CB30; ++i)
    {
        if (g_Teams_16447CB18[i]->id == id)
            return g_Teams_16447CB18[i];
    }
    return nullptr;
}
}

// @decomp va=0x14086dbf0 symbol=ConeCollector_Visit_14086DBF0 status=cleaned name=ConeCollector::Visit subsys=client_entities
extern "C" DECOMP_NOINLINE bool ConeCollector_Visit_14086DBF0(ConeCollector* self, Entity* ent)
{
    if (!ent->methods->CanCollect(ent))
        return true;
    void* teamA = GetTeamPtr(ent->team);
    void* teamB = GetTeamPtr(self->owner->team);
    if (teamA == teamB)
        return true;
    const Vector& origin = *ent->methods->Origin(ent);
    return EntitySearch::Collect(self, ent, origin);
}
