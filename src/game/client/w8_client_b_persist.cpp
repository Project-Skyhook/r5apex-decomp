#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client persistence enum & player stats query helpers
// ---------------------------------------------------------------------------

struct P_ConVarInt
{
    u8 pad_00[0x6c];
    int m_nValue; // +0x6c
};

struct P_GlobalVars
{
    u8 pad_00[0x3c];
    int m_nMaxClients; // +0x3c
};

struct P_ServerInfo
{
    u8 pad_00[0x34];
    int m_nCount; // +0x34
};

extern P_ConVarInt* g_pPDisallowSP;
extern P_GlobalVars* g_pPGlobalVars;
extern void* g_pPEngineClient;
extern u32 g_POffset_PlayerFloat;
extern u8* g_pPEntityTable;

extern "C" P_ServerInfo* P_GetServerInfo(void);
extern "C" void P_Warning(const char* fmt, ...);
extern "C" void P_Error(const char* fmt, ...);

static __forceinline bool P_IsDisallowedOnSP()
{
    return (g_pPDisallowSP->m_nValue != 0 && g_pPGlobalVars->m_nMaxClients == 3 && P_GetServerInfo()->m_nCount > 0);
}

static __forceinline bool P_IsPersistenceLoaded()
{
    typedef bool (__fastcall* FnA88)(void*);
    return (*(FnA88*)(*(u8**)g_pPEngineClient + 0xa88))(g_pPEngineClient);
}

