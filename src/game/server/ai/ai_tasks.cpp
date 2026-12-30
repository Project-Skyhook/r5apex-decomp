// Server AI task helpers, trace enumerators, behavior thinkers, and motor utilities.
// Server AI task selection, schedule queries, condition checks, and script bindings
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "vscript/script_instance.h"
#include <intrin.h>

using namespace ScriptBinding;

struct CAI_BehaviorItemVTable_AT
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void OnUpdate() = 0; // +0x80
};

struct CAI_ActorVTable_AT
{
    virtual void _v00() = 0; virtual void _v01() = 0; virtual void _v02() = 0; virtual void _v03() = 0;
    virtual void _v04() = 0; virtual void _v05() = 0; virtual void _v06() = 0; virtual void _v07() = 0;
    virtual void _v08() = 0; virtual void _v09() = 0; virtual void _v0a() = 0; virtual void _v0b() = 0;
    virtual void _v0c() = 0; virtual void _v0d() = 0; virtual void _v0e() = 0; virtual void _v0f() = 0;
    virtual void _v10() = 0; virtual void _v11() = 0; virtual void _v12() = 0; virtual void _v13() = 0;
    virtual void _v14() = 0; virtual void _v15() = 0; virtual void _v16() = 0; virtual void _v17() = 0;
    virtual void _v18() = 0; virtual void _v19() = 0; virtual void _v1a() = 0; virtual void _v1b() = 0;
    virtual void _v1c() = 0; virtual void _v1d() = 0; virtual void _v1e() = 0; virtual void _v1f() = 0;
    virtual void _v20() = 0; virtual void _v21() = 0; virtual void _v22() = 0; virtual void _v23() = 0;
    virtual void _v24() = 0; virtual void _v25() = 0; virtual void _v26() = 0; virtual void _v27() = 0;
    virtual void _v28() = 0; virtual void _v29() = 0; virtual void _v2a() = 0; virtual void _v2b() = 0;
    virtual void _v2c() = 0; virtual void _v2d() = 0; virtual void _v2e() = 0; virtual void _v2f() = 0;
    virtual void _v30() = 0; virtual void _v31() = 0; virtual void _v32() = 0; virtual void _v33() = 0;
    virtual void _v34() = 0; virtual void _v35() = 0; virtual void _v36() = 0; virtual void _v37() = 0;
    virtual void _v38() = 0; virtual void _v39() = 0; virtual void _v3a() = 0; virtual void _v3b() = 0;
    virtual void _v3c() = 0; virtual void _v3d() = 0; virtual void _v3e() = 0; virtual void _v3f() = 0;
    virtual void _v40() = 0; virtual void _v41() = 0; virtual void _v42() = 0; virtual void _v43() = 0;
    virtual void _v44() = 0; virtual void _v45() = 0; virtual void _v46() = 0; virtual void _v47() = 0;
    virtual void _v48() = 0; virtual void _v49() = 0; virtual void _v4a() = 0; virtual void _v4b() = 0;
    virtual void _v4c() = 0; virtual void _v4d() = 0; virtual void _v4e() = 0; virtual void _v4f() = 0;
    virtual void _v50() = 0; virtual void _v51() = 0; virtual void _v52() = 0; virtual void _v53() = 0;
    virtual void _v54() = 0; virtual void _v55() = 0; virtual void _v56() = 0; virtual void _v57() = 0;
    virtual void _v58() = 0; virtual void _v59() = 0; virtual void _v5a() = 0; virtual void _v5b() = 0;
    virtual void _v5c() = 0; virtual void _v5d() = 0; virtual void _v5e() = 0; virtual void _v5f() = 0;
    virtual void _v60() = 0; virtual void _v61() = 0; virtual void _v62() = 0; virtual void _v63() = 0;
    virtual void _v64() = 0; virtual void _v65() = 0; virtual void _v66() = 0; virtual void _v67() = 0;
    virtual void _v68() = 0; virtual void _v69() = 0; virtual void _v6a() = 0; virtual void _v6b() = 0;
    virtual void _v6c() = 0; virtual void _v6d() = 0; virtual void _v6e() = 0; virtual void _v6f() = 0;
    virtual void _v70() = 0; virtual void _v71() = 0; virtual void _v72() = 0; virtual void _v73() = 0;
    virtual void _v74() = 0; virtual void _v75() = 0; virtual void _v76() = 0; virtual void _v77() = 0;
    virtual void _v78() = 0; virtual void _v79() = 0; virtual void _v7a() = 0; virtual void _v7b() = 0;
    virtual void _v7c() = 0; virtual void _v7d() = 0; virtual void _v7e() = 0;
    virtual void* GetEnemy() = 0; // +0x3F8
};

extern "C"
{
    extern void* g_pTriggerTraceVTable_AT;
    extern void* g_pActModDataOpsVTable_AT;
    extern void* g_pMoveDeflectVTable_AT;

    extern void AI_OperatorDelete_AT(void* pMem, u64 nSize);
    extern void AI_BaseThink_AT(void* pThis);

    extern void SQ_PushString(VM* vm, const char* pszStr, s32 nLen);
    extern void SQ_PushAsset_141061B50(VM* vm, const char* pszStr, s32 nLen);

    extern const char* CAI_GetSettingsBlock17CC(void* entity);
    extern const char* CAI_GetSettingsBlock177C(void* entity);
    extern const char* CAI_GetSettingsBlock172C(void* entity);
    extern const char* CAI_GetSettingsBlock16DC(void* entity);
    extern const char* CAI_GetSettingsBlock168C(void* entity);
    extern const char* CAI_GetSettingsBlock760(void* entity);
    extern const char* CAI_GetSettingsBlock710(void* entity);
    extern const char* GetCurrentScheduleName(void* entity);
    extern const char* GetIdealScheduleName(void* entity);
    extern const char* CAI_GetIdealNPCStateName(void* entity);
    extern const char* CAI_GetNPCStateName(void* entity);
    extern const char* GetDangerWeapon_140EBCE00(void* entity);
    extern const char* AI_GetTeamString_EB65F0(void* entity);
    extern const char* CAI_GetSettingsString10E0(void* entity);
    extern const char* CAI_GetSettingsString10DC(void* entity);
    extern const char* CWeapon_GetInfoEntry(void* entity);
    extern const char* AI_LookupByWord_AT(s32 nId);
    extern const char** AI_QueryAssetByStr_AT(void* pEnt, const char** ppOut, const char* pszKey);
    extern const char** AI_QueryAsset0_AT(void* pEnt, const char** ppOut);
    extern void AI_MethodStrBoolFloat_AT(void* pEnt, const char* pszStr, bool bVal, f32 flVal);
    extern void AI_MethodOptObj_AT(void* pEnt, const Value* pObj);
    extern bool AI_MethodVecFltIntFltFltBool_AT(void* pEnt, const f32* pVec, f32 a, s32 b, f32 c, f32 d, bool e);
    extern bool AI_MethodIntFltFltBool_AT(void* pEnt, s32 a, f32 b, f32 c, bool d);
}

static FORCEINLINE f32 SQ_ArgToFloat_AT(const Value* pArg)
{
    return (pArg->type == 0x5000004u) ? pArg->number : (f32)pArg->integer;
}

static FORCEINLINE s32 SQ_ArgToInt_AT(const Value* pArg)
{
    return (pArg->type == 0x5000002u) ? pArg->integer : (s32)pArg->number;
}

// ============================================================================
// AI enumerator destructors, squad/state checks, and behavior update loop
// ============================================================================

// @decomp va=0x140e87dd0 symbol=CTriggerTraceEnum_ScalarDtor_AT status=cleaned name=CTriggerTraceEnum_ScalarDtor subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CTriggerTraceEnum_ScalarDtor_AT(void** pThis, u32 nFlags)
{
    *pThis = &g_pTriggerTraceVTable_AT;
    if (nFlags & 1)
        AI_OperatorDelete_AT(pThis, 0x1F40);
    return pThis;
}

// @decomp va=0x140ea5620 symbol=ActiveActModDataOps_ScalarDtor_AT status=cleaned name=ActiveActModDataOps_ScalarDtor subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* ActiveActModDataOps_ScalarDtor_AT(void** pThis, u32 nFlags)
{
    *pThis = &g_pActModDataOpsVTable_AT;
    if (nFlags & 1)
        AI_OperatorDelete_AT(pThis, 8);
    return pThis;
}

// @decomp va=0x140eed270 symbol=MoveDeflectEnum_ScalarDtor_AT status=cleaned name=MoveDeflectEnum_ScalarDtor subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* MoveDeflectEnum_ScalarDtor_AT(void** pThis, u32 nFlags)
{
    *pThis = &g_pMoveDeflectVTable_AT;
    if (nFlags & 1)
        AI_OperatorDelete_AT(pThis, 0x128);
    return pThis;
}

// @decomp va=0x140edd8c0 symbol=CAI_HasSquadMembers_AT status=cleaned name=CAI_HasSquadMembers_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_HasSquadMembers_AT(u8* pThis)
{
    if ((pThis[0x5BFC] & 0x10) == 0)
        return false;
    u8* pSquad = *(u8**)(pThis + 0x5DD0);
    return pSquad != 0 && *(s32*)(pSquad + 0x50) > 1;
}

// @decomp va=0x140e97440 symbol=CAI_IsStateMatching_AT status=cleaned name=CAI_IsStateMatching subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_IsStateMatching_AT(u8* pThis)
{
    return *(s32*)(pThis + 0xD04) != 0 && pThis[0xCF4] != 0 && *(s32*)(pThis + 0xFE0) == *(s32*)(pThis + 0x5AB4);
}

// @decomp va=0x140ec36b0 symbol=CAI_CanFlyerMove_AT status=cleaned name=CAI_CanFlyerMove_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_CanFlyerMove_AT(u8* pThis)
{
    u8* pNav = *(u8**)(pThis + 0x5C28);
    u8* pPath = *(u8**)(pNav + 0x40);
    return *(s32*)(pPath + 0xF8) != 0 && *(s32*)(pNav + 0x7C) == 0 && pThis[0xDC0] == 0;
}

