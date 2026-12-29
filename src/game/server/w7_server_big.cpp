// Server-side world update: recompute squared distances from an origin for all target entities.

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <float.h>

struct DistTarget
{
    u8 pad00[0x554];
    Vector m_vecOrigin; // +0x554
    u8 pad560[0x5b0];
    f32 m_flDistSq;     // +0xb10
    u8 m_bDisabled;     // +0xb14
};

struct CUtlVectorDistTarget
{
    DistTarget** m_pMemory; // +0x00
    s64 m_nAlloc;           // +0x08
    s64 m_nGrow;            // +0x10
    s32 m_Size;             // +0x18
};

extern "C" CUtlVectorDistTarget g_DistTargetList;

// Updates each target's cached squared distance to origin (or FLT_MAX if disabled).
// @decomp va=0x140cb7bf0 symbol=DistTargets_UpdateDistances status=cleaned name=DistTargets::UpdateDistances subsys=server_and_world
extern "C" DECOMP_NOINLINE void DistTargets_UpdateDistances(const Vector* origin)
{
    s64 count = g_DistTargetList.m_Size;
    for (s64 i = 0; i < count; ++i)
    {
        DistTarget* ent = g_DistTargetList.m_pMemory[i];
        f32 distSq;
        if (!ent->m_bDisabled)
        {
            f32 dx = ent->m_vecOrigin.x - origin->x;
            f32 dy = ent->m_vecOrigin.y - origin->y;
            f32 dz = ent->m_vecOrigin.z - origin->z;
            distSq = dy * dy + dx * dx + dz * dz;
        }
        else
        {
            distSq = FLT_MAX;
        }
        ent->m_flDistSq = distSq;
    }
}
