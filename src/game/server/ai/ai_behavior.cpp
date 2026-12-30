// Server AI behavior, condition flags, settings accessors, and navigator helpers.

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "mathlib/vector.h"

struct CAI_BaseActor;

struct CAI_BehaviorBase
{
    void** m_vtable;
    CAI_BaseActor* m_pOuter;
    u8 _pad10[0x39];
    u8 m_bEnabled;
};

struct CAI_ActModifiersEntry
{
    u8 _pad00[0x48];
    u64 m_value;
};

struct CUtlVectorEntry
{
    u8 _pad00[0x28];
    u64 m_size;
};

struct CAI_ScriptGoalEntity
{
    u8 _pad00[0x08];
    u32 m_hEntity;
};

struct CAI_Schedule
{
    s32 m_iScheduleID;
};

struct CAI_NavState
{
    u8 _pad00[0x10];
    u32 m_nFlags;
    u8 _pad14[0x08];
    f32 m_flParam1C;
    u8 _pad20[0x08];
    f32 m_flParam28;
    u8 _pad2C[0x30];
    s32 m_nPathCount;
    u8 _pad60[0x3C];
    s64 m_iNodePair;
    s32 m_iGoalNode;
};

struct CAI_Navigator
{
    void** m_vtable;
    CAI_BaseActor* m_pOuter;
    u8 _pad10[0x30];
    CAI_NavState* m_pPath;
};

struct CAI_SquadInfo
{
    u8 _pad00[0x50];
    s32 m_nMemberCount;
};

struct CAI_NavCapabilities
{
    u8 _pad00[0x158];
    u32 m_nMask;
};

struct CAI_SettingsRecord
{
    u8 _pad00[0x710];
    u8 m_block710[0x50];
    u8 m_block760[0x2AC];
    u32 m_nFieldA0C;
    u8 _padA10[0x6CC];
    u32 m_nField10DC;
    u8 _pad10E0[0x5AC];
    u8 m_block168C[0x50];
    u8 m_block16DC[0x50];
    u8 m_block172C[0x50];
    u8 m_block177C[0x50];
    u8 m_block17CC[0xA4];
    u64 m_nField1870;
    u8 _pad1878[0x6C];
    u8 m_bField18E4;
    u8 _pad18E5[0x6B];
    f32 m_flField1950;
    u8 _pad1954[0x4B0];
    f32 m_flField1E04;
    u8 _pad1E08[0x08];
};
static_assert(sizeof(CAI_SettingsRecord) == 0x1E10, "CAI_SettingsRecord size mismatch");

struct CAI_BaseActor
{
    void** m_vtable;
    u8 _pad08[0xCFC];
    s32 m_nStateD04;
    u8 _padD08[0xB8];
    u8 m_bBlockNav;
    u8 _padDC1[0x4BBF];
    CAI_Schedule* m_pCurSchedule;
    u8 _pad5988[0x18];
    s32 m_nActivityState;
    u8 _pad59A4[0x90];
    u32 m_afConditions[14];
    s32 m_nNPCState;
    s32 m_nIdealNPCState;
    u8 _pad5A74[0x14];
    u32 m_nInvertedFlag5A88;
    u8 _pad5A8C[0x94];
    s32 m_nGoalState;
    u8 _pad5B24[0x1C];
    s32 m_iSettingsIndex;
    u8 _pad5B44[0x04];
    CAI_NavState* m_pNavState;
    u8 _pad5B50[0xA8];
    u32 m_nFlags5BF8;
    u32 m_nFlags5BFC;
    u8 _pad5C00[0x28];
    CAI_NavCapabilities* m_pNavCaps;
    u8 _pad5C30[0x20];
    u32 m_hScriptGoalEnt;
    u8 _pad5C54[0x14];
    f32 m_flGoalTime;
    u8 _pad5C6C[0x164];
    CAI_SquadInfo* m_pSquad;
    u8 _pad5DD8[0x620];
    u32 m_nScheduleParam;
};

extern "C" {
extern CAI_SettingsRecord* g_pAISettingsTable;
extern const char* g_pszAIStateNames[8];
void AI_ResetGoalInternal(CAI_BaseActor* pActor);
}

// @decomp va=0x140eebaa0 symbol=CAI_SearchBehavior_CanSelect status=cleaned name=CAI_SearchBehavior::vfunc_12 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_SearchBehavior_CanSelect(const CAI_BehaviorBase* self)
{
    if (!self->m_bEnabled)
        return false;
    return self->m_pOuter->m_nNPCState < 3;
}