// @decomp va=0x140ec8e30 symbol=CAI_IsSquadAttackReady_AT status=cleaned name=CAI_IsSquadAttackReady_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_IsSquadAttackReady_AT(u8* pThis)
{
    {
        if (!((CAI_ActorVTable_AT*)pThis)->GetEnemy())
            goto failed;
        u8* pSquad = *(u8**)(pThis + 0x5DD0);
        if (!pSquad || *(s32*)(pSquad + 0x50) <= 2)
            goto failed;
        if (*(s32*)(pThis + 0x5DE4) != 3)
            goto failed;
        return true;
    }
failed:
    return false;
}

// @decomp va=0x140ede510 symbol=CAI_ThinkAllBehaviors_AT status=cleaned name=CAI_ThinkAllBehaviors subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_ThinkAllBehaviors_AT(u8* pThis)
{
    AI_BaseThink_AT(pThis);
    for (s32 i = 0; i < *(s32*)(pThis + 0x5A28); ++i)
    {
        CAI_BehaviorItemVTable_AT** ppItems = *(CAI_BehaviorItemVTable_AT***)(pThis + 0x5A10);
        ppItems[i]->OnUpdate();
    }
}

// ============================================================================
// AI Squirrel script getter & command bindings
// ============================================================================

template<class Getter>
static FORCEINLINE int PushSetting(VM* vm, Getter get)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    SQ_PushString(vm, get(entity), -1);
    return Finish(vm, 1);
}

// @decomp va=0x140f39460 symbol=SQBind_AI_Str0_f39460 status=cleaned name=SQBind_AI_Str0_f39460 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f39460(VM* vm)
{
    return PushSetting(vm, CAI_GetSettingsBlock17CC);
}

// @decomp va=0x140f394f0 symbol=SQBind_AI_Str0_f394f0 status=cleaned name=SQBind_AI_Str0_f394f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f394f0(VM* vm)
{
    return PushSetting(vm, CAI_GetSettingsBlock177C);
}

// @decomp va=0x140f39580 symbol=SQBind_AI_Str0_f39580 status=cleaned name=SQBind_AI_Str0_f39580 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f39580(VM* vm)
{
    return PushSetting(vm, CAI_GetSettingsBlock172C);
}

// @decomp va=0x140f39610 symbol=SQBind_AI_Str0_f39610 status=cleaned name=SQBind_AI_Str0_f39610 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f39610(VM* vm)
{
    return PushSetting(vm, CAI_GetSettingsBlock16DC);
}

// @decomp va=0x140f396a0 symbol=SQBind_AI_Str0_f396a0 status=cleaned name=SQBind_AI_Str0_f396a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f396a0(VM* vm)
{
    return PushSetting(vm, CAI_GetSettingsBlock168C);
}

// @decomp va=0x140f39730 symbol=SQBind_AI_Str0_f39730 status=cleaned name=SQBind_AI_Str0_f39730 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f39730(VM* vm)
{
    return PushSetting(vm, CAI_GetSettingsBlock760);
}

// @decomp va=0x140f397c0 symbol=SQBind_AI_Str0_f397c0 status=cleaned name=SQBind_AI_Str0_f397c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f397c0(VM* vm)
{
    return PushSetting(vm, CAI_GetSettingsBlock710);
}

// @decomp va=0x140f3a860 symbol=SQBind_AI_Str0_f3a860 status=cleaned name=SQBind_AI_Str0_f3a860 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f3a860(VM* vm)
{
    return PushSetting(vm, GetCurrentScheduleName);
}

// @decomp va=0x140f3a8f0 symbol=SQBind_AI_Str0_f3a8f0 status=cleaned name=SQBind_AI_Str0_f3a8f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f3a8f0(VM* vm)
{
    return PushSetting(vm, GetIdealScheduleName);
}

// @decomp va=0x140f3b370 symbol=SQBind_AI_Str0_f3b370 status=cleaned name=SQBind_AI_Str0_f3b370 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f3b370(VM* vm)
{
    return PushSetting(vm, CAI_GetIdealNPCStateName);
}

// @decomp va=0x140f3b400 symbol=SQBind_AI_Str0_f3b400 status=cleaned name=SQBind_AI_Str0_f3b400 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f3b400(VM* vm)
{
    return PushSetting(vm, CAI_GetNPCStateName);
}

// @decomp va=0x140f3c830 symbol=SQBind_AI_Str0_f3c830 status=cleaned name=SQBind_AI_Str0_f3c830 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f3c830(VM* vm)
{
    return PushSetting(vm, GetDangerWeapon_140EBCE00);
}

// @decomp va=0x140f3d620 symbol=SQBind_AI_Str0_f3d620 status=cleaned name=SQBind_AI_Str0_f3d620 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f3d620(VM* vm)
{
    return PushSetting(vm, AI_GetTeamString_EB65F0);
}

// @decomp va=0x140f3d800 symbol=SQBind_AI_Str0_f3d800 status=cleaned name=SQBind_AI_Str0_f3d800 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f3d800(VM* vm)
{
    return PushSetting(vm, CAI_GetSettingsString10E0);
}

// @decomp va=0x140f3d890 symbol=SQBind_AI_Str0_f3d890 status=cleaned name=SQBind_AI_Str0_f3d890 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f3d890(VM* vm)
{
    return PushSetting(vm, CAI_GetSettingsString10DC);
}

// @decomp va=0x140f3db50 symbol=SQBind_AI_Str0_f3db50 status=cleaned name=SQBind_AI_Str0_f3db50 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_Str0_f3db50(VM* vm)
{
    return PushSetting(vm, CWeapon_GetInfoEntry);
}

// @decomp va=0x140f383e0 symbol=SQBind_AI_GetWordStrB24_AT status=cleaned name=SQBind_AI_GetWordStrB24_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_GetWordStrB24_AT(VM* vm)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(vm, &pEnt))
        return -1;
    SQ_PushString(vm, AI_LookupByWord_AT(*(s16*)((u8*)pEnt + 0xB24)), -1);
    return Finish(vm, 1);
}

// @decomp va=0x140f386b0 symbol=SQBind_AI_QueryAssetByStr_AT status=cleaned name=SQBind_AI_QueryAssetByStr_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_QueryAssetByStr_AT(VM* vm)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(vm, &pEnt))
        return -1;
    const char* pszOut;
    const char** ppRes = AI_QueryAssetByStr_AT(pEnt, &pszOut, vm->args[1].stringObject + 0x40);
    SQ_PushAsset_141061B50(vm, *ppRes, -1);
    return Finish(vm, 1);
}

// @decomp va=0x140f3d6b0 symbol=SQBind_AI_QueryAsset0_AT status=cleaned name=SQBind_AI_QueryAsset0_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_QueryAsset0_AT(VM* vm)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(vm, &pEnt))
        return -1;
    const char* pszOut;
    const char** ppRes = AI_QueryAsset0_AT(pEnt, &pszOut);
    SQ_PushAsset_141061B50(vm, *ppRes, -1);
    return Finish(vm, 1);
}

// @decomp va=0x140f39160 symbol=SQBind_AI_MethodStrBoolFloat_AT status=cleaned name=SQBind_AI_MethodStrBoolFloat_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_MethodStrBoolFloat_AT(VM* vm)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(vm, &pEnt))
        return -1;
    Value* pBase = vm->args;
    f32 flArg3 = SQ_ArgToFloat_AT(&pBase[3]);
    bool bArg2 = pBase[2].integer != 0;
    const char* pszArg1 = pBase[1].stringObject + 0x40;
    AI_MethodStrBoolFloat_AT(pEnt, pszArg1, bArg2, flArg3);
    return Finish(vm, 0);
}

// @decomp va=0x140f3a980 symbol=SQBind_AI_MethodOptObj_AT status=cleaned name=SQBind_AI_MethodOptObj_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_MethodOptObj_AT(VM* vm)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(vm, &pEnt))
        return -1;
    Value obj = vm->args[1];
    AI_MethodOptObj_AT(pEnt, (obj.type == 0x1000001u) ? 0 : &obj);
    return Finish(vm, 0);
}

// @decomp va=0x140f3c570 symbol=SQBind_AI_MethodVecFltIntFltFltBool_AT status=cleaned name=SQBind_AI_MethodVecFltIntFltFltBool_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_MethodVecFltIntFltFltBool_AT(VM* vm)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(vm, &pEnt))
        return -1;
    Value* pBase = vm->args;
    f32 flArg5 = SQ_ArgToFloat_AT(&pBase[5]);
    f32 flArg4 = SQ_ArgToFloat_AT(&pBase[4]);
    s32 nArg3 = SQ_ArgToInt_AT(&pBase[3]);
    f32 flArg2 = SQ_ArgToFloat_AT(&pBase[2]);
    bool bArg6 = pBase[6].integer != 0;
    const u8* slot = reinterpret_cast<const u8*>(&pBase[1]);
    const float* position = reinterpret_cast<const float*>(slot + sizeof(u32));
    bool bRes = AI_MethodVecFltIntFltFltBool_AT(pEnt, position, flArg2, nArg3, flArg4, flArg5, bArg6);
    SQ_PushBool_141061CD0(vm, bRes);
    return Finish(vm, 1);
}

// @decomp va=0x140f3c650 symbol=SQBind_AI_MethodIntFltFltBool_AT status=cleaned name=SQBind_AI_MethodIntFltFltBool_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_MethodIntFltFltBool_AT(VM* vm)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(vm, &pEnt))
        return -1;
    Value* pBase = vm->args;
    s32 nArg4 = pBase[4].integer;
    f32 flArg3 = SQ_ArgToFloat_AT(&pBase[3]);
    f32 flArg2 = SQ_ArgToFloat_AT(&pBase[2]);
    s32 nArg1 = SQ_ArgToInt_AT(&pBase[1]);
    bool bRes = AI_MethodIntFltFltBool_AT(pEnt, nArg1, flArg2, flArg3, nArg4 != 0);
    SQ_PushBool_141061CD0(vm, bRes);
    return Finish(vm, 1);
}

// ============================================================================
// AI entity handles, network state notifications, schedule and combat helpers
// ============================================================================

struct AI_EntInfo_AT
{
    void* m_pEntity;
    s32 m_nSerialNumber;
    u8 m_Pad0C[0x24];
};
static_assert(sizeof(AI_EntInfo_AT) == 0x30, "AI_EntInfo_AT size");

struct AI_GlobalVars_AT
{
    u8 m_Pad00[0x10];
    f32 m_flCurTime;             // +0x10
    u8 m_Pad14[0x64];
    u8* m_pEdictData;            // +0x78
};

