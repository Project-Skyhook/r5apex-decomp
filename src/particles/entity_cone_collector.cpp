// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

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

struct ConeCollector
{
    u8     pad_00[0x08];
    void** ents;       // +0x08
    float* dists;      // +0x10
    s32    count;      // +0x18
    float  minDot;     // +0x1c
    float  maxDist;    // +0x20
    u32    pad_24;
    Entity* owner;      // +0x28
    Vector forward;
    Vector origin;
};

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
    float dx = ent->origin.x - self->origin.x;
    float dy = ent->origin.y - self->origin.y;
    float dz = ent->origin.z - self->origin.z;
    float dist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx + dz * dz)));
    if (self->maxDist != 0.0f && dist > self->maxDist)
        return true;
    float dot = (dy * self->forward.y + dx * self->forward.x + dz * self->forward.z) / dist;
    if (!(self->minDot > dot))
    {
        self->ents[self->count] = ent;
        self->dists[self->count] = dist;
        self->count++;
    }
    return true;
}
