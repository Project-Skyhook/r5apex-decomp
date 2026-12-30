#pragma once

#include "tier0/platform.h"

#include <intrin.h>

namespace EntityCollision
{
struct NetGlobals
{
    u8 pad_00[0x3c];
    s32 m_nGameMode;
};

struct TeamInfo
{
    u8 pad_00[0x51];
    u8 m_bFlag51;
    u8 pad_52[0x1e10 - 0x52];
};
static_assert(sizeof(TeamInfo) == 0x1e10, "TeamInfo size");

extern "C" NetGlobals* g_pNetGlobals_14D4EC368;
extern "C" TeamInfo* g_pTeamInfo_165E4B850;
extern "C" bool Teams_AreAllied_140BB6A40(s32 teamA, s32 teamB);

struct CollideVTable
{
    void* pad_00[0x2e8 / 8];
    bool (*IsPlayer)(void*);
    bool (*IsDead)(void*);
};

struct CollideEnt
{
    CollideVTable* vtbl;
    u8 pad_08[0x3a4 - 0x08];
    s32 m_nField3A4;        // +0x3a4
    u32 m_nMask3A8;         // +0x3a8
    u8 pad_3ac[0x499 - 0x3ac];
    u8 m_bFlag499;          // +0x499
    u8 pad_49a[0x594 - 0x49a];
    s32 m_nTeam;            // +0x594
    u8 pad_598[0xae8 - 0x598];
    u64 m_nCollideMask;     // +0xae8
    u8 pad_af0[0x5b40 - 0xaf0];
    s32 m_nTeamIdx;         // +0x5b40
};

template<bool sentry>
static FORCEINLINE s32 TeamIndex(CollideEnt* self)
{
    if (!sentry)
        return self->m_nTeamIdx;
    // Read the sentry team index after the group check.
    _ReadBarrier();
    s32 index = static_cast<const volatile s32&>(self->m_nTeamIdx);
    return index;
}

template<bool sentry>
static FORCEINLINE bool ShouldCollide(CollideEnt* self, CollideEnt* other, s32 group, u32 contentsMask)
{
    if (sentry && group >= 9 && group <= 12)
        return true;
    if (((group == 6 || group == 8) && other &&
         !g_pTeamInfo_165E4B850[TeamIndex<sentry>(self)].m_bFlag51 &&
         (self->m_bFlag499 ||
          (static_cast<u32>(g_pNetGlobals_14D4EC368->m_nGameMode - 1) <= 1u &&
           (self->m_nTeam < 2 || Teams_AreAllied_140BB6A40(self->m_nTeam, other->m_nTeam))) ||
          (other->vtbl->IsPlayer(other) && other->vtbl->IsDead(other)))) ||
        ((contentsMask & 0xeb0000u) && !(self->m_nMask3A8 & contentsMask)))
        return false;
    if (self->m_nField3A4 == 1 && !(contentsMask & (1u << 26)))
        return false;
    if (other && !(static_cast<volatile CollideEnt*>(other)->m_nCollideMask & self->m_nCollideMask))
        return false;
    return true;
}
}