struct AI_SettingsEntry_AT
{
    u8 m_Pad00[0x52];
    char m_szNameDefault[0x50];  // +0x52
    char m_szNameMode2[0x50];    // +0xA2
    char m_szNameMode3[0x50];    // +0xF2
    u8 m_Pad142[0x6D6];
    char m_szStrDefault[0x50];   // +0x818
    char m_szStrMode2[0x50];     // +0x868
    char m_szStrMode3[0x50];     // +0x8B8
    u8 m_Pad908[0x7D4];
    s32 m_nMoveMode;             // +0x10DC
    u8 m_Pad10E0[0x7F8];
    f32 m_flCooldown;            // +0x18D8
    u8 m_Pad18DC[0xD0];
    s32 m_nMaxBurst;             // +0x19AC
    u8 m_Pad19B0[0x9C];
    u8 m_bUseAltAct;             // +0x1A4C
    u8 m_Pad1A4D[0x3C3];
};
static_assert(sizeof(AI_SettingsEntry_AT) == 0x1E10, "AI_SettingsEntry_AT size");

struct AI_ScheduleDesc_AT
{
    s32 m_nId;
    u8 m_Pad04[0xB4];
};
static_assert(sizeof(AI_ScheduleDesc_AT) == 0xB8, "AI_ScheduleDesc_AT size");

struct AI_RandStreamVTable_AT
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual s32 RandomInt(s32 nMin, s32 nMax); // +0x18
};

struct AI_EnemyVTable_AT
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void OnEnemyNotify() = 0; // +0x240
};

struct AI_BehaviorSubVTable_AT
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void OnClearState() = 0; // +0xA0
    virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0; virtual void V18() = 0;
    virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0; virtual void V1C() = 0;
    virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0; virtual void V20() = 0;
    virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0; virtual void V24() = 0;
    virtual bool CanFollow() = 0; // +0x128
};

#define AI_VPAD4(n) virtual void _p##n##_0()=0; virtual void _p##n##_1()=0; virtual void _p##n##_2()=0; virtual void _p##n##_3()=0;
#define AI_VPAD16(n) AI_VPAD4(n##a) AI_VPAD4(n##b) AI_VPAD4(n##c) AI_VPAD4(n##d)

struct AI_FullActorVTable_AT
{
    AI_VPAD16(0) AI_VPAD16(1) AI_VPAD16(2) AI_VPAD16(3) AI_VPAD16(4)
    virtual void _s50() = 0; virtual void _s51() = 0; virtual void _s52() = 0; virtual void _s53() = 0;
    virtual void _s54() = 0;
    virtual bool CheckModeReady() = 0; // +0x2A8 (slot 0x55)
    virtual void _s56() = 0; virtual void _s57() = 0;
    AI_VPAD4(5b) AI_VPAD4(5c) AI_VPAD16(6) AI_VPAD4(7a) AI_VPAD4(7b) AI_VPAD4(7c)
    virtual void _s7c() = 0; virtual void _s7d() = 0; virtual void _s7e() = 0;
    virtual AI_EnemyVTable_AT* GetEnemy() = 0; // +0x3F8 (slot 0x7F)
    AI_VPAD16(8) AI_VPAD16(9) AI_VPAD16(a) AI_VPAD16(b) AI_VPAD16(c)
    AI_VPAD4(da) AI_VPAD4(db)
    virtual void _sd8() = 0; virtual void _sd9() = 0;
    virtual bool IsInSpecialMode(s32 nFlags) = 0; // +0x6D0 (slot 0xDA)
    virtual void _sdb() = 0; virtual void _sdc() = 0; virtual void _sdd() = 0; virtual void _sde() = 0;
    virtual void OnNetworkVarChanged(void* pField) = 0; // +0x6F8 (slot 0xDF)
    AI_VPAD16(e) AI_VPAD16(f) AI_VPAD16(10) AI_VPAD16(11) AI_VPAD16(12) AI_VPAD16(13)
    AI_VPAD16(14) AI_VPAD16(15) AI_VPAD16(16) AI_VPAD16(17) AI_VPAD16(18)
    virtual s32 GetIdealScheduleId() = 0; // +0xC80 (slot 0x190)
    virtual void _s191() = 0; virtual void _s192() = 0; virtual void _s193() = 0;
    AI_VPAD4(19b)
    virtual void _s198() = 0; virtual void _s199() = 0; virtual void _s19a() = 0;
    virtual s32 QueryActionType() = 0; // +0xCD8 (slot 0x19B)
    AI_VPAD4(19c) AI_VPAD4(19d)
    virtual void _s1a4() = 0; virtual void _s1a5() = 0;
    virtual void SetIdealActivity(s32 nAct) = 0; // +0xD30 (slot 0x1A6)
    virtual void _s1a7() = 0;
    AI_VPAD4(1ab) AI_VPAD4(1ac) AI_VPAD4(1ad) AI_VPAD4(1ae)
    virtual bool CanEngageEnemy(void* pEnemy) = 0; // +0xDC0 (slot 0x1B8)
    virtual void _s1b9() = 0; virtual void _s1ba() = 0; virtual void _s1bb() = 0;
    AI_VPAD4(1bc) AI_VPAD16(1c)
    virtual void _s1d0() = 0; virtual void _s1d1() = 0; virtual void _s1d2() = 0;
    virtual void _s1d3() = 0; virtual void _s1d4() = 0; virtual void _s1d5() = 0;
    virtual bool ShouldClearAlert() = 0; // +0xEB0 (slot 0x1D6)
};

struct AI_ConVarInt_AT
{
    u8 m_Pad00[0x6C];
    s32 m_nIntValue; // +0x6C
};

struct AI_BitsetVec_AT
{
    u8 m_Pad00[8];
    u32* m_pBits; // +0x08
    u8 m_Pad10[8];
};
static_assert(sizeof(AI_BitsetVec_AT) == 0x18, "AI_BitsetVec_AT size");

struct AI_ScriptArg_AT
{
    void* m_pVal;
    u32 m_nPad;
    u32 m_nType;
};

struct AI_MapNode_AT
{
    u8 m_Pad00[0x10];
    void* m_pData; // +0x10
};
static_assert(sizeof(AI_MapNode_AT) == 0x18, "AI_MapNode_AT size");

extern "C"
{
    extern AI_SettingsEntry_AT* g_pAISettingsTable_AT;
    extern AI_EntInfo_AT g_EntityList_AT[];
    extern void* g_pWorldEntSentinel_AT;
    extern const char* g_pszScheduleNames_AT[];
    extern AI_GlobalVars_AT* g_pGlobals_AT;
    extern f32 g_vecDefaultAim_AT[3];
    extern AI_ScheduleDesc_AT g_ScheduleTable_AT[];
    extern AI_BitsetVec_AT* g_pRelMaskA_AT;
    extern AI_BitsetVec_AT* g_pRelMaskB_AT;
    extern const u32 g_aTrailingBitMask_AT[];
    extern AI_RandStreamVTable_AT g_AIRandStream_AT;
    extern void* g_pSchedDict_AT;
    extern s32 g_nDebugNodeA_AT;
    extern s32 g_nDebugNodeB_AT;
    extern f32 g_flDebugFrac_AT;
    extern void* g_pScriptCallbackFn_AT;
    extern void* g_pScriptVM_AT;
    extern AI_ConVarInt_AT* g_pFollowConVar_AT;
    extern void* g_pHintRegistry_AT;

    extern void AI_UpdateGoalPos_AT(void* pThis);
    extern void* AI_GetActiveWeapon_AT(void* pActor);
    extern void AI_ClearLookTarget_AT(void* pTarget, f32 flDelay);
    extern void AI_PerformAction_AT(void* pThis, void* pArg, s32 nType);
    extern void AI_ReleaseFollowGoal_AT(void* pThis, void** ppGoal);
    extern void AI_UpdateAbsOrigin_AT(void* pEnt);
    extern void AI_CheckLineOfSight_AT(void* pThis, void* pEnt, void* pPos);
    extern void AI_DestroySubObj_AT(void* pObj);
    extern void* AI_FindPathTarget_AT(void* pThis, void* pOrigin, u8 nFlags, const char* pszName, bool a, bool b, bool c, s32 d);
    extern void AI_SetPathTarget_AT(void* pThis, void* pTarget);
    extern void AI_BaseSpawn_AT(void* pThis, void* a, void* b, void* c, u8 d, u8 e, u8 f, u8 g);
    extern s32 AI_LookupBehaviorSelector_AT(const char* pszName);
    extern void AI_ScriptError_AT(const char* pszFmt, ...);
    extern void AI_StartScheduleDesc_AT(void* pThis, AI_ScheduleDesc_AT* pDesc);
    extern void AI_InitSquadSlot_AT(void* pThis, void* pSlot);
    extern void AI_Strncpy_AT(char* pDst, const char* pSrc, u64 nSize);
    extern s32 AI_Strcmp_AT(const char* a, const char* b);
    extern void AI_HandleHandEvent_AT(void* pThis, bool bLeft);
    extern void AI_BaseHandleAnimEvent_AT(void* pThis, void* pEvent);
    extern bool AI_CanFollowBase_AT(void* pActor);
    extern void AI_ResetHistory_AT(void* pThis, s32 nVal);
    extern bool AI_BaseCanTarget_AT(void* pThis, void* pOther);
    extern f32 AI_GetEnemyDist_AT(void* pThis);
    extern void* AI_FindHintByName_AT(void* pReg, const char* pszName);
    extern void* AI_CreateHintByName_AT(void* pReg, const char* pszName);
    extern void AI_RegisterHint_AT(void* pHint, void* pOwner);
    extern s32 AI_LookupActivityName_AT(void* pThis, s32 nMode, void* pOut, s32 nFlag);
    extern s32 AI_Atoi_AT(const char* psz);
    extern f64 AI_Atof_AT(const char* psz);
    extern s32 AI_LookupSequence_AT(void* pThis, const char* pszName);
    extern void* AI_GetScriptInstance_AT(void* pThis);
    extern void AI_CallScriptEvent_AT(void* pVM, void* pFn, AI_ScriptArg_AT* pArgs, s32 nArgs, void* pRet, void* pCtx);
    extern void AI_PostScriptNotify_AT(void* pThis, void* pActor);
    extern void AI_SetNavMode_AT(void* pNav, s32 nMode);
    extern void AI_BaseActivate_AT(void* pThis);
    extern s32 AI_TranslateActivity_AT(void* pThis, s32 nAct, s32 nFlags);
    extern void AI_SetAlertState_AT(void* pThis, bool bAlert);
    extern s32 AI_FindScheduleId_AT(void* pDict, const char* pszName);
    extern void AI_SetActivity_AT(void* pThis, s32 nAct);
    extern s32 AI_GetBaseMoveState_AT(void* pThis);
    extern bool AI_IsCombatReady_AT(void* pThis);
    extern bool AI_FindDataBlock_AT(void* pThis, void** ppOut);
    extern const char* AI_GetEntityClassname_AT(void* pThis);
    extern u8 AI_MapFindKey_AT(void* pMap, void** pKey);
}

