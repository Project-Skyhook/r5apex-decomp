// Server-side Squirrel native wrappers: player/entity array builders, string/asset getters,
// boolean state queries, entity property mutators, and world script bindings.

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "vscript/native_calls.h"
#include "mathlib/vector.h"
#include <intrin.h>

struct SQString_SSN3
{
    u8 pad_00[0x40];
    char m_szVal[1];            // +0x40
};

struct SQObject_SSN3
{
    union
    {
        struct
        {
            u32 m_nType;        // +0x00
            u32 pad_04;
            union
            {
                s32 m_nInt;
                f32 m_flFloat;
                void* m_pPtr;
                SQString_SSN3* m_pStr;
            };                  // +0x08
        };
        struct
        {
            u32 m_nVecType;     // +0x00
            Vector m_vecVal;    // +0x04..+0x0f
        };
    };
};

struct SQSharedState_SSN3
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SSN3
{
    u8 pad_00[0x54];
    s32 m_nStackBaseIdx;        // +0x54
    SQObject_SSN3* m_pStackBase;  // +0x58
    SQSharedState_SSN3* m_pShared; // +0x60
    u8 pad_68[0x10];
    s32 m_nTopIdx;              // +0x78
};

struct CPlayerEdictList_SSN3
{
    u8 pad_00[0x3c040];
    u8* m_pPlayers[128];        // +0x3c040
};

struct CGlobalVars_SSN3
{
    u8 pad_00[0x10];
    f32 curtime;                // +0x10
    u8 pad_14[0x14];
    f32 m_flTime28;             // +0x28
    u8 pad_2c[0x08];
    s32 m_nMaxClients;          // +0x34
    u8 pad_38[0x40];
    CPlayerEdictList_SSN3* m_pEdictList; // +0x78
};

struct CItemDef_SSN3
{
    const char* m_pszName;      // +0x00
    char m_szSubName[0x10c];    // +0x08
    u8 m_bFlag114;              // +0x114
    u8 pad_115[0x0b];
};                              // sizeof == 0x120

struct CGameRules_SSN3
{
    u8 pad_00[0xb38];
    u32 m_nFlags;               // +0xb38
    u8 m_bFlag;                 // +0xb3c
};

struct CSlotVecPair_SSN3
{
    f32 m_flA[3];               // +0x00
    f32 m_flB[3];               // +0x0c
};                              // sizeof == 0x18

struct CEffectSlot_SSN3
{
    u8 pad_00[0x14];
    f32 m_flDuration;           // +0x14
    u8 pad_18[0x08];
    s32 m_nHandle;              // +0x20
    u32 pad_24;
};                              // sizeof == 0x28

struct CTrackPoint_SSN3
{
    f32 m_flTime;               // +0x00
    u8 pad_04[0x40];
};                              // sizeof == 0x44

struct CTrackData_SSN3
{
    u8 pad_00[0x308];
    CTrackPoint_SSN3* m_pPoints; // +0x308
    u8 pad_310[0x08];
    s32 m_nCount;               // +0x318
};

extern "C" CGlobalVars_SSN3* g_pGlobals_SSN3;
extern "C" u32 g_nPlayerClassOff_SSN3;
extern "C" u32 g_nPlayerStrOff_SSN3;
extern "C" s32 g_nEntArrayCount_SSN3;
extern "C" u8** g_ppEntArray_SSN3;
extern "C" CItemDef_SSN3* g_pItemDefs_SSN3;
extern "C" s32 g_nItemDefCount_SSN3;
extern "C" void** g_ppWorldEntSlot_SSN3;
extern "C" const char* g_pszStateNames_SSN3[];
extern "C" CGameRules_SSN3* g_pGameRules_SSN3;
extern "C" u32 g_FlagArray_SSN3[5];
extern "C" s32 g_nScriptPhase_SSN3;
extern "C" u64 g_nPhaseCount_SSN3;
extern "C" u32 g_nSeedA_SSN3;
extern "C" u32 g_nSeedB_SSN3;
extern "C" u32 g_nPhaseHash_SSN3;
extern "C" f32 g_flParam0_SSN3_14D4EBF38;
extern "C" f32 g_flParam0_SSN3_14D4EBF44;
extern "C" f32 g_flParam0_SSN3_14D4EBF28;
extern "C" f32 g_flParam1_SSN3_14D4EBF3C;
extern "C" f32 g_flParam1_SSN3_14D4EBF48;
extern "C" f32 g_flParam1_SSN3_14D4ECEF4;
extern "C" f32 g_flParam2_SSN3;
extern "C" CSlotVecPair_SSN3 g_SlotVecs_SSN3[];
extern "C" u8* g_pActiveObj_SSN3;
extern "C" u8* g_pExpectedObj_SSN3;
extern "C" Vector g_vecZero_SSN3;
extern "C" u8 g_bActiveFlag_SSN3;
extern "C" u8 g_bSubFlag_SSN3;
extern "C" u64 g_nActiveHandle_SSN3;
extern "C" u8 g_bTimerStarted_SSN3;
extern "C" u64 g_nTimerStartTsc_SSN3;

extern "C" void sq_newarray_SSN3(SQVM_SSN3* vm, s32 size);
extern "C" void sq_pushobject_SSN3(SQVM_SSN3* vm, SQObject_SSN3 obj);
extern "C" void sq_arrayappend_SSN3(SQVM_SSN3* vm, s32 idx);
extern "C" void sq_pushstring_SSN3(SQVM_SSN3* vm, const char* s, s32 len);
extern "C" void sq_pushasset_SSN3(SQVM_SSN3* vm, const char* s, s32 len);
extern "C" void sq_pushfloat_SSN3(SQVM_SSN3* vm, f32 val);
extern "C" void sq_pushvector_SSN3(SQVM_SSN3* vm, const Vector* v);
extern "C" void sq_pushentity_SSN3(SQVM_SSN3* vm, void* ent);

