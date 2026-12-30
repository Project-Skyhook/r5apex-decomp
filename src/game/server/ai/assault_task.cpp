#include <intrin.h>
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <math.h>

namespace
{
struct CEntInfo
{
    void* m_pEntity;
    u32 m_SerialNumber;
    u32 m_pad8;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    u64 m_pad[2];
};

struct AssaultGoal
{
    u8 pad0[0xD8];
    u32 m_hGoalEnt;       // +0xD8
    u8 padDC[0x4];
    Vector m_vecGoalPos;  // +0xE0
    u8 padEC[0xC];
    u32 m_nFlagsF8;       // +0xF8
};

struct AssaultNav
{
    u8 pad0[0x8];
    u8* m_pOuter;         // +0x8
    u8 pad10[0x8];
    u32 m_nMode;          // +0x18
    u8 m_bFlag1C;         // +0x1C
    u8 pad1D[0x23];
    AssaultGoal* m_pGoal; // +0x40
    u8 pad48[0x34];
    u32 m_bHasPath;       // +0x7C
};

struct AssaultNPC
{
    void** vtable;
    u8 pad8[0x5978];
    u32* m_pCurSchedule;  // +0x5980
    u8 pad5988[0xC];
    u32 m_NPCState;       // +0x5994 (0x1665 * 4)
    u8 pad5998[0x290];
    AssaultNav* m_pNav;   // +0x5C28
    u8 pad5C30[0x1F0];
    u8 m_pathBlock[0x1B0];// +0x5E20 (0x1788 * 4)
    u32 m_nCount;         // +0x5FD0
};

struct CAI_AssaultBehavior
{
    u8 pad0[0x8];
    AssaultNPC* m_pOuter; // +0x8
    u8 pad10[0x28];
    u8 m_bTaskRunning;    // +0x38
    u8 pad39[0x17];
    Vector m_vecAssaultPos; // +0x50
    u32 m_hAssaultEnt;    // +0x5C
    u8 pad60[0x52];
    u8 m_bHitAssaultPoint;// +0xB2
};

extern "C" void TaskFail_140E9A0D0(AssaultNPC* npc, long long reason);
extern "C" bool TryMoveActivity_140EC6D40(AssaultNPC* npc);
extern "C" bool CheckDistance_140ED5D70(AssaultNPC* npc, float dist);
extern "C" bool CAI_AssaultBehavior_IsWithinGoal_nm4(CAI_AssaultBehavior* self);
extern "C" void UpdateAssault_140EE0310(CAI_AssaultBehavior* self);
extern "C" void StopActorBehavior_140F0C730(void* block);
extern "C" void AI_ResetNavigation_140F11410(AssaultNav* nav);
extern "C" void ClearNavGoal_140F19760(AssaultNav* nav);

extern "C" CEntInfo g_Entities_14241F1A8[];

static inline void* ResolveGoalEntity(u32 h)
{
    u32 serial;
    _addcarry_u32(0, 0, h >> 16, &serial);
    if (h != 0xFFFFFFFFu)
    {
        u32 idx = (u16)h;
        CEntInfo* base = g_Entities_14241F1A8;
        if (base[idx].m_SerialNumber == serial)
        {
            void* ent = base[idx].m_pEntity;
            _ReadBarrier();
            return ent;
        }
        return nullptr;
    }
    else
        return nullptr;
}

static inline void* ResolveAssaultEntity(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u32 idx;
    _addcarry_u32(0, 0, static_cast<u16>(h), &idx);
    auto* entry = g_Entities_14241F1A8 + idx;
    if (entry->m_SerialNumber != (h >> 16))
        return nullptr;
    return entry->m_pEntity;
}

}

// @decomp-flags /fp:precise
// @decomp va=0x140ee0ae0 symbol=AssaultRunTask_140EE0AE0 status=cleaned name=CAI_AssaultBehavior::RunTask subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AssaultRunTask_140EE0AE0(CAI_AssaultBehavior* self, const u32* pTask)
{
    AssaultNPC* npc = self->m_pOuter;
    switch (*pTask)
    {
    case 0x6A:
    {
        AssaultNav* nav = npc->m_pNav;
        if (nav->m_bHasPath != 0)
        {
            self->m_bTaskRunning = 0;
            return;
        }
        if (nav->m_pGoal->m_nFlagsF8 != 0)
        {
            switch (nav->m_nMode)
            {
            case 5:
            case 6:
            case 7:
                self->m_bTaskRunning = 0;
                return;
            default:
                break;
            }
        }

        if (!self->m_bHitAssaultPoint)
        {
            u32* sched = npc->m_pCurSchedule;
            if (sched && *sched == 0x7E)
            {
                typedef u64 (*Slot127Fn)(AssaultNPC*);
                if (((Slot127Fn)npc->vtable[127])(npc) != 0 || npc->m_nCount != 0)
                {
                    if (CAI_AssaultBehavior_IsWithinGoal_nm4(self))
                    {
                        if (TryMoveActivity_140EC6D40(npc))
                            return;
                        AssaultNPC* npc2 = self->m_pOuter;
                        StopActorBehavior_140F0C730(npc2->m_pathBlock);
                        if (npc2->m_NPCState != 4)
                            npc2->m_NPCState = 3;
                        AssaultNav* nav2 = self->m_pOuter->m_pNav;
                        ClearNavGoal_140F19760(nav2);
                        AI_ResetNavigation_140F11410(nav2);
                        nav2->m_bFlag1C = 1;
                        if (nav2->m_pOuter[0x5E02] == 2)
                            nav2->m_pOuter[0x5E02] = 0;
                        return;
                    }
                }
            }
        }

        self = reinterpret_cast<CAI_AssaultBehavior*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
        AssaultNPC* npc3 = self->m_pOuter;
        if (npc3->m_pNav->m_pGoal->m_nFlagsF8 == 0)
        {
            self->m_bTaskRunning = 0;
            return;
        }
        u32* sched = npc3->m_pCurSchedule;
        if (!sched || (u32)(*sched - 0x7E) > 1)
        {
            self->m_bTaskRunning = 0;
            return;
        }

        AssaultGoal* goal = npc->m_pNav->m_pGoal;
        void* goalEnt = ResolveGoalEntity(npc->m_pNav->m_pGoal->m_hGoalEnt);
        void* assaultEnt = ResolveAssaultEntity(self->m_hAssaultEnt);
        Vector goalPos = goal->m_vecGoalPos;
        Vector assaultPos = self->m_vecAssaultPos;

        if (goalEnt == assaultEnt && (float)fabs((double)(goalPos.z - assaultPos.z)) <= 16.0f)
        {
            float dx = goalPos.x - assaultPos.x;
            float dy = goalPos.y - assaultPos.y;
            if (dx * dx + dy * dy <= 1.0f)
            {
                self->m_bTaskRunning = 0;
                return;
            }
        }

        TaskFail_140E9A0D0(npc3, reinterpret_cast<long long>("Assault pos different than goal pos"));
        AssaultNav* nav2 = self->m_pOuter->m_pNav;
        ClearNavGoal_140F19760(nav2);
        AI_ResetNavigation_140F11410(nav2);
        nav2->m_bFlag1C = 1;
        if (nav2->m_pOuter[0x5E02] == 2)
            nav2->m_pOuter[0x5E02] = 0;
        return;
    }
    case 0x98:
        if (CheckDistance_140ED5D70(npc, 5.0f))
            UpdateAssault_140EE0310(self);
        return;
    default:
        self->m_bTaskRunning = 0;
        return;
    }
}