static FORCEINLINE void* AI_ResolveEHandle_AT(u32 hEnt)
{
    if (hEnt != 0xFFFFFFFFu)
    {
        u32 nIdx = hEnt & 0xFFFFu;
        if (g_EntityList_AT[nIdx].m_nSerialNumber == (s32)(hEnt >> 16))
            return g_EntityList_AT[nIdx].m_pEntity;
    }
    return 0;
}

static FORCEINLINE void AI_NotifyEdictChanged_AT(u8* pEnt)
{
    u16 nEdict = *(u16*)(pEnt + 0x58);
    if (nEdict != 0xFFFFu)
    {
        s64 nIdx = (s16)nEdict;
        _InterlockedOr16((volatile short*)(g_pGlobals_AT->m_pEdictData + nIdx * 2 + 0x40), 0x200);
    }
}

// @decomp va=0x140f03070 symbol=CAI_LookupMapVec4C_AT status=cleaned name=CAI_LookupMapVec4C_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* CAI_LookupMapVec4C_AT(u8* pThis, void* pKey)
{
    void* pLookup = (pKey == (void*)1) ? 0 : pKey;
    u8 nIdx = AI_MapFindKey_AT(pThis + 0x18, &pLookup);
    if (nIdx == 0xFF)
    {
        pLookup = 0;
        nIdx = AI_MapFindKey_AT(pThis + 0x18, &pLookup);
    }
    if (nIdx != 0xFF)
    {
        AI_MapNode_AT* pNodes = *(AI_MapNode_AT**)(pThis + 0x20);
        u8* pData = (u8*)pNodes[nIdx].m_pData;
        if (pData)
        {
            Vector* pOut = (Vector*)(pThis + 0x4C);
            pOut->x = *(f32*)(pData + 4);
            pOut->y = *(f32*)(pData + 8);
            pOut->z = *(f32*)(pData + 12);
            return pOut;
        }
    }
    return (Vector*)(pThis + 0x4C);
}

// @decomp va=0x140f03110 symbol=CAI_LookupMapVec58_AT status=cleaned name=CAI_LookupMapVec58_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* CAI_LookupMapVec58_AT(u8* pThis, void* pKey)
{
    void* pLookup = (pKey == (void*)1) ? 0 : pKey;
    u8 nIdx = AI_MapFindKey_AT(pThis + 0x18, &pLookup);
    if (nIdx == 0xFF)
    {
        pLookup = 0;
        nIdx = AI_MapFindKey_AT(pThis + 0x18, &pLookup);
    }
    if (nIdx != 0xFF)
    {
        AI_MapNode_AT* pNodes = *(AI_MapNode_AT**)(pThis + 0x20);
        u8* pData = (u8*)pNodes[nIdx].m_pData;
        if (pData)
        {
            Vector* pOut = (Vector*)(pThis + 0x58);
            pOut->x = *(f32*)(pData + 0x10);
            pOut->y = *(f32*)(pData + 0x14);
            pOut->z = *(f32*)(pData + 0x18);
            return pOut;
        }
    }
    return (Vector*)(pThis + 0x58);
}

// ============================================================================
// Batch 2 — Multi-call AI behavior, schedule, probe, and navigation routines
// ============================================================================

struct AI_MoveProbeVec_AT
{
    s32* m_pData00;
    s64 m_nCap08;
    s64 m_nGrow10;
    s32 m_nCount18;
};

struct AI_VecGetterVTable_AT
{
    AI_VPAD16(vg0) AI_VPAD16(vg1) AI_VPAD16(vg2) AI_VPAD16(vg3)
    AI_VPAD16(vg4) AI_VPAD16(vg5) AI_VPAD16(vg6) AI_VPAD16(vg7)
    AI_VPAD16(vg8) AI_VPAD16(vg9) AI_VPAD16(vga) AI_VPAD16(vgb)
    AI_VPAD16(vgc) AI_VPAD16(vgd) AI_VPAD16(vge) AI_VPAD16(vgf)
    AI_VPAD16(vg10) AI_VPAD16(vg11) AI_VPAD16(vg12)
    AI_VPAD4(vg13a) AI_VPAD4(vg13b)
    virtual void _vg138() = 0; virtual void _vg139() = 0;
    virtual Vector* GetAimVec9D0(Vector* pOut) = 0; // +0x9D0 (slot 0x13A)
    virtual void _vg13b() = 0;
    virtual Vector* GetMoveVec9E0(Vector* pOut) = 0; // +0x9E0 (slot 0x13C)
};

struct AI_RangeBehavVTable_AT
{
    AI_VPAD4(rb0) AI_VPAD4(rb1) AI_VPAD4(rb2)
    virtual void _rb0c() = 0; virtual void _rb0d() = 0;
    virtual f32 GetMinRange70() = 0; // +0x70 (slot 0x0E)
    virtual f32 GetMaxRange78() = 0; // +0x78 (slot 0x0F)
};

struct AI_EnemyExtVTable_AT
{
    AI_VPAD16(ee0) AI_VPAD16(ee1) AI_VPAD16(ee2) AI_VPAD16(ee3) AI_VPAD16(ee4)
    AI_VPAD4(ee5a) AI_VPAD4(ee5b) AI_VPAD4(ee5c)
    virtual void _ee5c() = 0;
    virtual bool IsValidTarget2E8() = 0; // +0x2E8 (slot 0x5D)
    virtual bool IsPlayerEnemy2F0() = 0; // +0x2F0 (slot 0x5E)
    virtual void _ee5f() = 0;
    AI_VPAD16(ee6) AI_VPAD16(ee7) AI_VPAD16(ee8) AI_VPAD16(ee9) AI_VPAD16(eea)
    AI_VPAD16(eeb) AI_VPAD16(eec)
    AI_VPAD4(eeda) AI_VPAD4(eedb)
    virtual void _eed8() = 0; virtual void _eed9() = 0;
    virtual bool IsSpecialMode6D0(bool bFlag) = 0; // +0x6D0 (slot 0xDA)
};

struct AI_ActorExtVTable_AT
{
    AI_VPAD16(ae0) AI_VPAD16(ae1) AI_VPAD16(ae2) AI_VPAD16(ae3) AI_VPAD16(ae4)
    virtual void _ae50() = 0; virtual void _ae51() = 0; virtual void _ae52() = 0; virtual void _ae53() = 0;
    virtual void _ae54() = 0;
    virtual bool CheckModeReady2A8() = 0; // +0x2A8 (slot 0x55)
    virtual void _ae56() = 0; virtual void _ae57() = 0;
    AI_VPAD4(ae5b) AI_VPAD4(ae5c) AI_VPAD16(ae6) AI_VPAD4(ae7a) AI_VPAD4(ae7b) AI_VPAD4(ae7c)
    virtual void _ae7c() = 0; virtual void _ae7d() = 0; virtual void _ae7e() = 0;
    virtual AI_EnemyExtVTable_AT* GetEnemy3F8() = 0; // +0x3F8 (slot 0x7F)
    AI_VPAD16(ae8) AI_VPAD16(ae9) AI_VPAD16(aea) AI_VPAD16(aeb) AI_VPAD16(aec) AI_VPAD16(aed) AI_VPAD16(aee)
    virtual void _aef0() = 0; virtual void _aef1() = 0; virtual void _aef2() = 0; virtual void _aef3() = 0;
    virtual void OnNetVarA0(void* pField) = 0; // +0x7A0 (slot 0xF4)
    virtual void _aef5() = 0; virtual void _aef6() = 0;
    virtual void OnNetVarB8(void* pField) = 0; // +0x7B8 (slot 0xF7)
    AI_VPAD4(aefb) AI_VPAD4(aefc)
    AI_VPAD16(ae10) AI_VPAD16(ae11) AI_VPAD16(ae12) AI_VPAD16(ae13) AI_VPAD16(ae14)
    AI_VPAD16(ae15) AI_VPAD16(ae16) AI_VPAD16(ae17)
    virtual void _ae180() = 0; virtual void _ae181() = 0; virtual void _ae182() = 0;
    virtual void OnResetSquadC18(s32 nVal) = 0; // +0xC18 (slot 0x183)
    AI_VPAD4(ae18b) AI_VPAD4(ae18c)
    virtual void _ae18c() = 0; virtual void _ae18d() = 0; virtual void _ae18e() = 0;
    virtual s32 TranslateScheduleC78(s32 nState, s32 nTask, void* pArg) = 0; // +0xC78 (slot 0x18F)
    virtual s32 TranslateSchedIdC80(s32 nSched) = 0; // +0xC80 (slot 0x190)
    AI_VPAD4(ae19a) AI_VPAD4(ae19b) AI_VPAD4(ae19c)
    virtual void _ae19d() = 0; virtual void _ae19e() = 0; virtual void _ae19f() = 0;
    AI_VPAD4(ae1aa) AI_VPAD4(ae1ab)
    virtual void _ae1a8() = 0; virtual void _ae1a9() = 0;
    virtual void* GetTargetPosD50() = 0; // +0xD50 (slot 0x1AA)
};

struct AI_SubObjHostVTable_AT
{
    AI_VPAD4(sh0) AI_VPAD4(sh1)
    virtual void _sh8() = 0; virtual void _sh9() = 0; virtual void _sha() = 0;
    virtual bool TryAcquireSlot58(void* pSlot) = 0; // +0x58 (slot 0x0B)
};