// @decomp va=0x140eebc00 symbol=CAI_PatrolBehavior_CanSelect status=cleaned name=CAI_PatrolBehavior::vfunc_12 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_PatrolBehavior_CanSelect(const CAI_BehaviorBase* self)
{
    if (!self->m_bEnabled)
        return false;
    return self->m_pOuter->m_nNPCState == 1;
}

// @decomp va=0x140ea5600 symbol=ActiveActModifiersDataOps_Reset status=cleaned name=ActiveActModifiersDataOps::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ActiveActModifiersDataOps_Reset(void* /*self*/, CAI_ActModifiersEntry** ppEntry)
{
    (*ppEntry)->m_value = 0;
}

// @decomp va=0x140ea5610 symbol=ActiveActModifiersDataOps_IsEmpty status=cleaned name=ActiveActModifiersDataOps::vfunc_2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ActiveActModifiersDataOps_IsEmpty(void* /*self*/, CAI_ActModifiersEntry** ppEntry)
{
    return (*ppEntry)->m_value == 0;
}

// @decomp va=0x140f3df30 symbol=CUtlVectorDataOps_IsEmpty status=cleaned name=CUtlVectorDataOps::vfunc_2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CUtlVectorDataOps_IsEmpty(void* /*self*/, CUtlVectorEntry** ppEntry)
{
    return (*ppEntry)->m_size == 0;
}

// @decomp va=0x140f3df40 symbol=CUtlVectorDataOps_Reset status=cleaned name=CUtlVectorDataOps::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CUtlVectorDataOps_Reset(void* /*self*/, CUtlVectorEntry** ppEntry)
{
    (*ppEntry)->m_size = 0;
}

// @decomp va=0x140ebfda0 symbol=CAI_GetNavParam1C status=cleaned name=CAI_GetNavParam1C subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetNavParam1C(const CAI_BaseActor* self)
{
    return self->m_pNavState->m_flParam1C;
}

// @decomp va=0x140ebfdc0 symbol=CAI_GetNavParam28 status=cleaned name=CAI_GetNavParam28 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetNavParam28(const CAI_BaseActor* self)
{
    return self->m_pNavState->m_flParam28;
}

// @decomp va=0x140ebfdd0 symbol=CAI_SetNavParam28 status=cleaned name=CAI_SetNavParam28 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetNavParam28(CAI_BaseActor* self, f32 val)
{
    self->m_pNavState->m_flParam28 = val;
}

// @decomp va=0x140ec12d0 symbol=CAI_SetInvertedFlag5A88 status=cleaned name=CAI_SetInvertedFlag5A88 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetInvertedFlag5A88(CAI_BaseActor* self, bool flag)
{
    self->m_nInvertedFlag5A88 = static_cast<u32>(flag) ^ 1u;
}

// @decomp va=0x140ec0280 symbol=CAI_HasNavCapabilityBits status=cleaned name=sub_140ec0280 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_HasNavCapabilityBits(const CAI_BaseActor* self, u32 mask)
{
    return ((self->m_pNavCaps->m_nMask & mask) & 0x7FFFFFFFu) != 0;
}

// @decomp va=0x140ebf710 symbol=CAI_ScriptSetGoalEnt status=cleaned name=CAI_BaseActor::ScriptSetGoalEnt subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_ScriptSetGoalEnt(CAI_BaseActor* self, const CAI_ScriptGoalEntity* pGoalEnt)
{
    if (!pGoalEnt)
    {
        DevWarning_8ddb70("ScriptSetGoalEnt: argument is not a valid entity");
        return;
    }
    self->m_hScriptGoalEnt = pGoalEnt->m_hEntity;
}

// @decomp va=0x140ebff20 symbol=CAI_GetScheduleParamIf5E status=cleaned name=sub_140ebff20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u32 CAI_GetScheduleParamIf5E(const CAI_BaseActor* self)
{
    if (self->m_pCurSchedule && self->m_pCurSchedule->m_iScheduleID == 0x5E)
        return self->m_nScheduleParam;
    return 0;
}

// @decomp va=0x140e81330 symbol=CAI_GetSettingsFloat1E04 status=cleaned name=sub_140e81330 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetSettingsFloat1E04(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_flField1E04;
}

// @decomp va=0x140e81450 symbol=CAI_GetSettingsFieldA0C status=cleaned name=sub_140e81450 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u32 CAI_GetSettingsFieldA0C(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_nFieldA0C;
}

// @decomp va=0x140e81470 symbol=CAI_GetSettingsBlock710 status=cleaned name=sub_140e81470 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_GetSettingsBlock710(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_block710;
}

// @decomp va=0x140e81490 symbol=CAI_GetSettingsBlock760 status=cleaned name=sub_140e81490 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_GetSettingsBlock760(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_block760;
}

