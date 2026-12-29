// Server sq get player array of team and sq get player array of team alive.
#include "tier0/platform.h"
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

extern "C" CGlobalVars_SSN3* g_pGlobals_SSN3;
extern "C" void SQScript_ReportError_SSN3(void* handler, SQVM_SSN3* vm);
extern "C" void sq_newarray_SSN3(SQVM_SSN3* vm, s32 size);
extern "C" void sq_pushobject_SSN3(SQVM_SSN3* vm, SQObject_SSN3 obj);
extern "C" void sq_arrayappend_SSN3(SQVM_SSN3* vm, s32 idx);
extern "C" SQObject_SSN3* CBaseEntity_GetScriptInstance_SSN3(void* ent);

static __forceinline s32 SQCheckError_SSN3(SQVM_SSN3* vm)
{
    SQSharedState_SSN3* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return 1;
    SQScript_ReportError_SSN3(shared->m_pErrorHandler, vm);
    return -1;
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

static __forceinline void AppendEntityToSQArray_SSN3(SQVM_SSN3* vm, u8* ent)
{
    SQObject_SSN3* obj = CBaseEntity_GetScriptInstance_SSN3(ent);
    if (obj)
    {
        sq_pushobject_SSN3(vm, *obj);
        sq_arrayappend_SSN3(vm, -2);
    }
}


static FORCEINLINE bool MatchTeam(u32 team, u32 playerTeam)
{
    if (team == 0xffffffffu)
        return true;
    return team == 0xfffffffeu ? playerTeam != 1 : team == playerTeam;
}

// @decomp va=0x140c7ebf0 symbol=SQ_GetPlayerArrayOfTeam_SSN3 status=cleaned name=SQ_GetPlayerArrayOfTeam_SSN3 subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayOfTeam_SSN3(SQVM_SSN3* vm)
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
            if (p && *(s32*)(p + 0x6300) != 2 && MatchTeam(team, *(s32*)(p + 0x594)) && *(u8*)(p + 0x6e39) != 0)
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

// @decomp va=0x140c7ef60 symbol=SQ_GetPlayerArrayOfTeamAlive_SSN3 status=cleaned name=SQ_GetPlayerArrayOfTeamAlive_SSN3 subsys=server_and_world
extern "C" s32 SQ_GetPlayerArrayOfTeamAlive_SSN3(SQVM_SSN3* vm)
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
            if (p && *(s32*)(p + 0x6300) != 2 && MatchTeam(team, *(s32*)(p + 0x594)) && *(u8*)(p + 0x6e39) != 0 && *(u8*)(p + 0x499) == 0)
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