struct AI_SaveVTable_AT
{
    AI_VPAD4(sv0) AI_VPAD4(sv1) AI_VPAD4(sv2)
    virtual void WriteInt60(s32* pVal, s32 nCount) = 0; // +0x60 (slot 0x0C)
    virtual void _sv0d() = 0; virtual void _sv0e() = 0; virtual void _sv0f() = 0;
    AI_VPAD4(sv1a)
    virtual void _sv14() = 0; virtual void _sv15() = 0;
    virtual void WriteStringB0(const char* psz) = 0; // +0xB0 (slot 0x16)
};

struct AI_BehavChainObj_AT
{
    virtual void _bc00() = 0; virtual void _bc01() = 0; virtual void _bc02() = 0; virtual void _bc03() = 0;
    virtual void _bc04() = 0; virtual void _bc05() = 0; virtual void _bc06() = 0; virtual void _bc07() = 0;
    virtual void _bc08() = 0; virtual void _bc09() = 0; virtual void _bc0a() = 0; virtual void _bc0b() = 0;
    virtual void _bc0c() = 0; virtual void _bc0d() = 0; virtual void _bc0e() = 0; virtual void _bc0f() = 0;
    virtual void _bc10() = 0; virtual void _bc11() = 0; virtual void _bc12() = 0; virtual void _bc13() = 0;
    virtual void _bc14() = 0; virtual void _bc15() = 0; virtual void _bc16() = 0; virtual void _bc17() = 0;
    virtual void _bc18() = 0; virtual void _bc19() = 0; virtual void _bc1a() = 0; virtual void _bc1b() = 0;
    virtual void _bc1c() = 0; virtual void _bc1d() = 0;
    virtual s32 HandleEventF0() = 0; // +0xF0 (slot 0x1E)
    u8 m_Pad08[0x30];
    u8 m_bChain38; // +0x38
};

struct AI_ColPropVTable_AT
{
    AI_VPAD16(cp0) AI_VPAD16(cp1)
    virtual void _cp20() = 0; virtual void _cp21() = 0;
    virtual void OnSolidChanged110(void* pField) = 0; // +0x110 (slot 0x22)
};

struct AI_ServerTickVTable_AT
{
    AI_VPAD16(st0) AI_VPAD16(st1) AI_VPAD16(st2) AI_VPAD16(st3)
    virtual s32 GetTickCount200() = 0; // +0x200 (slot 0x40)
};

struct AI_CondBits_AT
{
    u32 m_b0 : 3;
    u32 m_bBit3 : 1;
    u32 m_bMid : 2;
    u32 m_bBit6 : 1;
    u32 m_bMid2 : 2;
    u32 m_bBit9 : 1;
    u32 m_bBit10 : 1;
    u32 m_bMid3 : 4;
    u32 m_bBit15 : 1;
    u32 m_bRest : 16;
};

struct AI_SQPushStruct_AT
{
    u64 m_qVal00;
    u32 m_nPad08;
    u16 m_wFlags0C;
    u16 m_wType0E;
};

struct AI_SelectorOut_AT
{
    void* m_pNode;
    s32 m_nSchedId;
    s32 m_nPad;
};

struct AI_HullMap24_AT
{
    u8 m_nNext00;
    u8 m_nPrev01;
    u8 m_Pad02[0x0E];
    void* m_pData10;
};
static_assert(sizeof(AI_HullMap24_AT) == 0x18, "AI_HullMap24_AT size");

extern "C"
{
    extern void (*g_pfnEnterCritSec_AT)(void* pLock);
    extern void (*g_pfnLeaveCritSec_AT)(void* pLock);
    extern AI_ConVarInt_AT* g_pSubObjConVar_AT;
    extern u8 g_DefaultNodeObj_AT[1];
    extern void** g_ppBehaviorSelectors_AT;
    extern AI_ConVarInt_AT* g_pThinkConVarA_AT;
    extern AI_ConVarInt_AT* g_pThinkConVarB_AT;
    extern AI_ConVarInt_AT* g_pThinkConVarC_AT;
    extern AI_ServerTickVTable_AT* g_pServerTick_AT;

    extern void AI_ProbeVecReserve_AT(AI_MoveProbeVec_AT* pVec, s32 nCap);
    extern void AI_ProbeVecGrow_AT(AI_MoveProbeVec_AT* pVec, s64 nDelta);
    extern AI_SQPushStruct_AT* AI_QueryObjByStr_AT(void* pEnt, AI_SQPushStruct_AT* pOut, const char* pszKey);
    extern void sq_pushobj_AT(VM* vm, AI_SQPushStruct_AT* pObj);
    extern void AI_UnrefSQObj_AT(u8* pTable, void* pObj);
    extern bool AI_CheckEnemyTarget_AT(void* pThis, void* pPos);
    extern s32 AI_GetEnemyWeaponType_AT(void* pEnemy);
    extern void AI_BaseTestHull134_AT(void* pThis);
    extern void AI_RemoveFromSquad_AT(void* pSquad, void* pActor);
    extern void* AI_AssignToSquad_AT(void* pActor, void* pActor2, void* pSquadName);
    extern s32 AI_AddGestureSeq_AT(void* pThis, s32 nSeq, s32 nFlag, s32 nZero);
    extern void AI_SetLayerWeight_AT(void* pThis, s32 nLayer);
    extern const char* AI_LookupActModStr_AT(u16* pEntry);
    extern void AI_GetNodePos_AT(void* pNode, void* pOut, s32 nHull);
    extern s32 AI_BaseHandleEvent_AT(void* pThis, s32 a, s32 b, void* c);
    extern bool AI_IsSquadAttackReadyCheck_AT(void* pThis);
    extern void* AI_GetNavStartPos_AT(void* pThis, void* pOut);
    extern s32 AI_QueryNavPoly_AT(u8* pNav, u8* pFilter, s32 nHull, s32 nFlags, void* pPos, void* pOut, s32* pRes);
    extern void AI_ColPropMarkDirty_AT(void* pCol);
    extern s32 AI_SelectDeadSched_AT(void* pThis);
    extern void AI_EvalBehaviorSelector_AT(void* pThis, AI_SelectorOut_AT* pOut, void* pSelector);
    extern void AI_HullMapRemove_AT(void* pMap, u8 nIdx);
    extern void AI_InitTraceBuf_AT(void* pBuf);
    extern void* AI_RunTraceQuery_AT(void* pThis, s32 nMask, void* pFilter, void* pArg4, void* pArg5, void* pBuf);
    extern void AI_FinalizeTrace_AT(void* pRes, void* pBuf, void* pArg6, void* pArg7);
    extern void AI_AssaultStartMove_AT(void* pThis);
    extern bool AI_AssaultCheckCondA_AT(void* pThis);
    extern bool AI_AssaultCheckCondB_AT(void* pThis);
}

static FORCEINLINE void AI_MoveProbeVec_Push_AT(AI_MoveProbeVec_AT* pVec, s32 nVal)
{
    s64 nIdx = (s64)pVec->m_nCount18;
    s64 nGrow = (s64)(s32)(nIdx + 1) - pVec->m_nCap08;
    if (nGrow > 0)
        AI_ProbeVecGrow_AT(pVec, nGrow);
    pVec->m_nCount18 = pVec->m_nCount18 + 1;
    pVec->m_pData00[nIdx] = nVal;
}

// @decomp va=0x140eb8850 symbol=CAI_TestHull_OnDestroy_AT status=cleaned name=CAI_TestHull_OnDestroy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_TestHull_OnDestroy_AT(AI_ActorExtVTable_AT* pThis)
{
    u8* pRaw = (u8*)pThis;
    u8* pSub = *(u8**)(pRaw + 0x5B48);
    if (pSub)
    {
        g_pfnEnterCritSec_AT(pSub + 0x538);
        if (*(u8*)(pRaw + 0x5DFD) == 0)
            pThis->OnResetSquadC18(0);
        AI_BaseTestHull134_AT(pThis);
        g_pfnLeaveCritSec_AT(*(u8**)(pRaw + 0x5B48) + 0x538);
    }
    else
    {
        AI_BaseTestHull134_AT(pThis);
    }
}

// @decomp va=0x140ede380 symbol=CAI_DispatchBehaviorEvent_AT status=cleaned name=CAI_DispatchBehaviorEvent_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_DispatchBehaviorEvent_AT(u8* pThis, s32 a, s32 b, void* c)
{
    AI_BehavChainObj_AT* pBeh = *(AI_BehavChainObj_AT**)(pThis + 0x5A08);
    *(u8*)(pThis + 0x5A30) = 1;
    if (pBeh)
    {
        pBeh->m_bChain38 = 1;
        s32 nRes = pBeh->HandleEventF0();
        if (pBeh->m_bChain38 != 0 && nRes != 0)
            return nRes;
    }
    return AI_BaseHandleEvent_AT(pThis, a, b, c);
}

struct AI_InvalidHullNode_AT
{
    u32 m_nVal;
    AI_InvalidHullNode_AT() : m_nVal(0x01FFFFFFu) {}
};


// ============================================================================
// Batch 3 — Zero/Single-register AI navigation, schedule, and behavior routines
// ============================================================================

struct AI_ActorSweetVTable_AT
{
    AI_VPAD16(sw0) AI_VPAD16(sw1) AI_VPAD16(sw2) AI_VPAD16(sw3) AI_VPAD16(sw4)
    AI_VPAD16(sw5) AI_VPAD16(sw6)
    AI_VPAD4(sw7a) AI_VPAD4(sw7b) AI_VPAD4(sw7c)
    virtual void _sw7c() = 0; virtual void _sw7d() = 0;
    virtual void* GetActiveWeapon3F0() = 0; // +0x3F0 (slot 0x7E)
    virtual AI_EnemyExtVTable_AT* GetEnemy3F8() = 0; // +0x3F8 (slot 0x7F)
    AI_VPAD16(sw8) AI_VPAD16(sw9) AI_VPAD16(swa) AI_VPAD16(swb) AI_VPAD16(swc)
    AI_VPAD16(swd) AI_VPAD16(swe) AI_VPAD16(swf) AI_VPAD16(sw10)
    AI_VPAD4(sw11a)
    virtual void _sw114() = 0; virtual void _sw115() = 0;
    virtual bool CheckNavAbort8B0() = 0; // +0x8B0 (slot 0x116)
    virtual void _sw117() = 0;
    AI_VPAD4(sw11b) AI_VPAD4(sw11c) AI_VPAD16(sw12) AI_VPAD16(sw13)
    AI_VPAD4(sw14a) AI_VPAD4(sw14b)
    virtual void _sw148() = 0; virtual void _sw149() = 0; virtual void _sw14a() = 0;
    virtual u8* GetWeaponSlotA58() = 0; // +0xA58 (slot 0x14B)
    AI_VPAD4(sw14c)
    AI_VPAD16(sw15)
    AI_VPAD4(sw16a)
    virtual bool CanStartMoveB20() = 0; // +0xB20 (slot 0x164)
    virtual void _sw165() = 0; virtual void _sw166() = 0; virtual void _sw167() = 0;
    AI_VPAD4(sw16b) AI_VPAD4(sw16c) AI_VPAD16(sw17) AI_VPAD16(sw18)
    virtual s32 TranslateSchedIdC80(s32 nSched) = 0; // +0xC80 (slot 0x190)
    virtual void _sw191() = 0;
    virtual void StartTaskC90(void* pTask) = 0; // +0xC90 (slot 0x192)
    virtual void _sw193() = 0;
    AI_VPAD4(sw19b) AI_VPAD4(sw19c)
    virtual bool CanSpecialAttackCE0() = 0; // +0xCE0 (slot 0x19C)
    virtual void _sw19d() = 0;
    virtual bool SetActiveBehavCF0(void* pBehav, bool bForce) = 0; // +0xCF0 (slot 0x19E)
};