extern "C" SQObject_SSN3* CBaseEntity_GetScriptInstance_SSN3(void* ent);
extern "C" bool TeamsAreEnemies_SSN3(s32 teamA, s32 teamB);
extern "C" const char* LookupTableStr_SSN3(const char* key, s32 idx);
extern "C" const char* EntGetKeyValStr_SSN3(void* ent, const char* key);
extern "C" const char** EntGetIdxStr_SSN3(void* ent, const char** outStr, s32 idx);
extern "C" const char* EntGetTwoIntStr_SSN3(void* ent, s32 a, s32 b);
extern "C" const char** LookupAssetStr2_SSN3(const char** outStr, const char* a, const char* b);
extern "C" const char** LookupAssetStr1_SSN3(const char** outStr, s32 idx);
extern "C" bool CheckTwoStrings_SSN3(const char* a, const char* b);
extern "C" bool CheckTwoInts_SSN3(s32 a, s32 b);
extern "C" bool CheckVecPos_SSN3(const Vector* v);
extern "C" u8* FindNamedItem_SSN3(const char* name);
extern "C" u64 LookupBitFlag_SSN3(const char* name);
extern "C" bool EntCheckFlag_SSN3(void* ent);
extern "C" s32 RegisterPhaseEntry_SSN3(SQVM_SSN3* vm, const char* name, u32 flags, u8 mode, u64 extra);
extern "C" u32 ComputePhaseSeed_SSN3();
extern "C" void EntUpdateScaleA_SSN3(void* ent, s32 flag);
extern "C" void EntUpdateScaleB_SSN3(void* ent);
extern "C" void EntUpdateScaleC_SSN3(void* ent);
extern "C" void EntStartAction_SSN3(void* ent, const Vector* v1, const Vector* v2);
extern "C" void EntEnableFlag_SSN3(void* ent, bool b);
extern "C" void EntSetBitMask_SSN3(void* ent, u64 mask);
extern "C" void CollisionSetSolid_SSN3(void* col, u32 val);
extern "C" void CollisionSetFlags_SSN3(void* col, u32 val);
extern "C" void EntSetStateZero_SSN3(void* ent, s32 val);
extern "C" void CopyStringN_SSN3(char* dst, const char* src, u64 len);
extern "C" bool EntCheckIndex_SSN3(void* ent, s32 idx);
extern "C" const Vector* EntGetAttachmentVec_SSN3(void* ent, s32 idx, s32 flag);
extern "C" void PushEntityListVec_SSN3(SQVM_SSN3* vm, s32 zero, const Vector* v);
extern "C" s32 PrecacheResourceInt_SSN3(const char* s);
extern "C" bool PrecacheResourceBool_SSN3(const char* s);
extern "C" CTrackData_SSN3* GetTrackData_SSN3(SQVM_SSN3* vm);
extern "C" void EntSetOptObj_SSN3(void* ent, const SQObject_SSN3* obj);
extern "C" void EntApplyOp_SSN3(void* ent);
extern "C" void* EntGetChildA_SSN3(void* ent);
extern "C" void* EntGetChildB_SSN3(void* ent);
extern "C" void EntSetModeInt_SSN3_140B60A40(void* ent, s32 mode);
extern "C" void EntDB3_SubAmmoAndStamp(void* ent, s32 mode);
extern "C" void EntSetVecParam_SSN3(void* ent, const Vector* v);
extern "C" void EntRefreshScript_SSN3(void* ent);
extern "C" void SQPushUInt64_SSN3(SQVM_SSN3* vm, u64 val);
extern "C" void EntClearState_SSN3(void* ent);
extern "C" void PushFilteredArray_SSN3(SQVM_SSN3* vm, s32 team, bool flag);
extern "C" bool LookupNamedObject_SSN3(SQVM_SSN3* vm, const char* name);
extern "C" void EntResetA_SSN3(void* ent, s32 zero);
extern "C" void EntResetB_SSN3(void* ent, s32 zero);
extern "C" s32 DispatchVarArgs_SSN3(SQVM_SSN3* vm, bool flag);

static __forceinline s32 SQCheckError_SSN3(SQVM_SSN3* vm)
{
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return 1;
    ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
    return -1;
}

static __forceinline s32 SQCheckErrorVoid_SSN3(SQVM_SSN3* vm)
{
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return 0;
    ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
    return -1;
}

static __forceinline s32 SQPushStringAndCheck_SSN3(SQVM_SSN3* vm, const char* s)
{
    s32 ret = -1;
    sq_pushstring_SSN3(vm, s, ret);
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        ret = 1;
    else
        ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
    return ret;
}

static __forceinline s32 SQPushAssetAndCheck_SSN3(SQVM_SSN3* vm, const char* s)
{
    s32 ret = -1;
    sq_pushasset_SSN3(vm, s, ret);
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        ret = 1;
    else
        ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
    return ret;
}

static __forceinline s32 SQGetIntArg_SSN3(SQObject_SSN3* obj)
{
    if (obj->m_nType == 0x5000002u)
        return obj->m_nInt;
    return (s32)obj->m_flFloat;
}

static __forceinline f32 SQGetFloatArg_SSN3(SQObject_SSN3* obj)
{
    if (obj->m_nType == 0x5000004u)
        return obj->m_flFloat;
    return (f32)obj->m_nInt;
}

static __forceinline u8* UTIL_PlayerByIndexCached_SSN3(CGlobalVars_SSN3* g, s32 maxClients, s32 idx)
{
    if (idx <= 0 || idx > maxClients)
        return nullptr;
    s16 s = (s16)idx;
    if (s == -1)
        return nullptr;
    return g->m_pEdictList->m_pPlayers[s];
}

static __forceinline bool IsPilotClass_SSN3(u8* ent)
{
    u32 v = *(u32*)(*(u8**)(ent + 0x5f08) + g_nPlayerClassOff_SSN3);
    return (v & 0xfffffff9u) == 0 && v != 6;
}

static __forceinline void AppendEntityToSQArray_SSN3(SQVM_SSN3* vm, u8* ent)
{
    SQObject_SSN3* obj = CBaseEntity_GetScriptInstance_SSN3(ent);
    if (obj)
    {
        sq_pushobject_SSN3(vm, *obj);
        sq_arrayappend_SSN3(vm, -2);
    }
}

// ============================================================================
// Section A: Player / Entity Array Builders (sq_newarray)
// ============================================================================

