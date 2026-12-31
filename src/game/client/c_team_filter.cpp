// @decomp-flags /d2SSAOptimizer-
#include "game/client/local_player_handle.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[0x2c0 / 8];
        int (*GetTeam)(Entity*);
    }* methods;
    byte reserved[0x3f0 - 8];
    int team;
};
struct Filter { byte reserved[3]; bool excludeLocal; int mode; };
struct Context { Filter* filter; };
extern "C" bool IsFriendlyTeam_Client(u32, u32);
extern "C" bool TeamCheck_14082D8A0(u32, u32);
}

// @decomp va=0x1406ec790 symbol=MatchesTeamFilter_1406EC790 status=cleaned name=MatchesTeamFilter subsys=client_entities
extern "C" DECOMP_NOINLINE bool MatchesTeamFilter_1406EC790(Entity* self, const Context* ctx)
{
    auto* local = reinterpret_cast<Entity*>(ClientHandles::ResolveLocalPlayer<true>());
    if (!local)
        return false;
    if (self == local && ctx->filter->excludeLocal)
        return false;
    if (ctx->filter->mode == 0)
        return true;
    if (self->methods->GetTeam(self) < 2)
        return false;
    const int mode = ctx->filter->mode;
    if (mode == 1)
    {
        u32 bits;
        _addcarry_u32(0, static_cast<u32>(local->team), 0, &bits);
        const int team = static_cast<int>(bits);
        return IsFriendlyTeam_Client(self->methods->GetTeam(self), team);
    }
    if (mode == 2)
    {
        u32 bits;
        _addcarry_u32(0, static_cast<u32>(local->team), 0, &bits);
        const int team = static_cast<int>(bits);
        return TeamCheck_14082D8A0(self->methods->GetTeam(self), team);
    }
    return false;
}