struct AI_NavSubVTable_AT
{
    virtual void _ns0() = 0; virtual void _ns1() = 0; virtual void _ns2() = 0; virtual void _ns3() = 0;
    virtual void _ns4() = 0;
    virtual void OnGoalStop28(s32 nZero, f32 flTime) = 0; // +0x28
    virtual void StopMode30() = 0; // +0x30
    virtual void _ns7() = 0; virtual void _ns8() = 0;
    virtual void StopMode48() = 0; // +0x48
};

struct AI_ModelInfoVTable_AT
{
    virtual void _mi0() = 0;
    virtual void* GetModel08(s32 nIndex) = 0; // +0x08
};

struct AI_CombatEnemyVTable_AT
{
    AI_VPAD16(ce0) AI_VPAD16(ce1) AI_VPAD16(ce2) AI_VPAD16(ce3)
    AI_VPAD4(ce4a) AI_VPAD4(ce4b)
    virtual AI_CombatEnemyVTable_AT* GetSubTarget240() = 0; // +0x240 (slot 0x48)
    AI_VPAD4(ce4c) AI_VPAD4(ce4d)
    virtual void _ce4e() = 0; virtual void _ce4f() = 0;
    AI_VPAD16(ce5) AI_VPAD16(ce6) AI_VPAD16(ce7) AI_VPAD16(ce8) AI_VPAD16(ce9)
    AI_VPAD16(cea) AI_VPAD16(ceb) AI_VPAD16(cec) AI_VPAD16(ced) AI_VPAD16(cee) AI_VPAD16(cef)
    AI_VPAD16(cf0) AI_VPAD16(cf1) AI_VPAD16(cf2)
    AI_VPAD4(cf3a)
    virtual bool NotifyAttacker9A0(void* pActor) = 0; // +0x9A0 (slot 0x134)
};

struct AI_SubConfig488_AT
{
    u8 m_Pad00[0x424];
    s32 m_nVal424; // +0x424
    s32 m_nVal428; // +0x428
    u8 m_Pad42C[0x5C];
};
static_assert(sizeof(AI_SubConfig488_AT) == 0x488, "AI_SubConfig488_AT size");

struct AI_HintVec_AT
{
    void** m_pData;
    u8 m_Pad08[0x10];
    s32 m_nCount;
};

struct AI_HintBucket48_AT
{
    u8 m_Pad00[0x10];
    AI_HintVec_AT m_Vec;
};
static_assert(sizeof(AI_HintBucket48_AT) == 0x30, "AI_HintBucket48_AT size");

struct AI_TaskPair8_AT
{
    s32 m_nTaskId;
    f32 m_flTaskData;
};

struct AI_BitFlags5A34_AT
{
    u32 m_Pad0 : 17;
    u32 m_bBit17 : 1;
    u32 m_Pad1 : 2;
    u32 m_bBit20 : 1;
    u32 m_Pad2 : 1;
    u32 m_bBit22 : 1;
    u32 m_Pad3 : 9;
};

struct AI_BitFlags5A38_AT
{
    u32 m_Pad0 : 26;
    u32 m_bBit26 : 1;
    u32 m_Pad1 : 5;
};

extern "C"
{
    extern u8* g_pAINetwork_AT;
    extern u16 g_aActModTable_AT[];
    extern AI_SubConfig488_AT g_aSubConfigTable_AT[];
    extern AI_ModelInfoVTable_AT* g_pModelInfo_AT;
    extern AI_ConVarInt_AT* g_pCombatConVar_AT;
    extern void** g_ppHintListData_AT;
    extern s32 g_nHintListCount_AT;
    extern AI_HintBucket48_AT* g_pHintMapNodes_AT;
    extern void* g_apHintCache8_AT[8];
    extern s32 g_nHintCacheCount_AT;

    extern bool AI_BaseCheckReady_AT(void* pThis);
    extern void AI_PostCheckReady_AT(void* pThis);
    extern void AI_FinishFallDmg_AT(void* pThis, s32 nZero);
    extern bool AI_CheckVisibleBase_AT(void* pThis, void* pOther);
    extern bool AI_CheckEnemyDist400_AT(void* pThis, void* pUnused, f32 flDist);
    extern void AI_NotifySquadAlert_AT(void* pThis, f32 flDelay);
    extern void AI_FollowAbortMove_AT(void* pThis, bool bFlag);
    extern void AI_Memmove_AT(void* pDst, const void* pSrc, u64 nBytes);
    extern void AI_NavStepA_AT(void* pThis);
    extern bool AI_NavStepB_AT(void* pThis);
    extern void AI_AssaultClearMove_AT(void* pThis);
    extern bool AI_CanClearSched_AT(void* pThis);
    extern bool AI_CheckEnemyAttackCond_AT(void* pThis);
    extern bool AI_PostCanShootCheck_AT(void* pThis);
    extern void AI_BaseCombatEvent_AT(void* pThis, void* pEvent);
    extern void AI_TriggerCombatReset_AT(void* pSub);
    extern bool AI_TryStartMoveAnim_AT(void* pThis, s32 a, s32 b, s32 c, s32 d);
    extern void AI_LockStudioHdr_AT(void* pThis);
    extern void AI_SelectIdealActSeq_AT(void* pThis, s32 nAct, s32* pA, s32* pB, s32* pC);
    extern u16 AI_HintMapFind_AT(s32 nUnused, s32* pKey);
    extern bool AI_HintVecRemove_AT(AI_HintVec_AT* pVec, void** ppHint);
    extern void AI_BaseHintDestroy_AT(void* pHint);
}

// @decomp va=0x140ea4910 symbol=CAI_GetWeaponHullFloat44_AT status=cleaned name=CAI_GetWeaponHullFloat44_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_GetWeaponHullFloat44_AT(AI_ActorSweetVTable_AT* pThis)
{
    void* pKey = pThis->GetActiveWeapon3F0();
    u8* pTable = *(u8**)((u8*)pThis + 0x5CD0);
    void* pLookup = (pKey == (void*)1) ? 0 : pKey;
    u8 nIdx = AI_MapFindKey_AT(pTable + 0x18, &pLookup);
    if (nIdx != 0xff)
    {
        AI_MapNode_AT* pNodes = *(AI_MapNode_AT**)(pTable + 0x20);
        u8* pData = (u8*)pNodes[nIdx].m_pData;
        if (pData)
            return *(f32*)(pData + 0x44);
    }
    return 0.0f;
}

// @decomp va=0x140ec36e0 symbol=CAI_CanUseBehaviorMove_AT status=cleaned name=CAI_CanUseBehaviorMove_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_CanUseBehaviorMove_AT(u8* pThis)
{
    {
        if ((*(u8*)(pThis + 0x5BFC) & 1) == 0)
            goto failed;
        u8* pBeh = *(u8**)(pThis + 0x5A08);
        if (pBeh && *(s32*)(pBeh + 0x4C) == 2)
            goto failed;
        void* pData;
        if (!AI_FindDataBlock_AT(pThis, &pData))
            return true;
        u8* pRawData = (u8*)pData;
        if (!*(u8*)(pRawData + 0x49) || !*(u8*)(pRawData + 0xB3) || !*(u8*)(pRawData + 0xB2))
            return true;
        s64 nIdx = *(s32*)(pThis + 0x5B40);
        f32 flMin = *(f32*)((u8*)&g_pAISettingsTable_AT[nIdx] + 0x193C);
        if (*(f32*)(pRawData + 0xA4) <= flMin)
            goto failed;
        return true;
    }
failed:
    return false;
}


// ============================================================================
// Batch 4 — Clean leaf and single-register AI task, navigator, and state helpers
// ============================================================================

struct AI_SchedEntryB8_AT
{
    s32 m_nId;
    u8 m_Pad04[0xB4];
};
static_assert(sizeof(AI_SchedEntryB8_AT) == 0xB8, "AI_SchedEntryB8_AT size");