// @decomp va=0x140e814b0 symbol=CAI_GetSettingsBlock168C status=cleaned name=sub_140e814b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_GetSettingsBlock168C(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_block168C;
}

// @decomp va=0x140e814d0 symbol=CAI_GetSettingsBlock16DC status=cleaned name=sub_140e814d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_GetSettingsBlock16DC(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_block16DC;
}

// @decomp va=0x140e814f0 symbol=CAI_GetSettingsBlock172C status=cleaned name=sub_140e814f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_GetSettingsBlock172C(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_block172C;
}

// @decomp va=0x140e81510 symbol=CAI_GetSettingsBlock177C status=cleaned name=sub_140e81510 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_GetSettingsBlock177C(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_block177C;
}

// @decomp va=0x140e81530 symbol=CAI_GetSettingsBlock17CC status=cleaned name=sub_140e81530 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_GetSettingsBlock17CC(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_block17CC;
}

// @decomp va=0x140e81550 symbol=CAI_GetSettingsField1870 status=cleaned name=sub_140e81550 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 CAI_GetSettingsField1870(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_nField1870;
}

// @decomp va=0x140e81570 symbol=CAI_GetSettingsField18E4 status=cleaned name=sub_140e81570 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8 CAI_GetSettingsField18E4(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_bField18E4;
}

// @decomp va=0x140e815e0 symbol=CAI_GetSettingsFloat1950 status=cleaned name=sub_140e815e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetSettingsFloat1950(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_flField1950;
}

// @decomp va=0x140e98130 symbol=CAI_GetSettingsField10DC status=cleaned name=sub_140e98130 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u32 CAI_GetSettingsField10DC(const CAI_BaseActor* self)
{
    return g_pAISettingsTable[self->m_iSettingsIndex].m_nField10DC;
}

// @decomp va=0x140e88220 symbol=CAI_HasConditionBit status=cleaned name=sub_140e88220 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_HasConditionBit(const CAI_BaseActor* self, s32 bit)
{
    return (self->m_afConditions[bit >> 5] & (1u << (bit & 31))) != 0;
}

// @decomp va=0x140ec0080 symbol=CAI_ClearGoalStateIf2 status=cleaned name=sub_140ec0080 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_ClearGoalStateIf2(CAI_BaseActor* self)
{
    s32 prev = self->m_nStateD04;
    self->m_nGoalState = -1;
    if (prev == 2)
        self->m_nStateD04 = 0;
}

// @decomp va=0x140ec0220 symbol=CAI_SetFlags5BFC status=cleaned name=sub_140ec0220 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetFlags5BFC(CAI_BaseActor* self, u32 mask, bool enable)
{
    if (enable)
        self->m_nFlags5BFC |= mask;
    else
        self->m_nFlags5BFC &= ~mask;
}

// @decomp va=0x140ec02a0 symbol=CAI_SetFlags5BF8 status=cleaned name=sub_140ec02a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetFlags5BF8(CAI_BaseActor* self, u32 mask, bool enable)
{
    if (enable)
        self->m_nFlags5BF8 |= mask;
    else
        self->m_nFlags5BF8 &= ~mask;
}

// @decomp va=0x140ebfee0 symbol=CAI_GetNPCStateName status=cleaned name=sub_140ebfee0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* CAI_GetNPCStateName(const CAI_BaseActor* self)
{
    s64 state = self->m_nNPCState;
    if (static_cast<u32>(state) <= 7u)
        return g_pszAIStateNames[state];
    return "invalid";
}

// @decomp va=0x140ebff00 symbol=CAI_GetIdealNPCStateName status=cleaned name=sub_140ebff00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* CAI_GetIdealNPCStateName(const CAI_BaseActor* self)
{
    s64 state = self->m_nIdealNPCState;
    if (static_cast<u32>(state) <= 7u)
        return g_pszAIStateNames[state];
    return "invalid";
}

// @decomp va=0x140ebfdf0 symbol=CAI_SetNavFlags6000 status=cleaned name=sub_140ebfdf0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetNavFlags6000(CAI_BaseActor* self, bool enable)
{
    u32 flags = self->m_nFlags5BF8;
    if (enable)
        self->m_nFlags5BF8 = flags | 0x6000u;
    else
        self->m_nFlags5BF8 = flags & ~0x6000u;
}

// @decomp va=0x140efe870 symbol=Nav_CompareZDescending status=cleaned name=sub_140efe870 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 Nav_CompareZDescending(const Vector* a, const Vector* b)
{
    return (b->z - a->z) >= 0.0f ? -1 : 1;
}