// @decomp va=0x140c7eb10 symbol=SQ_GetPlayerArray_SSN3 status=cleaned name=Script_GetPlayerArray subsys=server_and_world
extern "C" s32 SQ_GetPlayerArray_SSN3(SQVM_SSN3* vm)
{
    sq_newarray_SSN3(vm, 0);
    CGlobalVars_SSN3* g = g_pGlobals_SSN3;
    s32 i = 1;
    s32 maxC = g->m_nMaxClients;
    if (maxC >= 1)
    {
        do
        {
            u8* p = UTIL_PlayerByIndexCached_SSN3(g, maxC, i);
            if (p && *(s32*)(p + 0x6300) != 2 && *(s32*)(p + 0x594) != 1 && *(u8*)(p + 0x6e39) != 0)
            {
                AppendEntityToSQArray_SSN3(vm, p);
                g = g_pGlobals_SSN3;
            }
            maxC = g->m_nMaxClients;
            ++i;
        } while (i <= maxC);
    }
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c7ed20 symbol=SQ_GetPlayerArrayOfEnemies_SSN3 status=cleaned name=Script_GetPlayerArrayOfEnemies subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayOfEnemies_SSN3(SQVM_SSN3* vm)
{
    s32 team;
    SQObject_SSN3* arg = &vm->m_pStackBase[1];
    u32 ty = arg->m_nType;
    if (ty & 0x04000000u)
    {
        if (ty == 0x5000004u)
            team = (s32)arg->m_flFloat;
        else
            team = arg->m_nInt;
    }
    sq_newarray_SSN3(vm, 0);
    CGlobalVars_SSN3* g = g_pGlobals_SSN3;
    s32 i = 1;
    s32 maxC = g->m_nMaxClients;
    if (maxC >= 1)
    {
        do
        {
            u8* p = UTIL_PlayerByIndexCached_SSN3(g, maxC, i);
            if (p && *(s32*)(p + 0x6300) != 2 && TeamsAreEnemies_SSN3(team, *(s32*)(p + 0x594)) && *(u8*)(p + 0x6e39) != 0)
            {
                AppendEntityToSQArray_SSN3(vm, p);
                g = g_pGlobals_SSN3;
            }
            maxC = g->m_nMaxClients;
            ++i;
        } while (i <= maxC);
    }
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c7ee60 symbol=SQ_GetPlayerArrayAlive_SSN3 status=cleaned name=Script_GetPlayerArrayAlive subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayAlive_SSN3(SQVM_SSN3* vm)
{
    sq_newarray_SSN3(vm, 0);
    CGlobalVars_SSN3* g = g_pGlobals_SSN3;
    s32 i = 1;
    s32 maxC = g->m_nMaxClients;
    if (maxC >= 1)
    {
        do
        {
            u8* p = UTIL_PlayerByIndexCached_SSN3(g, maxC, i);
            if (p && *(s32*)(p + 0x6300) != 2 && *(s32*)(p + 0x594) != 1 && *(u8*)(p + 0x6e39) != 0 && *(u8*)(p + 0x499) == 0)
            {
                AppendEntityToSQArray_SSN3(vm, p);
                g = g_pGlobals_SSN3;
            }
            maxC = g->m_nMaxClients;
            ++i;
        } while (i <= maxC);
    }
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c7f0a0 symbol=SQ_GetPlayerArrayOfEnemiesAlive_SSN3 status=cleaned name=Script_GetPlayerArrayOfEnemiesAlive subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayOfEnemiesAlive_SSN3(SQVM_SSN3* vm)
{
    s32 team;
    SQObject_SSN3* arg = &vm->m_pStackBase[1];
    u32 ty = arg->m_nType;
    if (ty & 0x04000000u)
    {
        if (ty == 0x5000004u)
            team = (s32)arg->m_flFloat;
        else
            team = arg->m_nInt;
    }
    sq_newarray_SSN3(vm, 0);
    CGlobalVars_SSN3* g = g_pGlobals_SSN3;
    s32 i = 1;
    s32 maxC = g->m_nMaxClients;
    if (maxC >= 1)
    {
        do
        {
            u8* p = UTIL_PlayerByIndexCached_SSN3(g, maxC, i);
            if (p && *(s32*)(p + 0x6300) != 2 && TeamsAreEnemies_SSN3(team, *(s32*)(p + 0x594)) && *(u8*)(p + 0x6e39) != 0 && *(u8*)(p + 0x499) == 0)
            {
                AppendEntityToSQArray_SSN3(vm, p);
                g = g_pGlobals_SSN3;
            }
            maxC = g->m_nMaxClients;
            ++i;
        } while (i <= maxC);
    }
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c7f1f0 symbol=SQ_GetPlayerArrayPilots_SSN3 status=cleaned name=Script_GetPlayerArrayPilots subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayPilots_SSN3(SQVM_SSN3* vm)
{
    sq_newarray_SSN3(vm, 0);
    CGlobalVars_SSN3* g = g_pGlobals_SSN3;
    s32 i = 1;
    s32 maxC = g->m_nMaxClients;
    if (maxC >= 1)
    {
        do
        {
            u8* p = UTIL_PlayerByIndexCached_SSN3(g, maxC, i);
            if (p && *(s32*)(p + 0x6300) != 2 && *(s32*)(p + 0x594) != 1 && *(u8*)(p + 0x6e39) != 0 && IsPilotClass_SSN3(p))
            {
                AppendEntityToSQArray_SSN3(vm, p);
                g = g_pGlobals_SSN3;
            }
            maxC = g->m_nMaxClients;
            ++i;
        } while (i <= maxC);
    }
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c7f470 symbol=SQ_GetPlayerArrayPilotsOfEnemies_SSN3 status=cleaned name=Script_GetPlayerArrayPilotsOfEnemies subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayPilotsOfEnemies_SSN3(SQVM_SSN3* vm)
{
    s32 team;
    SQObject_SSN3* arg = &vm->m_pStackBase[1];
    u32 ty = arg->m_nType;
    if (ty & 0x04000000u)
    {
        if (ty == 0x5000004u)
            team = (s32)arg->m_flFloat;
        else
            team = arg->m_nInt;
    }
    sq_newarray_SSN3(vm, 0);
    CGlobalVars_SSN3* g = g_pGlobals_SSN3;
    s32 i = 1;
    s32 maxC = g->m_nMaxClients;
    if (maxC >= 1)
    {
        do
        {
            u8* p = UTIL_PlayerByIndexCached_SSN3(g, maxC, i);
            if (p && *(s32*)(p + 0x6300) != 2 && TeamsAreEnemies_SSN3(team, *(s32*)(p + 0x594)) && *(u8*)(p + 0x6e39) != 0 && IsPilotClass_SSN3(p))
            {
                AppendEntityToSQArray_SSN3(vm, p);
                g = g_pGlobals_SSN3;
            }
            maxC = g->m_nMaxClients;
            ++i;
        } while (i <= maxC);
    }
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c7f5d0 symbol=SQ_GetPlayerArrayPilotsAlive_SSN3 status=cleaned name=Script_GetPlayerArrayPilotsAlive subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayPilotsAlive_SSN3(SQVM_SSN3* vm)
{
    sq_newarray_SSN3(vm, 0);
    CGlobalVars_SSN3* g = g_pGlobals_SSN3;
    s32 i = 1;
    s32 maxC = g->m_nMaxClients;
    if (maxC >= 1)
    {
        do
        {
            u8* p = UTIL_PlayerByIndexCached_SSN3(g, maxC, i);
            if (p && *(s32*)(p + 0x6300) != 2 && *(s32*)(p + 0x594) != 1 && *(u8*)(p + 0x6e39) != 0 && IsPilotClass_SSN3(p) && *(u8*)(p + 0x499) == 0)
            {
                AppendEntityToSQArray_SSN3(vm, p);
                g = g_pGlobals_SSN3;
            }
            maxC = g->m_nMaxClients;
            ++i;
        } while (i <= maxC);
    }
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c7f860 symbol=SQ_GetPlayerArrayPilotsOfEnemiesAlive_SSN3 status=cleaned name=Script_GetPlayerArrayPilotsOfEnemiesAlive subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayPilotsOfEnemiesAlive_SSN3(SQVM_SSN3* vm)
{
    s32 team;
    SQObject_SSN3* arg = &vm->m_pStackBase[1];
    u32 ty = arg->m_nType;
    if (ty & 0x04000000u)
    {
        if (ty == 0x5000004u)
            team = (s32)arg->m_flFloat;
        else
            team = arg->m_nInt;
    }
    sq_newarray_SSN3(vm, 0);
    CGlobalVars_SSN3* g = g_pGlobals_SSN3;
    s32 i = 1;
    s32 maxC = g->m_nMaxClients;
    if (maxC >= 1)
    {
        do
        {
            u8* p = UTIL_PlayerByIndexCached_SSN3(g, maxC, i);
            if (p && *(s32*)(p + 0x6300) != 2 && TeamsAreEnemies_SSN3(team, *(s32*)(p + 0x594)) && *(u8*)(p + 0x6e39) != 0 && IsPilotClass_SSN3(p) && *(u8*)(p + 0x499) == 0)
            {
                AppendEntityToSQArray_SSN3(vm, p);
                g = g_pGlobals_SSN3;
            }
            maxC = g->m_nMaxClients;
            ++i;
        } while (i <= maxC);
    }
    return SQCheckError_SSN3(vm);
}

// ============================================================================
// Section B: String & Asset Push Natives (sq_pushstring / sq_pushasset)
// ============================================================================

// @decomp va=0x140c82780 symbol=SQ_LookupTableStr_SSN3 status=cleaned name=Script_LookupTableString subsys=server_and_world
extern "C" s32 SQ_LookupTableStr_SSN3(SQVM_SSN3* vm)
{
    SQObject_SSN3* base = vm->m_pStackBase;
    s32 idx = SQGetIntArg_SSN3(&base[2]);
    const char* s = LookupTableStr_SSN3(base[1].m_pStr->m_szVal, idx);
    sq_pushstring_SSN3(vm, s, -1);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c86af0 symbol=SQ_GetItemDefName_SSN3 status=cleaned name=Script_GetItemDefName subsys=server_and_world
extern "C" s32 SQ_GetItemDefName_SSN3(SQVM_SSN3* vm)
{
    s32 idx = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    const char* s = g_pItemDefs_SSN3[idx].m_pszName;
    if (!s)
        s = "";
    sq_pushstring_SSN3(vm, s, -1);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140d19d90 symbol=SQEnt_GetKeyValueStr_SSN3 status=cleaned name=CBaseEntity::Script_GetKeyValueString subsys=server_and_world
extern "C" s32 SQEnt_GetKeyValueStr_SSN3(SQVM_SSN3* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    const char* s = EntGetKeyValStr_SSN3(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQPushStringAndCheck_SSN3(vm, s);
}

// @decomp va=0x140d1cb20 symbol=SQEnt_GetIndexedStr_SSN3 status=cleaned name=CBaseEntity::Script_GetIndexedString subsys=server_and_world
extern "C" s32 SQEnt_GetIndexedStr_SSN3(SQVM_SSN3* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    s32 idx = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    const char* outStr;
    const char** res = EntGetIdxStr_SSN3(ent, &outStr, idx);
    return SQPushStringAndCheck_SSN3(vm, *res);
}

// @decomp va=0x140d23bd0 symbol=SQEnt_GetTwoIntStr_SSN3 status=cleaned name=CBaseEntity::Script_GetAnimActivityName subsys=server_and_world
extern "C" s32 SQEnt_GetTwoIntStr_SSN3(SQVM_SSN3* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSN3* base = vm->m_pStackBase;
    s32 b = SQGetIntArg_SSN3(&base[2]);
    s32 a = SQGetIntArg_SSN3(&base[1]);
    const char* s = EntGetTwoIntStr_SSN3(ent, a, b);
    return SQPushStringAndCheck_SSN3(vm, s);
}

// @decomp va=0x140e68100 symbol=SQEnt_GetCustomName_SSN3 status=cleaned name=CBaseEntity::Script_GetCustomName subsys=server_and_world
extern "C" s32 SQEnt_GetCustomName_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    const char* s = "";
    if (*(u64*)(ent + 0xb38) != 0)
        s = *(const char**)(ent + 0xb20);
    return SQPushStringAndCheck_SSN3(vm, s);
}

// @decomp va=0x140e6ff60 symbol=SQPlayer_GetStateName_SSN3 status=cleaned name=CPlayer::Script_GetStateName subsys=server_and_world
extern "C" s32 SQPlayer_GetStateName_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    return SQPushStringAndCheck_SSN3(vm, g_pszStateNames_SSN3[*(u8*)(ent + 0x5ef0)]);
}

// @decomp va=0x140e75530 symbol=SQPlayer_GetSettingsStr_SSN3 status=cleaned name=CPlayer::Script_GetPlayerSettingsString subsys=server_and_world
extern "C" s32 SQPlayer_GetSettingsStr_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    const char* s = *(const char**)(*(u8**)(ent + 0x5f08) + g_nPlayerStrOff_SSN3);
    return SQPushStringAndCheck_SSN3(vm, s);
}

// @decomp va=0x140e7bf20 symbol=SQPlayer_GetFlag65a6Str_SSN3 status=cleaned name=CPlayer::Script_GetFlag65a6String subsys=server_and_world
extern "C" s32 SQPlayer_GetFlag65a6Str_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    const char* s = (*(u8*)(ent + 0x65a6) != 0) ? "freelook" : "orbit";
    return SQPushStringAndCheck_SSN3(vm, s);
}

// @decomp va=0x140e7c110 symbol=SQPlayer_GetFlag65a5Str_SSN3 status=cleaned name=CPlayer::Script_GetFlag65a5String subsys=server_and_world
extern "C" s32 SQPlayer_GetFlag65a5Str_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    const char* s = (*(u8*)(ent + 0x65a5) != 0) ? "freelook" : "orbit";
    return SQPushStringAndCheck_SSN3(vm, s);
}

// @decomp va=0x140c83100 symbol=SQ_LookupAssetStr2A_SSN3 status=cleaned name=Script_LookupAssetString2A subsys=server_and_world
extern "C" s32 SQ_LookupAssetStr2A_SSN3(SQVM_SSN3* vm)
{
    SQObject_SSN3* base = vm->m_pStackBase;
    const char* outStr;
    const char** res = LookupAssetStr2_SSN3(&outStr, base[1].m_pStr->m_szVal, base[2].m_pStr->m_szVal);
    sq_pushasset_SSN3(vm, *res, -1);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c83740 symbol=SQ_LookupAssetStr1_SSN3 status=cleaned name=Script_LookupAssetString1 subsys=server_and_world
extern "C" s32 SQ_LookupAssetStr1_SSN3(SQVM_SSN3* vm)
{
    s32 idx = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    const char* outStr;
    const char** res = LookupAssetStr1_SSN3(&outStr, idx);
    sq_pushasset_SSN3(vm, *res, -1);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e75760 symbol=SQPlayer_GetCurrentSettingsAsset_SSN3 status=cleaned name=CPlayer::Script_GetCurrentSettingsAsset subsys=server_and_world
extern "C" s32 SQPlayer_GetCurrentSettingsAsset_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ptr = *(u8**)((u8*)rawEnt + 0x5f10);
    return SQPushAssetAndCheck_SSN3(vm, *(const char**)(ptr + 0x10));
}

// ============================================================================
// Section C: Boolean & Entity Push Natives (sq_pushbool / sq_pushentity)
// ============================================================================

// @decomp va=0x140c82720 symbol=SQ_CheckTwoStringsA_SSN3 status=cleaned name=Script_CheckTwoStringsA subsys=server_and_world
extern "C" s32 SQ_CheckTwoStringsA_SSN3(SQVM_SSN3* vm)
{
    SQObject_SSN3* base = vm->m_pStackBase;
    bool b = CheckTwoStrings_SSN3(base[1].m_pStr->m_szVal, base[2].m_pStr->m_szVal);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c83db0 symbol=SQ_PushTrue_SSN3 status=cleaned name=Script_IsServer subsys=server_and_world
extern "C" s32 SQ_PushTrue_SSN3(SQVM_SSN3* vm)
{
    ScriptNative::PushBool(vm, 1);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c846d0 symbol=SQ_GameRulesBitFlag_SSN3 status=cleaned name=Script_GameRulesHasFlagBit subsys=server_and_world
extern "C" s32 SQ_GameRulesBitFlag_SSN3(SQVM_SSN3* vm)
{
    s32 bit = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    u32 b = (g_pGameRules_SSN3->m_nFlags & (1u << bit)) != 0;
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c85d40 symbol=SQ_GameRulesBoolFlag_SSN3 status=cleaned name=Script_GameRulesGetBoolFlag subsys=server_and_world
extern "C" s32 SQ_GameRulesBoolFlag_SSN3(SQVM_SSN3* vm)
{
    ScriptNative::PushBool(vm, g_pGameRules_SSN3->m_bFlag != 0);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140d15420 symbol=SQEnt_HasTeamBit_SSN3 status=cleaned name=CBaseEntity::Script_HasTeamBit subsys=server_and_world
extern "C" s32 SQEnt_HasTeamBit_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 bit = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    u32 mask = *(u32*)((u8*)rawEnt + 0x21c);
    bool ok = (mask == 0) || ((mask & (1u << bit)) != 0);
    ScriptNative::PushBool(vm, ok);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140d1cc60 symbol=SQEnt_IsSolid_SSN3 status=cleaned name=CBaseEntity::Script_IsSolid subsys=server_and_world
extern "C" s32 SQEnt_IsSolid_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    bool b = (*(u8*)(ent + 0x354) != 0) && ((*(u8*)(ent + 0x350) & 0x44) == 0);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140d1f130 symbol=SQEnt_IsState4Or7_SSN3 status=cleaned name=CBaseEntity::Script_IsState4Or7 subsys=server_and_world
extern "C" s32 SQEnt_IsState4Or7_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 st = *(s32*)((u8*)rawEnt + 0x17fc);
    bool b = (st == 4) || (st == 7);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140d1f650 symbol=SQEnt_IsAliveAndActive_SSN3 status=cleaned name=CBaseEntity::Script_IsAliveAndActive subsys=server_and_world
extern "C" s32 SQEnt_IsAliveAndActive_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    u32 b = 0;
    if (*(u8*)(ent + 0x499) == 0)
    {
        f32 t = *(f32*)(ent + 0x15b8);
        b = !(t < g_pGlobals_SSN3->m_flTime28);
    }
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140d254e0 symbol=SQ_AllFlagsCleared_SSN3 status=cleaned name=Script_AllFlagsCleared subsys=server_and_world
extern "C" s32 SQ_AllFlagsCleared_SSN3(SQVM_SSN3* vm)
{
    bool ok = true;
    for (s32 i = 0; i < 5; ++i)
    {
        if (g_FlagArray_SSN3[i] & 2)
        {
            ok = false;
            break;
        }
    }
    ScriptNative::PushBool(vm, ok);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140d25730 symbol=SQ_CheckTwoInts_SSN3 status=cleaned name=Script_CheckTwoInts subsys=server_and_world
extern "C" s32 SQ_CheckTwoInts_SSN3(SQVM_SSN3* vm)
{
    SQObject_SSN3* base = vm->m_pStackBase;
    s32 b = SQGetIntArg_SSN3(&base[2]);
    s32 a = SQGetIntArg_SSN3(&base[1]);
    bool r = CheckTwoInts_SSN3(a, b);
    ScriptNative::PushBool(vm, r);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e61500 symbol=SQ_CheckVecPos_SSN3 status=cleaned name=Script_CheckVecPos subsys=server_and_world
extern "C" s32 SQ_CheckVecPos_SSN3(SQVM_SSN3* vm)
{
    bool r = CheckVecPos_SSN3(&vm->m_pStackBase[1].m_vecVal);
    ScriptNative::PushBool(vm, r);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e619b0 symbol=SQ_IsNamedItemEnabled_SSN3 status=cleaned name=Script_IsNamedItemEnabled subsys=server_and_world
extern "C" s32 SQ_IsNamedItemEnabled_SSN3(SQVM_SSN3* vm)
{
    u8* item = FindNamedItem_SSN3(vm->m_pStackBase[1].m_pStr->m_szVal);
    u32 b = 0;
    if (item)
        b = (*(u8*)(item + 4) != 0);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e6d590 symbol=SQPlayer_HasDualFlag6781_SSN3 status=cleaned name=CPlayer::Script_HasDualFlag6781 subsys=server_and_world
extern "C" s32 SQPlayer_HasDualFlag6781_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    bool b = (*(u8*)(ent + 0x67b8) != 0) && (*(u8*)(ent + 0x6781) != 0);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e6d620 symbol=SQPlayer_HasDualFlag6780_SSN3 status=cleaned name=CPlayer::Script_HasDualFlag6780 subsys=server_and_world
extern "C" s32 SQPlayer_HasDualFlag6780_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    bool b = (*(u8*)(ent + 0x67b8) != 0) && (*(u8*)(ent + 0x6780) != 0);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e6e3b0 symbol=SQPlayer_HasNamedFlag_SSN3 status=cleaned name=CPlayer::Script_HasNamedFlag subsys=server_and_world
extern "C" s32 SQPlayer_HasNamedFlag_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u64 bit = LookupBitFlag_SSN3(vm->m_pStackBase[1].m_pStr->m_szVal);
    u32 b;
    if (bit == 0)
        b = 0;
    else
        b = ((*(u64*)((u8*)rawEnt + 0x6c20) & bit) != 0);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e71c50 symbol=SQPlayer_HasFlag6efc_SSN3 status=cleaned name=CPlayer::Script_HasFlag6efc subsys=server_and_world
extern "C" s32 SQPlayer_HasFlag6efc_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    u8 b = EntCheckFlag_SSN3(ent);
    if (b)
        b = *(u8*)(ent + 0x6efc);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e71cd0 symbol=SQPlayer_NotFlag6efc_SSN3 status=cleaned name=CPlayer::Script_NotFlag6efc subsys=server_and_world
extern "C" s32 SQPlayer_NotFlag6efc_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    bool ok = EntCheckFlag_SSN3(ent);
    ScriptNative::PushBool(vm, ok ? (*(u8*)(ent + 0x6efc) == 0) : 0);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e77360 symbol=SQPlayer_IsInMoveStateRange_SSN3 status=cleaned name=CPlayer::Script_IsInMoveStateRange subsys=server_and_world
extern "C" s32 SQPlayer_IsInMoveStateRange_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    bool b = (*(u8*)(ent + 0x308) == 0xc) && ((u32)(*(s32*)(ent + 0x66a8) - 3) <= 9u);
    ScriptNative::PushBool(vm, b);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e61fe0 symbol=SQ_GetEntFromArray_SSN3 status=cleaned name=Script_GetEntFromArray subsys=server_and_world
extern "C" s32 SQ_GetEntFromArray_SSN3(SQVM_SSN3* vm)
{
    s32 idx = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    void* ent;
    if (idx < 0 || idx >= g_nEntArrayCount_SSN3)
        ent = nullptr;
    else
        ent = g_ppEntArray_SSN3[idx];
    sq_pushentity_SSN3(vm, ent);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e64f40 symbol=SQ_GetWorldEntSlot_SSN3 status=cleaned name=Script_GetWorldEntSlot subsys=server_and_world
extern "C" s32 SQ_GetWorldEntSlot_SSN3(SQVM_SSN3* vm)
{
    void** slot = g_ppWorldEntSlot_SSN3;
    void* ent = !slot ? nullptr : *slot;
    sq_pushentity_SSN3(vm, ent);
    return SQCheckError_SSN3(vm);
}

// ============================================================================
// Section D: Validated Script Natives, Property Mutators & World Commands
// ============================================================================

// @decomp va=0x140e61e10 symbol=SQ_RegisterPhaseName_SSN3 status=cleaned name=Script_RegisterPhaseName subsys=server_and_world
extern "C" s32 SQ_RegisterPhaseName_SSN3(SQVM_SSN3* vm)
{
    const char* name = vm->m_pStackBase[1].m_pStr->m_szVal;
    s32 phase = g_nScriptPhase_SSN3;
    if (phase < 1)
    {
        DevWarning_8ddb70("Can't register '%s' - Haven't called BeginRegisteringFunctions().", name);
    }
    else if (phase > 2)
    {
        DevWarning_8ddb70("Can't register '%s' - Already called BeginRegisteringFunctions(). Untyped functions are not supported for level scripts.", name);
    }
    else
    {
        s32 rc = RegisterPhaseEntry_SSN3(vm, name, 0, 0xff, 0);
        if (rc == 2)
            DevWarning_8ddb70("Couldn't register '%s' - not enough room left in buffer", name);
        else if (rc == 3)
            DevWarning_8ddb70("Client function '%s' already registered.", name);
        else if (rc == 1)
            DevWarning_8ddb70("Client function '%s' name is too long.", name);
        else
            ++g_nPhaseCount_SSN3;
    }
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140e6f4e0 symbol=SQPlayer_GetBitFlag128_SSN3 status=cleaned name=CPlayer::Script_GetBitFlag128 subsys=server_and_world
extern "C" s32 SQPlayer_GetBitFlag128_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 bit = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    if ((u32)bit > 0x7fu)
        DevWarning_8ddb70("Passive %d out of max range [0-%d)\n", bit, 0x80);
    u64 word = *(u64*)((u8*)rawEnt + 0x5ff0 + ((u64)(u32)bit >> 6) * 8);
    ScriptNative::PushBool(vm, (word & (1ull << (bit & 0x3f))) != 0);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e63f80 symbol=SQ_SetSlotVecB_SSN3 status=cleaned name=Script_SetSlotVecB subsys=server_and_world
extern "C" s32 SQ_SetSlotVecB_SSN3(SQVM_SSN3* vm)
{
    SQObject_SSN3* base = vm->m_pStackBase;
    f32 z = SQGetFloatArg_SSN3(&base[4]);
    f32 y = SQGetFloatArg_SSN3(&base[3]);
    f32 x = SQGetFloatArg_SSN3(&base[2]);
    s32 idx = SQGetIntArg_SSN3(&base[1]);
    g_SlotVecs_SSN3[idx].m_flB[0] = x;
    g_SlotVecs_SSN3[idx].m_flB[1] = y;
    g_SlotVecs_SSN3[idx].m_flB[2] = z;
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140e63ed0 symbol=SQ_SetSlotVecA_SSN3 status=cleaned name=Script_SetSlotVecA subsys=server_and_world
extern "C" s32 SQ_SetSlotVecA_SSN3(SQVM_SSN3* vm)
{
    SQObject_SSN3* base = vm->m_pStackBase;
    f32 z = SQGetFloatArg_SSN3(&base[4]);
    f32 y = SQGetFloatArg_SSN3(&base[3]);
    f32 x = SQGetFloatArg_SSN3(&base[2]);
    s32 idx = SQGetIntArg_SSN3(&base[1]);
    g_SlotVecs_SSN3[idx].m_flA[0] = x;
    g_SlotVecs_SSN3[idx].m_flA[1] = y;
    g_SlotVecs_SSN3[idx].m_flA[2] = z;
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d13090 symbol=SQEnt_GetBitMask64_SSN3 status=cleaned name=CBaseEntity::Script_GetBitMask64 subsys=server_and_world
extern "C" s32 SQEnt_GetBitMask64_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 bit = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    if ((u32)bit > 0x3fu)
        DevWarning_8ddb70("Invalid realm index %i for realm check. Should be from 0 to %d.", bit, 0x3f);
    u64 mask = *(u64*)((u8*)rawEnt + 0xae8);
    ScriptNative::PushBool(vm, (mask & (1ull << (u32)bit)) != 0);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e6c940 symbol=SQPlayer_StartVecAction_SSN3 status=cleaned name=CPlayer::Script_StartVecAction subsys=server_and_world
extern "C" s32 SQPlayer_StartVecAction_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    SQObject_SSN3* base = vm->m_pStackBase;
    u8* ent = (u8*)rawEnt;
    if (*(void**)(ent + 0x78d8) != nullptr)
    {
        DevWarning_8ddb70("Player is already recording animation");
    }
    else
    {
        *(u64*)(ent + 0x78e0) = 0;
        EntStartAction_SSN3(ent, &base[1].m_vecVal, &base[2].m_vecVal);
        if (*(void**)(ent + 0x78d8) == nullptr)
            DevWarning_8ddb70("Can't record player animations: too many animation recordings loaded\n");
    }
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d1e5c0 symbol=SQEnt_SetClampedInt167c_SSN3 status=cleaned name=CBaseEntity::Script_SetClampedInt167c subsys=server_and_world
extern "C" s32 SQEnt_SetClampedInt167c_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 val = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    if (val <= 0)
        DevWarning_8ddb70("Priority(%d) must be greater than %d. Use ClearNPCPriorityOverride() to stop overriding AI priority", val, 0);
    else if (val >= 1000)
        DevWarning_8ddb70("Priority(%d) must be less than %d", val, 1000);
    else
        *(s32*)((u8*)rawEnt + 0x167c) = val;
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140c86a50 symbol=SQ_GetItemDefSubName_SSN3 status=cleaned name=Script_GetItemDefSubName subsys=server_and_world
extern "C" s32 SQ_GetItemDefSubName_SSN3(SQVM_SSN3* vm)
{
    s32 idx = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    CItemDef_SSN3* item;
    if (idx < 1 || idx >= g_nItemDefCount_SSN3)
    {
        DevWarning_8ddb70("Invalid damage def id %d", idx);
        item = &g_pItemDefs_SSN3[0];
    }
    else
    {
        item = &g_pItemDefs_SSN3[idx];
    }
    sq_pushstring_SSN3(vm, item->m_szSubName, -1);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140d13140 symbol=SQEnt_ClearBitMask64_SSN3 status=cleaned name=CBaseEntity::Script_ClearBitMask64 subsys=server_and_world
extern "C" s32 SQEnt_ClearBitMask64_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 bit = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    if ((u32)bit > 0x40u)
        DevWarning_8ddb70("Attempted to remove entity from realm %i with index less than 0 or greater than %d.", bit, 0x3f);
    u8* ent = (u8*)rawEnt;
    EntSetBitMask_SSN3(ent, *(u64*)(ent + 0xae8) & ~(1ull << (u32)bit));
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d131e0 symbol=SQEnt_SetBitMask64_SSN3 status=cleaned name=CBaseEntity::Script_SetBitMask64 subsys=server_and_world
extern "C" s32 SQEnt_SetBitMask64_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 bit = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    if ((u32)bit > 0x40u)
        DevWarning_8ddb70("Attempted to add entity to realm %i with index less than 0 or greater than %d.", bit, 0x3f);
    u8* ent = (u8*)rawEnt;
    EntSetBitMask_SSN3(ent, *(u64*)(ent + 0xae8) | (1ull << (u32)bit));
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d18ac0 symbol=SQEnt_RestoreSolid_SSN3 status=cleaned name=CBaseEntity::Script_RestoreSolid subsys=server_and_world
extern "C" s32 SQEnt_RestoreSolid_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    if (*(u8*)(ent + 0x354) == 0 && *(u32*)(ent + 0x3b0) != 0)
    {
        CollisionSetSolid_SSN3(ent + 0x328, *(u32*)(ent + 0x3b0));
        *(u32*)(ent + 0x3b0) = 0;
        EntSetStateZero_SSN3(ent, 0);
    }
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140c869b0 symbol=SQ_GetItemDefFlag_SSN3 status=cleaned name=Script_GetItemDefFlag subsys=server_and_world
extern "C" s32 SQ_GetItemDefFlag_SSN3(SQVM_SSN3* vm)
{
    s32 idx = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    CItemDef_SSN3* item;
    if (idx < 1 || idx >= g_nItemDefCount_SSN3)
    {
        DevWarning_8ddb70("Invalid damage def id %d", idx);
        item = &g_pItemDefs_SSN3[0];
    }
    else
    {
        item = &g_pItemDefs_SSN3[idx];
    }
    ScriptNative::PushBool(vm, item->m_bFlag114);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140d25dc0 symbol=SQ_SetThreeFloatParams_SSN3 status=cleaned name=Script_SetThreeFloatParams subsys=server_and_world
extern "C" s32 SQ_SetThreeFloatParams_SSN3(SQVM_SSN3* vm)
{
    SQObject_SSN3* base = vm->m_pStackBase;
    f32 f3 = SQGetFloatArg_SSN3(&base[3]);
    f32 f2 = SQGetFloatArg_SSN3(&base[2]);
    f32 f1 = SQGetFloatArg_SSN3(&base[1]);
    g_flParam0_SSN3_14D4EBF38 = f1;
    g_flParam1_SSN3_14D4EBF3C = f2;
    g_flParam2_SSN3 = f3;
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d24690 symbol=SQEnt_GetAttachmentVec_SSN3 status=cleaned name=CBaseEntity::Script_GetAttachmentVec subsys=server_and_world
extern "C" s32 SQEnt_GetAttachmentVec_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 idx = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    const Vector* v = EntGetAttachmentVec_SSN3(rawEnt, idx, 1);
    sq_pushvector_SSN3(vm, v);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140e772d0 symbol=SQPlayer_GetMoveStateVec_SSN3 status=cleaned name=CPlayer::Script_GetMoveStateVec subsys=server_and_world
extern "C" s32 SQPlayer_GetMoveStateVec_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    const Vector* v;
    if (*(u8*)(ent + 0x308) == 0xc && (u32)(*(s32*)(ent + 0x66a8) - 3) <= 9u)
    {
        v = (const Vector*)(ent + 0x66c4);
    }
    else
    {
        DevWarning_8ddb70("GetMantlingEndPosition() called when the player is not even mantling\n");
        v = &g_vecZero_SSN3;
    }
    sq_pushvector_SSN3(vm, v);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140c86370 symbol=SQ_PrecacheResInt_SSN3 status=cleaned name=Script_PrecacheResourceInt subsys=server_and_world
extern "C" s32 SQ_PrecacheResInt_SSN3(SQVM_SSN3* vm)
{
    const char* name = vm->m_pStackBase[1].m_pStr->m_szVal;
    if (!name || name[0] == '\0')
    {
        DevWarning_8ddb70("Empty model name.\n");
    }
    else if (PrecacheResourceInt_SSN3(name) == 0)
    {
        DevWarning_8ddb70("Couldn't precache '%s'.\n", name);
    }
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140c86400 symbol=SQ_PrecacheResBool_SSN3 status=cleaned name=Script_PrecacheResourceBool subsys=server_and_world
extern "C" s32 SQ_PrecacheResBool_SSN3(SQVM_SSN3* vm)
{
    const char* name = vm->m_pStackBase[1].m_pStr->m_szVal;
    if (!name || name[0] == '\0')
    {
        DevWarning_8ddb70("Null weapon name\n");
    }
    else if (!PrecacheResourceBool_SSN3(name))
    {
        DevWarning_8ddb70("Couldn't precache '%s'.\n", name);
    }
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140e5fa70 symbol=SQ_GetTrackDuration_SSN3 status=cleaned name=Script_GetTrackDuration subsys=server_and_world
extern "C" s32 SQ_GetTrackDuration_SSN3(SQVM_SSN3* vm)
{
    CTrackData_SSN3* track = GetTrackData_SSN3(vm);
    s32 ret;
    if (!track)
    {
        DevWarning_8ddb70("Parameter must be a recorded animation");
        ret = -1;
    }
    else
    {
        s32 count = track->m_nCount;
        f32 dur = (count < 2) ? 0.0f : (track->m_pPoints[count - 1].m_flTime - track->m_pPoints[0].m_flTime);
        sq_pushfloat_SSN3(vm, dur);
        ret = 1;
    }
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError != 0)
    {
        ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140e681a0 symbol=SQEnt_SetOptionalObj_SSN3 status=cleaned name=CBaseEntity::Script_SetOptionalObj subsys=server_and_world
extern "C" s32 SQEnt_SetOptionalObj_SSN3(SQVM_SSN3* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSN3 obj = vm->m_pStackBase[1];
    EntSetOptObj_SSN3(ent, (obj.m_nType == 0x1000001u) ? nullptr : &obj);
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140c87c00 symbol=SQEnt_ApplyToHierarchy_SSN3 status=cleaned name=CBaseEntity::Script_ApplyToHierarchy subsys=server_and_world
extern "C" s32 SQEnt_ApplyToHierarchy_SSN3(SQVM_SSN3* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    EntApplyOp_SSN3(ent);
    void* a = EntGetChildA_SSN3(ent);
    if (a)
        EntApplyOp_SSN3(a);
    void* b = EntGetChildB_SSN3(ent);
    if (b)
        EntApplyOp_SSN3(b);
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d17750 symbol=SQEnt_SetMode0To2_SSN3 status=cleaned name=CBaseEntity::Script_SetMode0To2 subsys=server_and_world
extern "C" s32 SQEnt_SetMode0To2_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 mode = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    if ((u32)mode <= 2u)
        EntSetModeInt_SSN3_140B60A40(rawEnt, mode);
    else
        DevWarning_8ddb70("SetTakeDamageType(): Invalid take damage type '%d'");
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d199a0 symbol=SQEnt_GetScriptId64_SSN3 status=cleaned name=CBaseEntity::Script_GetScriptId64 subsys=server_and_world
extern "C" s32 SQEnt_GetScriptId64_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    EntRefreshScript_SSN3(ent);
    u64 id = *(u64*)(ent + 0x5f0);
    SQPushUInt64_SSN3(vm, (id != ~0ull) ? id : 0ull);
    return SQCheckError_SSN3(vm);
}

// @decomp va=0x140d1df30 symbol=SQEnt_CallNonNegIndex_SSN3 status=cleaned name=CBaseEntity::Script_CallNonNegIndex subsys=server_and_world
extern "C" s32 SQEnt_CallNonNegIndex_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 idx = SQGetIntArg_SSN3(&vm->m_pStackBase[1]);
    if (idx < 0)
        DevWarning_8ddb70("Energy must be positive to take energy. Tried to take %i energy\n");
    else
        EntDB3_SubAmmoAndStamp(rawEnt, idx);
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d13280 symbol=SQEnt_SetSubFlag99_SSN3 status=cleaned name=CBaseEntity::Script_SetSubFlag99 subsys=server_and_world
extern "C" s32 SQEnt_SetSubFlag99_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* sub = *(u8**)((u8*)rawEnt + 0x3b8);
    if (sub)
        *(u8*)(sub + 0x99) = (vm->m_pStackBase[1].m_nInt != 0);
    else
        DevWarning_8ddb70("Entity has no physics object.");
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d25d40 symbol=SQ_SetTwoFloatsDirect_SSN3 status=cleaned name=Script_SetTwoFloatsDirect subsys=server_and_world
extern "C" s32 SQ_SetTwoFloatsDirect_SSN3(SQVM_SSN3* vm)
{
    SQObject_SSN3* base = vm->m_pStackBase;
    f32 f2 = SQGetFloatArg_SSN3(&base[2]);
    f32 f1 = SQGetFloatArg_SSN3(&base[1]);
    g_flParam0_SSN3_14D4EBF44 = f1;
    g_flParam1_SSN3_14D4EBF48 = f2;
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d1e540 symbol=SQEnt_ClearInt167c_SSN3 status=cleaned name=CBaseEntity::Script_ClearInt167c subsys=server_and_world
extern "C" s32 SQEnt_ClearInt167c_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    s32 ret = -1;
    *(s32*)((u8*)rawEnt + 0x167c) = ret;
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        ret = 0;
    else
        ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
    return ret;
}

// @decomp va=0x140d13740 symbol=SQEnt_ClearStateEC_SSN3 status=cleaned name=CBaseEntity::Script_ClearStateEC subsys=server_and_world
extern "C" s32 SQEnt_ClearStateEC_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    if (*(s32*)(ent + 0xec) != 0)
    {
        *(s32*)(ent + 0xec) = 0;
        EntClearState_SSN3(ent);
    }
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140e63920 symbol=SQ_EndActiveSession_SSN3 status=cleaned name=Script_EndActiveSession subsys=server_and_world
extern "C" s32 SQ_EndActiveSession_SSN3(SQVM_SSN3* vm)
{
    if (!g_bActiveFlag_SSN3)
    {
        DevWarning_8ddb70("Sorting spawn points without SpawnPoints_InitRatings");
    }
    else
    {
        g_bActiveFlag_SSN3 = 0;
        g_bSubFlag_SSN3 = 0;
        g_nActiveHandle_SSN3 = 0;
    }
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140e5dc30 symbol=SQ_LookupNamedObj_SSN3 status=cleaned name=Script_LookupNamedObj subsys=server_and_world
extern "C" s32 SQ_LookupNamedObj_SSN3(SQVM_SSN3* vm)
{
    SQString_SSN3* s = vm->m_pStackBase[2].m_pStr;
    s32 ret;
    if (!LookupNamedObject_SSN3(vm, s->m_szVal))
    {
        DevWarning_8ddb70("Couldn't create template with name '%s'.", s->m_szVal);
        ret = 0;
    }
    else
    {
        ret = 1;
    }
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError != 0)
    {
        ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140c83a90 symbol=SQ_StartPerfTimer_SSN3 status=cleaned name=Script_StartPerfTimer subsys=server_and_world
extern "C" s32 SQ_StartPerfTimer_SSN3(SQVM_SSN3* vm)
{
    if (g_bTimerStarted_SSN3)
    {
        DevWarning_8ddb70("Timer already started.");
    }
    else
    {
        u64 t = __rdtsc();
        g_bTimerStarted_SSN3 = 1;
        g_nTimerStartTsc_SSN3 = t;
    }
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140e61f70 symbol=SQ_BeginPhase0To1_SSN3 status=cleaned name=Script_BeginPhase0To1 subsys=server_and_world
extern "C" s32 SQ_BeginPhase0To1_SSN3(SQVM_SSN3* vm)
{
    if (g_nScriptPhase_SSN3 != 0)
    {
        DevWarning_8ddb70("Already called this function.");
    }
    else
    {
        g_nPhaseCount_SSN3 = 0;
        g_nScriptPhase_SSN3 = 1;
    }
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d1fab0 symbol=SQEnt_ZeroThreeDwords1638_SSN3 status=cleaned name=CBaseEntity::Script_ZeroThreeDwords1638 subsys=server_and_world
extern "C" s32 SQEnt_ZeroThreeDwords1638_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    *(u64*)(ent + 0x163c) = 0;
    *(u32*)(ent + 0x1638) = 0;
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d1e4e0 symbol=SQEnt_ZeroInt167c_SSN3 status=cleaned name=CBaseEntity::Script_ZeroInt167c subsys=server_and_world
extern "C" s32 SQEnt_ZeroInt167c_SSN3(SQVM_SSN3* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    *(u32*)((u8*)rawEnt + 0x167c) = 0;
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140d10c40 symbol=SQ_DispatchVarArgs7_SSN3 status=cleaned name=Script_DispatchVarArgs7 subsys=server_and_world
extern "C" s32 SQ_DispatchVarArgs7_SSN3(SQVM_SSN3* vm)
{
    s32 ret;
    if (vm->m_nTopIdx - vm->m_nStackBaseIdx != 7)
    {
        DevWarning_8ddb70("Invalid number or parameters for AI_CreateDangerousArea");
        ret = -1;
    }
    else
    {
        ret = DispatchVarArgs_SSN3(vm, false);
    }
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError != 0)
    {
        ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140d10ca0 symbol=SQ_DispatchVarArgs8_SSN3 status=cleaned name=Script_DispatchVarArgs8 subsys=server_and_world
extern "C" s32 SQ_DispatchVarArgs8_SSN3(SQVM_SSN3* vm)
{
    s32 ret;
    if (vm->m_nTopIdx - vm->m_nStackBaseIdx != 8)
    {
        DevWarning_8ddb70("Invalid number or parameters for AI_CreateDangerousArea_Static");
        ret = -1;
    }
    else
    {
        ret = DispatchVarArgs_SSN3(vm, true);
    }
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError != 0)
    {
        ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140d25fc0 symbol=SQ_SetGlobalFloatA_SSN3 status=cleaned name=Script_SetGlobalFloatA subsys=server_and_world
extern "C" s32 SQ_SetGlobalFloatA_SSN3(SQVM_SSN3* vm)
{
    SQObject_SSN3* stack = vm->m_pStackBase;
    f32 v;
    if (stack[1].m_nType == 0x5000004)
        v = stack[1].m_flFloat;
    else
        v = (f32)stack[1].m_nInt;
    g_flParam0_SSN3_14D4EBF28 = v;
    return SQCheckErrorVoid_SSN3(vm);
}

// @decomp va=0x140e63e70 symbol=SQ_SetGlobalFloatB_SSN3 status=cleaned name=Script_SetGlobalFloatB subsys=server_and_world
extern "C" s32 SQ_SetGlobalFloatB_SSN3(SQVM_SSN3* vm)
{
    SQObject_SSN3* stack = vm->m_pStackBase;
    f32 v;
    if (stack[1].m_nType == 0x5000004)
        v = stack[1].m_flFloat;
    else
        v = (f32)stack[1].m_nInt;
    SQSharedState_SSN3* shared = vm->m_pShared;
    g_flParam1_SSN3_14D4ECEF4 = v;
    if (shared->m_bHasError == 0)
        return 0;
    ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x140dd7e60 symbol=CPlayer_PushStringHistoryArray_SSN3 status=cleaned name=CPlayer::PushStringHistoryArray subsys=server_and_world
extern "C" s32 CPlayer_PushStringHistoryArray_SSN3(u8* self, SQVM_SSN3* vm)
{
    sq_newarray_SSN3(vm, 0);
    u64 i = 0;
    if (*(u64*)(self + 0x7208) > 0)
    {
        const char* p = (const char*)(self + 0x6fc8);
        do
        {
            sq_pushstring_SSN3(vm, p, -1);
            sq_arrayappend_SSN3(vm, -2);
            ++i;
            p += 0x40;
        } while (i < *(u64*)(self + 0x7208));
    }
    return 1;
}