struct AI_ActorBatch4VTable_AT
{
    AI_VPAD16(b0) AI_VPAD16(b1) AI_VPAD16(b2) AI_VPAD16(b3) AI_VPAD16(b4)
    virtual void _b50() = 0; virtual void _b51() = 0; virtual void _b52() = 0;
    virtual void _b53() = 0; virtual void _b54() = 0;
    virtual bool IsModeReady2A8() = 0; // +0x2A8 (slot 0x55)
    virtual void _b56() = 0; virtual void _b57() = 0;
    AI_VPAD4(b5b) AI_VPAD4(b5c) AI_VPAD16(b6)
    AI_VPAD4(b7a) AI_VPAD4(b7b) AI_VPAD4(b7c)
    virtual void _b7c() = 0; virtual void _b7d() = 0;
    virtual void* GetActiveWeapon3F0() = 0; // +0x3F0 (slot 0x7E)
    virtual AI_EnemyExtVTable_AT* GetEnemy3F8() = 0; // +0x3F8 (slot 0x7F)
    AI_VPAD16(b8) AI_VPAD16(b9) AI_VPAD16(ba) AI_VPAD16(bb) AI_VPAD16(bc)
    AI_VPAD4(bd0) AI_VPAD4(bd1)
    virtual void _bd8() = 0; virtual void _bd9() = 0;
    virtual bool IsBlocked6D0(s32 nZero) = 0; // +0x6D0 (slot 0xDA)
    virtual void _bdb() = 0;
    AI_VPAD4(bdc) AI_VPAD16(be) AI_VPAD16(bf) AI_VPAD16(b10) AI_VPAD16(b11)
    AI_VPAD16(b12) AI_VPAD16(b13) AI_VPAD16(b14) AI_VPAD16(b15) AI_VPAD16(b16)
    AI_VPAD16(b17) AI_VPAD16(b18)
    virtual s32 TranslateSchedIdC80(s32 nSched) = 0; // +0xC80 (slot 0x190)
    virtual void _b191() = 0; virtual void _b192() = 0; virtual void _b193() = 0;
    AI_VPAD4(b194) AI_VPAD4(b198) AI_VPAD4(b19c) AI_VPAD4(b1a0)
    virtual void _b1a4() = 0; virtual void _b1a5() = 0;
    virtual void SetIdealActivityD30(s32 nAct) = 0; // +0xD30 (slot 0x1A6)
    virtual void _b1a7() = 0;
    AI_VPAD4(b1a8) AI_VPAD4(b1ac) AI_VPAD4(b1b0) AI_VPAD4(b1b4)
    virtual bool CanEngageEnemyDC0(void* pEnemy) = 0; // +0xDC0 (slot 0x1B8)
    virtual void _b1b9() = 0; virtual void _b1ba() = 0; virtual void _b1bb() = 0;
    AI_VPAD4(b1bc) AI_VPAD16(b1c)
    AI_VPAD4(b1d0)
    virtual void _b1d4() = 0; virtual void _b1d5() = 0;
    virtual bool ShouldAlertEB0() = 0; // +0xEB0 (slot 0x1D6)
};

struct AI_BehavRangeVTable_AT
{
    AI_VPAD4(br0) AI_VPAD4(br4) AI_VPAD4(br8)
    virtual void _brc() = 0; virtual void _brd() = 0;
    virtual f32 GetMinRange70() = 0; // +0x70 (slot 0xE)
    virtual f32 GetMaxRange78() = 0; // +0x78 (slot 0xF)
    AI_VPAD4(br10)
    virtual void UpdateClearA0() = 0; // +0xA0 (slot 0x14)
};

extern "C"
{
    extern void* g_pWorldEntRef_AT;
    extern const char* g_apszSchedNames_AT[];
    extern AI_SchedEntryB8_AT g_aSchedTable_AT[];
    extern u8* g_pSchedNameDict_AT;
    extern u8* g_pFollowConfig_AT;
    extern char g_szEmptyStr_AT[];

    extern void AI_SetCurrentSched_AT(void* pThis, AI_SchedEntryB8_AT* pSched);
    extern void AI_CopyStr32_AT(char* pDst, const char* pSrc, u64 nMax);
    extern void* AI_FormatNamedEvent_AT(void* pThis, void* pField, u8 nFlag, const char* pszName, bool a, bool b, bool c, s32 d);
    extern void AI_ApplyNamedEvent_AT(void* pThis, void* pEvent);
    extern void AI_BaseSpawnWithFlags_AT(void* pThis, void* a, void* b, void* c, bool d, bool e, bool f, bool g);
    extern s32 AI_LookupSchedByName_AT(void* pDict, const char* pszName);
    extern void AI_PlayGestureAct_AT(void* pThis, s32 nAct, u16* pMods, s32 nModCount);
    extern s32 AI_CheckSpecialState_AT(void* pThis);
    extern bool AI_CheckCanMoveBehavior_AT(void* pThis);
    extern void AI_OnAlertTimer_AT(void* pThis, bool bFlag);
    extern s32 AI_SelectMoveActivity_AT(void* pThis, s32 nAct, s32 nZero);
    extern void AI_ApplySelectedAct_AT(void* pThis, s32 nAct);
}

// @decomp va=0x140e811d0 symbol=CAI_SetTargetEntIndex_AT status=cleaned name=CAI_SetTargetEntIndex_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetTargetEntIndex_AT(u8* pThis, u8* pEnt)
{
    if (pEnt && pEnt == g_pWorldEntRef_AT)
        return;
    if (pEnt)
        *(s32*)(pThis + 0x110) = *(s32*)(pEnt + 8);
    else
        *(s32*)(pThis + 0x110) = -1;
}


// ============================================================================
// Batch 5 — Constructors, reset routines, and low-branch AI helpers
// ============================================================================

struct AI_ActorBatch5VTable_AT
{
    AI_VPAD16(v0) AI_VPAD16(v1) AI_VPAD16(v2) AI_VPAD16(v3) AI_VPAD16(v4)
    AI_VPAD16(v5) AI_VPAD16(v6) AI_VPAD16(v7) AI_VPAD16(v8)
    AI_VPAD4(v90) AI_VPAD4(v94) AI_VPAD4(v98)
    virtual void _v9c() = 0; virtual void _v9d() = 0;
    virtual void GetMoveDest4F0(Vector* pOut, s32 nZero) = 0; // +0x4F0 (slot 0x9E)
    virtual void _v9f() = 0;
    AI_VPAD16(va) AI_VPAD16(vb) AI_VPAD16(vc) AI_VPAD16(vd) AI_VPAD16(ve)
    AI_VPAD16(vf)
    AI_VPAD4(v100) AI_VPAD4(v104) AI_VPAD4(v108) AI_VPAD4(v10c)
    virtual void _v110() = 0; virtual void _v111() = 0; virtual void _v112() = 0;
    virtual f32 GetSpeedScale898() = 0; // +0x898 (slot 0x113)
    virtual void _v114() = 0; virtual void _v115() = 0;
    virtual void _v116() = 0; virtual void _v117() = 0;
    AI_VPAD4(v118) AI_VPAD4(v11c) AI_VPAD16(v12)
    AI_VPAD4(v130)
    virtual void _v134() = 0; virtual void _v135() = 0;
    virtual Vector* GetEyeAngles9B0(Vector* pOut) = 0; // +0x9B0 (slot 0x136)
    virtual void _v137() = 0;
    AI_VPAD4(v138) AI_VPAD4(v13c) AI_VPAD16(v14) AI_VPAD16(v15)
    AI_VPAD16(v16) AI_VPAD16(v17)
    virtual void _v180() = 0; virtual void _v181() = 0;
    virtual void ClearAttackStateC10() = 0; // +0xC10 (slot 0x182)
    virtual void _v183() = 0;
    AI_VPAD4(v184) AI_VPAD4(v188) AI_VPAD4(v18c)
    virtual s32 TranslateSchedIdC80(s32 nSched) = 0; // +0xC80 (slot 0x190)
    virtual void StartInterruptTaskC88(void* pTask) = 0; // +0xC88 (slot 0x191)
};

struct AI_NavSubResetVTable_AT
{
    AI_VPAD4(nr0) AI_VPAD4(nr4)
    virtual void _nr8() = 0; virtual void _nr9() = 0;
    virtual void ResetPath50() = 0; // +0x50 (slot 0xA)
};

struct AI_RngStreamVTable_AT
{
    virtual void _r0() = 0; virtual void _r1() = 0; virtual void _r2() = 0;
    virtual s32 RandomInt18(s32 nMin, s32 nMax) = 0; // +0x18 (slot 3)
};

struct AI_SchedEvalRes_AT
{
    void* m_pBehav;
    s32 m_nSched;
    s32 m_nPad;
};

struct AI_NavDebugSample24_AT
{
    Vector m_vecPos;
    f32 m_flExpireTime;
    s32 m_nArgA;
    s32 m_nArgB;
};
static_assert(sizeof(AI_NavDebugSample24_AT) == 0x18, "AI_NavDebugSample24_AT size");

struct AI_HullBounds64_AT
{
    Vector m_vecExtents;
    u8 m_Pad0C[0x34];
};
static_assert(sizeof(AI_HullBounds64_AT) == 0x40, "AI_HullBounds64_AT size");

extern "C"
{
    extern Vector g_vecInvalid_AT;
    extern Vector g_vecNavZeroA_AT;
    extern Vector g_vecNavZeroB_AT;
    extern Vector g_vecSquadDefault_AT;
    extern void* g_vtbl_FlyerMain_AT[];
    extern void* g_vtbl_FlyerSubA_AT[];
    extern void* g_vtbl_FlyerSubB_AT[];
    extern void* g_vtbl_BehavA_AT[];
    extern void* g_vtbl_BehavASub_AT[];
    extern void* g_vtbl_BehavATail_AT[];
    extern void* g_vtbl_BehavB_AT[];
    extern void* g_vtbl_BehavBSub_AT[];
    extern void* g_vtbl_BehavC_AT[];
    extern void* g_vtbl_BehavCSub_AT[];
    extern void* g_vtbl_MotorMain_AT[];
    extern void* g_vtbl_MotorBase10_AT[];
    extern void* g_vtbl_MotorSub10_AT[];
    extern void** g_apBehavTable_AT;
    extern u8* g_pNavDebugConVar_AT;
    extern AI_HullBounds64_AT g_aHullBoundsTable_AT[];

    extern void AI_BaseFlyerCtor_AT(void* pThis);
    extern void AI_FlyerSubObjCtor_AT(void* pSub);
    extern void AI_FollowBehavCtor_AT(void* pSub);
    extern void AI_BaseCombatantCtor_AT(void* pThis);
    extern void AI_AssaultBehavCtor_AT(void* pSub);
    extern void AI_Memset_AT(void* pDst, s32 nVal, u64 nBytes);
    extern s32 AI_SelectDeadOrScriptSched_AT(void* pThis);
    extern void AI_EvalBehaviorSched_AT(void* pThis, AI_SchedEvalRes_AT* pOut, void* pEntry);
    extern void AI_ClearWeaponAttack_AT(void* pThis, s32 nZero);
    extern void AI_EnterStaggerState_AT(void* pThis);
    extern void AI_SquadRemoveMember_AT(void* pSquad, void* pMember);
    extern void* AI_SquadAddByName_AT(void* pUnused, void* pMember, const char* pszName);
    extern Vector* AI_SquadGetCenter_AT(void* pSquad);
    extern const char* AI_GetEntDebugName_AT(void* pThis);
    extern f32 floorf(f32 x);
    extern f32 sqrtf(f32 x);
    extern void AI_SetOwnerAngles_AT(void* pOwner, const Vector* pAngles);
    extern void AI_QueryHullCheck_AT(void* pThis, void* pArg1, const Vector* pBounds);
}