// @decomp va=0x1408d4260 symbol=Persist_GetEnumSize status=cleaned name=Persist_GetEnumSize subsys=client_entities
extern "C" DECOMP_NOINLINE int Persist_GetEnumSize(const char* pEnumName)
{
    if (P_IsDisallowedOnSP())
    {
        P_Warning("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!P_IsPersistenceLoaded())
    {
        P_Warning("Persistence datadef is not loaded.\n");
        return -1;
    }
    int outVal;
    typedef bool (__fastcall* FnA90)(void*, const char*, int*);
    if (!(*(FnA90*)(*(u8**)g_pPEngineClient + 0xa90))(g_pPEngineClient, pEnumName, &outVal))
    {
        P_Warning("Unknown persistent enum \"%s\".\n", pEnumName);
        return -1;
    }
    return outVal;
}

// @decomp va=0x1408d4310 symbol=Persist_GetEnumIndex status=cleaned name=Persist_GetEnumIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int Persist_GetEnumIndex(const char* pEnumName, const char* pItemName)
{
    if (P_IsDisallowedOnSP())
    {
        P_Warning("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!P_IsPersistenceLoaded())
    {
        P_Warning("Persistence datadef is not loaded.\n");
        return -1;
    }
    int outVal;
    typedef bool (__fastcall* FnA98)(void*, const char*, const char*, int*);
    if (!(*(FnA98*)(*(u8**)g_pPEngineClient + 0xa98))(g_pPEngineClient, pEnumName, pItemName, &outVal))
    {
        P_Warning("Invalid enum or item name.\n");
        return -1;
    }
    return outVal;
}

// @decomp va=0x1408d43e0 symbol=Persist_GetEnumName status=cleaned name=Persist_GetEnumName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Persist_GetEnumName(const char* pEnumName, int index)
{
    if (P_IsDisallowedOnSP())
    {
        P_Warning("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return nullptr;
    }
    if (!P_IsPersistenceLoaded())
    {
        P_Warning("Persistence datadef is not loaded.\n");
        return "";
    }
    const char* outStr;
    typedef bool (__fastcall* FnAA0)(void*, const char*, int, const char**);
    if (!(*(FnAA0*)(*(u8**)g_pPEngineClient + 0xaa0))(g_pPEngineClient, pEnumName, index, &outStr))
    {
        P_Warning("Invalid enum or item index.\n");
        return "";
    }
    return outStr;
}

// @decomp va=0x1408d44b0 symbol=Persist_IsValidEnumName status=cleaned name=Persist_IsValidEnumName subsys=client_entities
extern "C" DECOMP_NOINLINE bool Persist_IsValidEnumName(const char* pEnumName, const char* pItemName)
{
    if (P_IsDisallowedOnSP())
    {
        P_Warning("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return false;
    }
    if (!P_IsPersistenceLoaded())
    {
        P_Warning("Persistence datadef is not loaded.\n");
        return true;
    }
    bool outVal;
    typedef bool (__fastcall* FnAB0)(void*, const char*, const char*, bool*);
    if (!(*(FnAB0*)(*(u8**)g_pPEngineClient + 0xab0))(g_pPEngineClient, pEnumName, pItemName, &outVal))
    {
        P_Warning("Unknown persistent enum \"%s\".\n", pEnumName);
        return true;
    }
    return outVal;
}

// @decomp va=0x1408d4580 symbol=Persist_GetItemPathCount status=cleaned name=Persist_GetItemPathCount subsys=client_entities
extern "C" DECOMP_NOINLINE int Persist_GetItemPathCount(const char* pPath)
{
    if (P_IsDisallowedOnSP())
    {
        P_Warning("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!P_IsPersistenceLoaded())
    {
        P_Warning("Persistence datadef is not loaded.\n");
        return -1;
    }
    int outVal;
    typedef bool (__fastcall* FnAA8)(void*, const char*, int*);
    if (!(*(FnAA8*)(*(u8**)g_pPEngineClient + 0xaa8))(g_pPEngineClient, pPath, &outVal))
    {
        P_Warning("Invalid item path: \"%s\".\n", pPath);
        return -1;
    }
    return outVal;
}

static __forceinline bool P_ReadPersistInt(int playerIdx, const char* pName, const char* pMissingErr, const char* pTypeErr, int* pOut)
{
    typedef bool (__fastcall* HasDataFn)(void*, int);
    typedef bool (__fastcall* FindVarFn)(void*, int, const char*, void**);
    typedef int (__fastcall* GetTypeFn)(void*, int, void*);
    typedef int (__fastcall* GetIntFn)(void*, int, void*);

    if (!(*(HasDataFn*)(*(u8**)g_pPEngineClient + 0xac8))(g_pPEngineClient, playerIdx))
        return false;

    void* pHandle;
    if (!(*(FindVarFn*)(*(u8**)g_pPEngineClient + 0xad0))(g_pPEngineClient, playerIdx, pName, &pHandle))
    {
        P_Error(pMissingErr);
        return false;
    }

    if ((*(GetTypeFn*)(*(u8**)g_pPEngineClient + 0xad8))(g_pPEngineClient, playerIdx, pHandle) != 1)
    {
        P_Error(pTypeErr);
        return false;
    }

    int val = (*(GetIntFn*)(*(u8**)g_pPEngineClient + 0xae8))(g_pPEngineClient, playerIdx, pHandle);
    *pOut = (val < 0) ? 0 : val;
    return true;
}

// @decomp va=0x1408ce3c0 symbol=Persist_GetPlayerXP status=cleaned name=Persist_GetPlayerXP subsys=client_entities
extern "C" DECOMP_NOINLINE bool Persist_GetPlayerXP(int playerIdx, int* pOutXP)
{
    typedef bool (__fastcall* HasDataFn)(void*, int);
    typedef bool (__fastcall* FindVarFn)(void*, int, const char*, void**);
    typedef int (__fastcall* GetTypeFn)(void*, int, void*);
    typedef int (__fastcall* GetIntFn)(void*, int, void*);

    void* pEng = g_pPEngineClient;
    *pOutXP = 0;
    if (!(*(HasDataFn*)(*(u8**)pEng + 0xac8))(pEng, playerIdx))
        return false;

    void* pHandle;
    if (!(*(FindVarFn*)(*(u8**)g_pPEngineClient + 0xad0))(g_pPEngineClient, playerIdx, "xp", &pHandle))
    {
        P_Error("Couldn't find persistent var \"xp\"\n");
        return false;
    }

    if ((*(GetTypeFn*)(*(u8**)g_pPEngineClient + 0xad8))(g_pPEngineClient, playerIdx, pHandle) != 1)
    {
        P_Error("Persistent var \"xp\" is not an int\n");
        return false;
    }

    int val = (*(GetIntFn*)(*(u8**)g_pPEngineClient + 0xae8))(g_pPEngineClient, playerIdx, pHandle);
    if (val < 0)
        val = 0;
    *pOutXP = val;
    return true;
}

static __forceinline int P_ReadLocalPersistInt(int playerIdx, const char* pName, const char* pMissingErr, const char* pTypeErr)
{
    typedef bool (__fastcall* HasDataFn)(void*, int);
    typedef bool (__fastcall* FindVarFn)(void*, int, const char*, void**);
    typedef int (__fastcall* GetTypeFn)(void*, int, void*);
    typedef int (__fastcall* GetIntFn)(void*, int, void*);

    if (!(*(HasDataFn*)(*(u8**)g_pPEngineClient + 0xac8))(g_pPEngineClient, playerIdx))
        return 0;

    void* pHandle;
    if (!(*(FindVarFn*)(*(u8**)g_pPEngineClient + 0xad0))(g_pPEngineClient, playerIdx, pName, &pHandle))
    {
        P_Error(pMissingErr);
        return 0;
    }

    if ((*(GetTypeFn*)(*(u8**)g_pPEngineClient + 0xad8))(g_pPEngineClient, playerIdx, pHandle) != 1)
    {
        P_Error(pTypeErr);
        return 0;
    }

    int val = (*(GetIntFn*)(*(u8**)g_pPEngineClient + 0xae8))(g_pPEngineClient, playerIdx, pHandle);
    return (val < 0) ? 0 : val;
}



// @decomp va=0x1408d4cf0 symbol=Client_EntityHasPositiveFloatField status=cleaned name=Client_EntityHasPositiveFloatField subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_EntityHasPositiveFloatField(u8* pEnt)
{
    typedef bool (__fastcall* BoolFn)(void*);
    typedef u8* (__fastcall* PtrFn)(void*);

    if ((*(BoolFn*)(*(u8**)pEnt + 0x4b8))(pEnt))
    {
        u8* pOwner = (*(PtrFn*)(*(u8**)pEnt + 0x550))(pEnt);
        u8* pData = *(u8**)(pOwner + 0x2240);
        return *(float*)(pData + g_POffset_PlayerFloat) > 0.0f;
    }
    if ((*(BoolFn*)(*(u8**)pEnt + 0x598))(pEnt))
    {
        u8* pSub = (*(BoolFn*)(*(u8**)pEnt + 0x598))(pEnt) ? pEnt : nullptr;
        int idx = *(int*)(pSub + 0x1a34);
        return *(float*)(g_pPEntityTable + (s64)idx * 0x1ac8 + 0x182c) > 0.0f;
    }
    return false;
}
