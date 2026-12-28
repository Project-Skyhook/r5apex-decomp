// Server AI schedule names, hull bounds, capability flags, and settings helpers.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct CAI_Task
{
    u64 m_data;
};

struct CAI_ScheduleEx
{
    s32 m_iScheduleID;
    u8 _pad04[0x10];
    s32 m_iNumTasks;
    CAI_Task m_Tasks[1];
};

struct CAI_NavCapsEx
{
    u8 _pad00[0x158];
    u32 m_nMask;
};

struct CAI_MoveState
{
    u8 _pad00[0xB40];
    void* m_pMoveTarget;
    u32 _padB48;
    s32 m_nMoveMode;
};

struct CAI_SettingsEx
{
    u8 _pad00[0x10DC];
    s32 m_iField10DC;
    s32 m_iField10E0;
    u8 _pad10E4[0x840];
    f32 m_flField1924;
    u8 _pad1928[0x128];
    u8 m_bField1A50;
    u8 _pad1A51[0x3BF];
};
static_assert(sizeof(CAI_SettingsEx) == 0x1E10, "CAI_SettingsEx size mismatch");

struct CAI_BaseActorEx
{
    void** m_vtable;
    u8 _pad08[0x5970];
    CAI_ScheduleEx* m_pPrevSchedule;
    CAI_ScheduleEx* m_pCurSchedule;
    u8 _pad5988[0x08];
    s32 m_iCurTask;
    u8 _pad5994[0x1AC];
    s32 m_iSettingsIndex;
    u8 _pad5B44[0xE4];
    CAI_NavCapsEx* m_pNavCaps;
    u8 _pad5C30[0x258];
    CAI_MoveState* m_pMoveState;
    u8 _pad5E90[0x24];
    f32 m_flOverrideDist;
    u8 _pad5EB8[0x545];
    u8 m_bSpecialFlag63FD;
};

struct CAI_ComponentRef
{
    u8 _pad00[0x08];
    CAI_BaseActorEx* m_pOuter;
};

struct AI_HullEntry
{
    Vector m_vBounds;
    u8 _pad0C[0x34];
};
static_assert(sizeof(AI_HullEntry) == 0x40, "AI_HullEntry size mismatch");

struct AI_InitPosStruct
{
    u64 m_reserved;
    Vector m_vOrigin;
};

extern "C" {
extern CAI_SettingsEx* g_pAISettingsTableEx;
extern const char* g_pszAINavStrings[];
extern const char* g_pszScheduleNames[];
extern AI_HullEntry g_HullBoundsTable[];
extern Vector g_vDefaultAIOrigin;
}

// @decomp va=0x140ed65c0 symbol=CAI_GetCurTask status=cleaned name=CAI_BaseActor::GetCurTask subsys=ai_and_nav
extern "C" DECOMP_NOINLINE CAI_Task* CAI_GetCurTask(const CAI_BaseActorEx* self)
{
    CAI_ScheduleEx* pSchedule = self->m_pCurSchedule;
    if (!pSchedule)
        return nullptr;
    s32 idx = self->m_iCurTask;
    if (idx < 0 || idx >= pSchedule->m_iNumTasks)
        return nullptr;
    return &pSchedule->m_Tasks[idx];
}

// @decomp va=0x140e98150 symbol=CAI_GetSettingsString10DC status=cleaned name=sub_140e98150 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* CAI_GetSettingsString10DC(const CAI_BaseActorEx* self)
{
    return g_pszAINavStrings[g_pAISettingsTableEx[self->m_iSettingsIndex].m_iField10DC];
}

// @decomp va=0x140e98180 symbol=CAI_GetSettingsString10E0 status=cleaned name=sub_140e98180 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* CAI_GetSettingsString10E0(const CAI_BaseActorEx* self)
{
    return g_pszAINavStrings[g_pAISettingsTableEx[self->m_iSettingsIndex].m_iField10E0];
}

// @decomp va=0x140ec0240 symbol=CAI_SetNavCapabilityBits status=cleaned name=sub_140ec0240 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetNavCapabilityBits(CAI_BaseActorEx* self, u32 mask, bool enable)
{
    CAI_NavCapsEx* caps = self->m_pNavCaps;
    mask &= 0x7FFFFFFFu;
    if (enable)
        caps->m_nMask |= mask;
    else
        caps->m_nMask &= ~mask;
}

// @decomp va=0x140e9a7b0 symbol=CAI_GetOverrideOrSettingsDist status=cleaned name=sub_140e9a7b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetOverrideOrSettingsDist(const CAI_BaseActorEx* self)
{
    f32 d = self->m_flOverrideDist;
    if (d >= 0.0f)
        return d;
    return g_pAISettingsTableEx[self->m_iSettingsIndex].m_flField1924;
}

// @decomp va=0x140ee4180 symbol=CAI_IsMoveStateIdle status=cleaned name=sub_140ee4180 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_IsMoveStateIdle(const CAI_ComponentRef* self)
{
    CAI_MoveState* pMove = self->m_pOuter->m_pMoveState;
    if (!pMove)
        return true;
    s32 mode = pMove->m_nMoveMode;
    if (mode == 2)
        return pMove->m_pMoveTarget == nullptr;
    return mode == 1;
}
