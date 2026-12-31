#include "game/client/local_player_handle.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct AnimationEntity
{
    u8 pad00[0x730];
    u8 hidden;
    u8 pad731[0x2b7];
    u64 teamMask;
    u8 pad9f0[0xd9c];
    u8 forceDraw;
    u8 pad178d[3];
    float start;
    volatile float end;
};

struct Globals
{
    byte pad[0x28];
    float time;
};

extern "C" Globals* g_pGlobals_14171F448;
extern "C" bool Ent_ShouldDrawBase_140618120(void*, int);

static FORCEINLINE AnimationEntity* GetLocalPlayer()
{
    return reinterpret_cast<AnimationEntity*>(ClientHandles::ResolveLocalPlayer<true>());
}
}

// @decomp va=0x1407d2380 symbol=Anim_ShouldDraw_1407D2380 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE bool Anim_ShouldDraw_1407D2380(AnimationEntity* self, int mode)
{
    AnimationEntity* local = GetLocalPlayer();
    if (self->hidden)
        goto checkTeam;
    {
        const float t = g_pGlobals_14171F448->time;
        if (!(t >= self->start) || !(self->end >= t))
            goto checkTeam;
        if (local && !local->hidden && t >= local->start && local->end >= t)
            goto base;
        if (self == local || !self->forceDraw)
            goto base;
        return true;
    }

checkTeam:
    if (local && (self->teamMask & local->teamMask) == 0)
        return true;

base:
    return Ent_ShouldDrawBase_140618120(self, mode);
}
