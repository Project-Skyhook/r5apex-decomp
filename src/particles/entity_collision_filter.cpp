// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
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

}

// @decomp va=0x140b3d6e0 symbol=Entity_ShouldCollide_140B3D6E0 status=cleaned name=shared_vfunc_b3d6e0 subsys=particles
extern "C" DECOMP_NOINLINE bool Entity_ShouldCollide_140B3D6E0(CollideEnt* self, CollideEnt* other, s32 group, u32 contentsMask)
{
    if (((group == 6 || group == 8) && other && !g_pTeamInfo_165E4B850[self->m_nTeamIdx].m_bFlag51 &&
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
