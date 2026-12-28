#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client input, playlist query, and netvar accessor helpers
// ---------------------------------------------------------------------------

struct DDB_VObj
{
    void* vtbl;
};

struct DDB_ConVar
{
    u8 pad_00[0x6c];
    int m_nValue; // +0x6c
};

extern DDB_VObj* g_pDDBEngine;
extern DDB_VObj* g_pDDBInputSys;
extern DDB_VObj* g_pDDBKeySystem;
extern DDB_VObj* g_pDDBUI;
extern DDB_ConVar* g_pDDBConVar1;
extern DDB_ConVar* g_pDDBConVar2;

extern "C" void DDB_Warning(const char* fmt, ...);
extern "C" void DDB_Strncpy(char* dst, const char* src, int maxLen);
extern "C" __declspec(dllimport) int DDB_GetCurThreadSlot(void);

extern int g_nDDBMainThread;
extern void* g_DDBTLSTable[2][512];
extern void* g_pDDBVM_A;
extern void* g_pDDBVM_B;
extern void* g_pDDBVM_Sentinel;

extern u8 g_DDBButtonRemap[0x8b];
extern float g_DDBAxisRemap[6];

struct DDB_ButtonInfo
{
    int m_nButtonCode;
    int m_pad[8];
};

extern DDB_ButtonInfo g_DDBButtonTable[0x8b];
extern DDB_ButtonInfo g_DDBAxisTable[6];
extern char g_szDDBLoadscreen[0x80];
extern const char g_szDDBEmpty[];

struct DDB_NetVarDesc
{
    u64 m_pad00;        // +0x00
    int m_nTableIdx;    // +0x08
    int m_nType;        // +0x0c
    int m_nOffset;      // +0x10
    u8  m_pad14[0x24];  // sizeof = 0x38
};

struct DDB_NetVarData
{
    u8  m_pad00[0x38];
    u16 m_shorts[0x20]; // +0x38
    int m_ints[0x65];   // +0x78 (sizeof = 0x20c)
};

extern DDB_NetVarDesc g_DDBNetVarDescs[];
extern DDB_NetVarData g_DDBNetVarData[];



static __forceinline bool DDB_StartsWithCI(const char* s, const char* prefix)
{
    for (size_t i = 0; prefix[i]; ++i)
    {
        u8 a = (u8)s[i];
        u8 b = (u8)prefix[i];
        if (a != b)
        {
            u8 d = a ^ b;
            if (d != 0x20 || (a | d) > 'z')
                return false;
        }
    }
    return true;
}


static __forceinline bool DDB_IsConnectedToServer(void)
{
    typedef bool (__fastcall* BoolFn)(DDB_VObj*);
    if ((*(BoolFn*)((u8*)g_pDDBEngine->vtbl + 0x628))(g_pDDBEngine))
        return true;
    int slot = (DDB_GetCurThreadSlot() != g_nDDBMainThread) ? 1 : 0;
    s64 idx = ((int*)g_DDBTLSTable)[slot];
    if (idx != 0)
    {
        void* pVM = g_DDBTLSTable[slot][idx];
        if (pVM)
            return pVM != g_pDDBVM_Sentinel;
    }
    return ((slot == 0) ? g_pDDBVM_A : g_pDDBVM_B) != g_pDDBVM_Sentinel;
}






// @decomp va=0x140889920 symbol=NetVar_GetInt_889920 status=cleaned name=sub_140889920 subsys=client_entities
extern "C" DECOMP_NOINLINE bool NetVar_GetInt_889920(DDB_VObj* obj, const char* name, int varIdx, int* pOut)
{
    s64 idx = varIdx;
    switch (g_DDBNetVarDescs[idx].m_nType)
    {
    case 1:
    {
        typedef u16 (__fastcall* GetShortFn)(DDB_VObj*, int);
        int val = (*(GetShortFn*)((u8*)obj->vtbl + 0x750))(obj, g_DDBNetVarDescs[idx].m_nOffset);
        *pOut = val;
        if ((u32)val >= 0x200)
            *pOut = val - 0x400;
        return true;
    }
    case 2:
    {
        typedef u16 (__fastcall* GetShortFn)(DDB_VObj*, int);
        *pOut = (*(GetShortFn*)((u8*)obj->vtbl + 0x750))(obj, g_DDBNetVarDescs[idx].m_nOffset);
        return true;
    }
    case 3:
    {
        typedef int (__fastcall* GetIntFn)(DDB_VObj*, int);
        *pOut = (*(GetIntFn*)((u8*)obj->vtbl + 0x758))(obj, g_DDBNetVarDescs[idx].m_nOffset);
        return true;
    }
    default:
        DDB_Warning("Network var \"%s\" is not an int", name);
        return false;
    }
}

// @decomp va=0x140889af0 symbol=NetVar_GetLocalInt_889AF0 status=cleaned name=sub_140889af0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool NetVar_GetLocalInt_889AF0(const char* name, int varIdx, int* pOut)
{
    s64 idx = varIdx;
    DDB_NetVarData* pData = &g_DDBNetVarData[g_DDBNetVarDescs[idx].m_nTableIdx];
    switch (g_DDBNetVarDescs[idx].m_nType)
    {
    case 1:
    {
        int val = pData->m_shorts[g_DDBNetVarDescs[idx].m_nOffset];
        *pOut = val;
        if ((u32)val >= 0x200)
            *pOut = val - 0x400;
        return true;
    }
    case 2:
        *pOut = pData->m_shorts[g_DDBNetVarDescs[idx].m_nOffset];
        return true;
    case 3:
        *pOut = pData->m_ints[g_DDBNetVarDescs[idx].m_nOffset];
        return true;
    default:
        DDB_Warning("Network var \"%s\" is not an int", name);
        return false;
    }
}