// @decomp va=0x140eba590 symbol=CAI_GetMoveDestPos_AT status=cleaned name=CAI_GetMoveDestPos_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* CAI_GetMoveDestPos_AT(AI_ActorBatch5VTable_AT* pThis, Vector* pOut)
{
    u8* pRaw = (u8*)pThis;
    u8* pNav = *(u8**)(pRaw + 0x5C28);
    if ((*(u32*)(pNav + 0x18) & 0xFFFFFFFDu) != 0)
    {
        if (*(u8*)(pRaw + 0x59B4) != 0)
        {
            *pOut = *(Vector*)(pRaw + 0x5E64);
            return pOut;
        }
        pThis->GetMoveDest4F0(pOut, 0);
        return pOut;
    }
    u8* pSub = *(u8**)(pRaw + 0x5C48);
    *pOut = *(Vector*)(pSub + 0xA4);
    return pOut;
}

// @decomp va=0x140ec7660 symbol=CAI_TryInterruptTask79_AT status=cleaned name=CAI_TryInterruptTask79_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_TryInterruptTask79_AT(AI_ActorBatch5VTable_AT* pThis)
{
    u8* pRaw = (u8*)pThis;
    s64 nIdx = *(s32*)(pRaw + 0x5B40);
    f32 flThresh = *(volatile f32*)((u8*)&g_pAISettingsTable_AT[nIdx] + 0x1B04);
    if (flThresh > 0.0f)
    {
        u8* pSub = *(u8**)(pRaw + 0x5E08);
        if (*(s32*)(pSub + 0x14) != -1)
        {
            u64 nTask = 0x79;
            pThis->StartInterruptTaskC88(&nTask);
            *(s32*)(*(u8**)(pRaw + 0x5E08) + 0x14) = -1;
            return true;
        }
    }
    return false;
}

// @decomp va=0x140ec5810 symbol=CAI_GetTurnMoveActivity_AT status=cleaned name=CAI_GetTurnMoveActivity_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_GetTurnMoveActivity_AT(u8* pThis)
{
    u8* pNav = *(u8**)(pThis + 0x5C28);
    u8* pPath = *(u8**)(pNav + 0x40);
    s32 nAct = *(s32*)(pPath + 0x5C);
    if (nAct != 0x0A)
    {
        if (nAct == 0x0B || (u32)(nAct - 0x110) <= 1u)
            return 0x155;
        return (*(u8*)(pThis + 0x63FC) != 0) ? 0x16F : 0x14C;
    }
    s64 nIdx = *(s32*)(pThis + 0x5B40);
    return (*((u8*)&g_pAISettingsTable_AT[nIdx] + 0x1A4C) != 0) ? 0x15E : 0x155;
}


// ============================================================================
// Batch 6 — Additional AI squad, behavior, network, and bitset helpers
// ============================================================================

struct AI_ActorBatch6VTable_AT
{
    AI_VPAD16(c0) AI_VPAD16(c1) AI_VPAD16(c2) AI_VPAD16(c3) AI_VPAD16(c4)
    AI_VPAD16(c5) AI_VPAD16(c6)
    AI_VPAD4(c70) AI_VPAD4(c74) AI_VPAD4(c78)
    virtual void _c7c() = 0; virtual void _c7d() = 0; virtual void _c7e() = 0;
    virtual void* GetEnemy3F8() = 0; // +0x3F8 (slot 0x7F)
    AI_VPAD16(c8) AI_VPAD16(c9) AI_VPAD16(ca) AI_VPAD16(cb) AI_VPAD16(cc)
    AI_VPAD16(cd) AI_VPAD16(ce) AI_VPAD16(cf) AI_VPAD16(c10) AI_VPAD16(c11)
    AI_VPAD16(c12) AI_VPAD16(c13) AI_VPAD16(c14) AI_VPAD16(c15) AI_VPAD16(c16)
    AI_VPAD16(c17) AI_VPAD16(c18)
    AI_VPAD4(c180) AI_VPAD4(c184) AI_VPAD4(c188)
    virtual void _c18c() = 0; virtual void _c18d() = 0; virtual void _c18e() = 0;
    virtual s32 SelectSchedFromTaskC78(s32 nPrev, s32 nTaskId, void* pExtra) = 0; // +0xC78 (slot 0x18F)
    virtual s32 TranslateSchedIdC80(s32 nSched) = 0; // +0xC80 (slot 0x190)
    virtual void _c191() = 0; virtual void _c192() = 0; virtual void _c193() = 0;
    AI_VPAD4(c194)
    virtual void _c198() = 0; virtual void _c199() = 0; virtual void _c19a() = 0;
    virtual s32 GetCustomSchedCD8() = 0; // +0xCD8 (slot 0x19B)
};

struct AI_BitMaskEntry24_AT
{
    u8 m_Pad00[8];
    u32* m_pBits;
    u8 m_Pad10[8];
};
static_assert(sizeof(AI_BitMaskEntry24_AT) == 0x18, "AI_BitMaskEntry24_AT size");

extern "C"
{
    extern AI_BitMaskEntry24_AT* g_pBitTableA_AT;
    extern AI_BitMaskEntry24_AT* g_pBitTableB_AT;
    extern u32 g_aTailBitMasks_AT[32];

    extern bool AI_FindAssaultObj_AT(void* pThis, void** ppOut);
    extern void AI_ScriptError1_AT(const char* pszFmt, const char* pszArg);
    extern void AI_SquadRemoveMemberEx_AT(void* pSquad, void* pMember, s32 nZero);
    extern void AI_ReleaseHintObj_AT(void* pThis, f32 flDelay);
    extern void AI_ClearVecHelper_AT(void* pVec, s32 nZero);
    extern void AI_NetworkDtorImpl_AT(void* pNet);
    extern void AI_DispatchSchedById_AT(void* pThis, void* pArg, s32 nId);
    extern void AI_FollowClearTarget_AT(void* pBehav, void* pField);
    extern s32 AI_FindBehavByName_AT(const char* pszName);
}

// @decomp va=0x140ebf350 symbol=CAI_SetSquadName_AT status=cleaned name=CAI_SetSquadName_AT subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_SetSquadName_AT(u8* pThis, const char* pszName)
{
    if ((*(u32*)(pThis + 0x5BF8) & 0x40000u) == 0)
    {
        AI_ScriptError1_AT("SetSquad Input received for NPC %s, but that NPC can't use squads.\n", AI_GetEntDebugName_AT(pThis));
        return;
    }
    const char* pszFinal = (pszName && *pszName != 0) ? pszName : 0;
    *(const char* volatile*)(pThis + 0x5DD8) = pszFinal;
    if (!pszFinal)
    {
        void* pSquad = *(void**)(pThis + 0x5DD0);
        if (pSquad)
        {
            AI_SquadRemoveMemberEx_AT(pSquad, pThis, 0);
            *(void**)(pThis + 0x5DD0) = 0;
        }
        return;
    }
    *(void**)(pThis + 0x5DD0) = AI_SquadAddByName_AT(pThis, pThis, pszFinal);
}


// ============================================================================
// Batch 7 — Clean floating-point AI distance, timer, and motor helpers
// ============================================================================

struct AI_GlobalRngVTable_AT
{
    virtual void _gr0() = 0; virtual void _gr1() = 0;
    virtual f32 RandomFloat10(f32 flMin, f32 flMax) = 0; // +0x10 (slot 2)
};

struct AI_FollowGoalCheckVTable_AT
{
    virtual void _fg0() = 0;
    virtual bool CheckGoalPos08(const Vector* pPos) = 0; // +0x08 (slot 1)
};

struct AI_MotorSpeedVTable_AT
{
    AI_VPAD4(ms0) AI_VPAD4(ms4) AI_VPAD4(ms8)
    virtual void _msc() = 0; virtual void _msd() = 0;
    virtual f32 CalcMaxStep70(f32 flScale) = 0; // +0x70 (slot 0xE)
};

extern "C"
{
    extern AI_GlobalRngVTable_AT* g_pGlobalRngVtbl_AT;
}

// @decomp va=0x140e80fa0 symbol=CAI_RandTimerReset_AT status=cleaned name=CAI_RandTimerReset_AT subsys=ai_and_nav
#pragma float_control(precise, on, push)
extern "C" DECOMP_NOINLINE void CAI_RandTimerReset_AT(u8* pThis)
{
    f32 flMax = *(f32*)(pThis + 8);
    if (flMax == 0.0f)
    {
        *(f32*)pThis = g_pGlobals_AT->m_flCurTime + *(f32*)(pThis + 4);
        return;
    }
    AI_GlobalRngVTable_AT* pRng = (AI_GlobalRngVTable_AT*)&g_pGlobalRngVtbl_AT;
    f32 flRand = pRng->RandomFloat10(*(f32*)(pThis + 4), flMax);
    *(f32*)pThis = flRand + (*(decltype(g_pGlobals_AT) volatile*)&g_pGlobals_AT)->m_flCurTime;
}
#pragma float_control(pop)

// @decomp va=0x140f05470 symbol=CAI_Motor_GetStepHeight_AT status=cleaned name=CAI_Motor_GetStepHeight subsys=ai_and_nav
extern "C" DECOMP_NOINLINE f32 CAI_Motor_GetStepHeight_AT(AI_MotorSpeedVTable_AT* pThis)
{
    u8* pRaw = (u8*)pThis;
    f32 flInterval = *(f32*)(pRaw + 0x98);
    AI_ActorBatch5VTable_AT* pOwner = *(AI_ActorBatch5VTable_AT**)(pRaw + 8);
    f32 flMoveDist = pOwner->GetSpeedScale898() * flInterval;
    f32 flStep = pThis->CalcMaxStep70(10.0f);
    if (flMoveDist > flStep)
        flStep = flMoveDist;
    s64 nHull = *(s32*)(*(u8**)(pRaw + 8) + 0x15F4);
    u8* pHullEntry = (u8*)&g_aHullBoundsTable_AT[nHull];
    f32 flHullH = *(f32*)(pHullEntry + 0x1C) - *(f32*)(pHullEntry + 0x10);
    if (flHullH > flStep)
        return flHullH;
    return flStep;
}
