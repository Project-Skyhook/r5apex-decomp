// Wave 8 - Side A particles: entity helpers, client lookup, and CUtlVector growth
#include "decomp_types.h"
#include <intrin.h>
#include <stdlib.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------
struct CEntInfoGN4
{
    void* m_pEntity;
    u32 m_nSerial;
    u32 m_pad0C;
    void* m_pPrev;
    void* m_pNext;
    u8 m_pad20[0x10];
};

struct CBaseHandleGN4
{
    u32 m_nValue;
    inline void* Get() const
    {
        extern CEntInfoGN4 g_EntListGN4[];
        if (m_nValue == 0xFFFFFFFFu)
            return nullptr;
        CEntInfoGN4* pInfo = &g_EntListGN4[m_nValue & 0xFFFFu];
        if (pInfo->m_nSerial != (m_nValue >> 16))
            return nullptr;
        return pInfo->m_pEntity;
    }
};

struct CEntTableEntryGN4
{
    u8 m_pad00[0x10];
    u32 m_hEnt;
    u8 m_pad14[0x04];
};

struct CStringPoolEntryGN4
{
    u16 m_nId;
};

struct CSlotOwnerGN4
{
    u8 m_pad00[0x08];
    void* m_pData;
    u8 m_pad10[0xC0];
    void** m_ppItems;
    s32 m_nCount;
};

struct CSlotWrapGN4
{
    CSlotOwnerGN4* m_pOwner;
};

struct SQObjGN4
{
    u32 m_nType;
    u32 m_pad04;
    void* m_pObj;
};

struct SQStringObjGN4
{
    u8 m_pad00[0x08];
    s32 m_nRefCount;
    u8 m_pad0C[0x34];
    char m_szText[1];
};

struct SQSharedGN4
{
    u8 m_pad00[0x4388];
    void (*m_pfnPrint)(void* pVM, const char* pszFmt, const char* pszArg);
};

struct SQVMGN4
{
    u8 m_pad00[0x58];
    SQObjGN4* m_pStackBase;
    SQSharedGN4* m_pShared;
    u8 m_pad68[0x10];
    s32 m_nTop;
    u8 m_pad7C[0x0C];
    SQObjGN4* m_pStack;
};

struct CBitEntGN4
{
    u8 m_pad00[0xAE8];
    u64 m_uMask;
};

struct CSubEntGN4
{
    u8 m_pad00[0x6EF8];
    CBaseHandleGN4 m_hTarget;
    u8 m_bFlag;
};

struct CFourSlotEntGN4
{
    u8 m_pad00[0x6F70];
    u32 m_hSlots[4];
};

struct CEntHandleListGN4
{
    void* m_pHead;
    u8 m_pad08[0x04];
    s32 m_nCount;
};

struct CPlayerEntGN4
{
    u8 m_pad00[0x6300];
    s32 m_nState;
    u8 m_pad6304[0x11A0];
    u16 m_nTag;
    u8 m_bHasTag;
};

struct CServerGlobalsGN4
{
    u8 m_pad00[0x34];
    s32 m_nMaxClients;
    u8 m_pad38[0x04];
    s32 m_nGameMode;
    u8 m_pad40[0x38];
    u8* m_pClientArray;
};

struct CConCmdArgsGN4
{
    u8 m_pad00[0x04];
    s32 m_nArgc;
    u8 m_pad08[0x410];
    const char* m_pszArg1;
};

struct CTeamEntGN4
{
    u8 m_pad00[0x310];
    u32 m_hParent;
    u8 m_pad314[0x90];
    s32 m_nFilterMode;
    u32 m_nFilterMask;
    u8 m_pad3AC[0xED];
    u8 m_bNoCollide;
    u8 m_pad49A[0xFA];
    s32 m_nTeam;
    u8 m_pad598[0x550];
    u64 m_uBitMask;
    u8 m_padAF0[0x1F8];
    void* m_pParentLink;
    u8 m_padCF0[0x4E50];
    s32 m_nTypeIdx;
};

struct CTypeInfoGN4
{
    u8 m_pad00[0x10DC];
    s32 m_nKind;
};

struct CTypeInfoSmallGN4
{
    u8 m_pad00[0x51];
    u8 m_bIgnore;
};

struct CModelWrapGN4
{
    u8 m_pad00[0x08];
    u8* m_pSub;
};

struct CConVarPtrGN4
{
    u8 m_pad00[0x6C];
    s32 m_nValue;
};

struct CUtlVecSlotGN4
{
    void** m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
};

struct IMemAllocGN4
{
    u8 m_pad00[0x08];
    void* (*m_pfnAlloc)(IMemAllocGN4*, size_t);
    u8 m_pad10[0x08];
    void* (*m_pfnRealloc)(IMemAllocGN4*, void*, size_t);
};

struct CNetMsgEntryGN4
{
    void* m_pObj;
    u8 m_pad08[0x28];
};

extern "C" {
    extern void SlotOwner_UpdateGN4(CSlotOwnerGN4* pOwner);
    extern s32 SlotOwner_CheckGN4(void* pTls, s32 a2, void* pCb, void** ppItems, u64 nCount, s32 a6, s32 nTlsVal);
    extern void SlotItem_TouchGN4(void* pItem);
    extern void* g_pGlobalsGN4;
    extern u8 g_SlotTlsTableGN4[];
    extern void SlotCbGN4();
    extern u8 g_bNetInitGN4;
    extern const char* g_pszNetErrArgGN4;
    extern const char g_szNetErrFmtGN4[];
    extern void WarningGN4(const char* pszFmt, ...);
    extern void CNetName_InitGN4(void* pOut, const char* pszName, void* pOut2);
    extern const char g_szLookupKeyGN4[];
    extern u16 CNetTable_FindGN4(void* pCtx, CStringPoolEntryGN4* pKey);
    extern CEntTableEntryGN4* g_pEntTableGN4;
    extern void SQ_CheckStackGN4(SQVMGN4* pVM, s32 nIdx);
    extern void SQ_ToStringGN4(SQVMGN4* pVM, SQObjGN4* pSrc, SQObjGN4* pDst);
    extern void SQ_ErrorGN4(SQVMGN4* pVM, const char* pszFmt, const char* pszArg, const char* pszStr);
    extern void SQ_PushBoolGN4(SQVMGN4* pVM, s32 bVal);
    extern const char g_szSQFmtGN4[];
    extern const char g_szSQCtxGN4[];
    extern const char g_szPrintFmtGN4[];
    extern void* SQ_UnwrapEntityGN4(void* pCtx, SQObjGN4* pObj, void* pTypeInfo);
    extern u8 g_EntTypeInfoGN4[];
    extern bool SubEnt_CheckAGN4(CSubEntGN4* pEnt);
    extern bool SubEnt_CheckBGN4(CSubEntGN4* pEnt);
    extern const char g_szSubErrAGN4[];
    extern const char g_szSubErrBGN4[];
    extern CServerGlobalsGN4* g_pServerGlobalsGN4;
    extern s32 g_nCurPlayerSlotGN4;
    extern void* g_pScriptCtxGN4;
    extern void* Ent_GetScriptObjGN4(void* pEnt);
    extern void Script_CallEventGN4(void* pCtx, void* pGlobal, void* pScriptEnt, s32 a4, s32 a5, s32 a6, s32 a7);
    extern void* g_pScriptVMGN4;
    extern void Script_InitListGN4(void* pVM, CEntHandleListGN4* pList, u8 bFlag);
    extern void Script_PushListGN4(void* pVM, void* pHead, SQObjGN4* pItem);
    extern void* g_pGlobalEventGN4;
    extern void* Script_AllocStringGN4(void* pVM, u8* pKey, void* pOut, u32 nFlags);
    extern void Script_InvokeEventGN4(void* pVM, void* pEvt, SQObjGN4* pArgs, s32 nArgs, s32 a5, s32 a6);
    extern void Script_FreeStringGN4(void* pVM, void* pStr);
    extern u8 g_EventKeyGN4[];
    extern void Player_ResetItemGN4(CPlayerEntGN4* pPlayer);
    extern void Player_EquipItemGN4(CPlayerEntGN4* pPlayer, void* pItem);
    extern void Player_FinishEquipGN4(CPlayerEntGN4* pPlayer);
    extern CNetMsgEntryGN4 g_NetMsgTableGN4[];
    extern const char g_szEmptyGN4[];
    extern const char g_szTypeAGN4[];
    extern const char g_szTypeBGN4[];
    extern const char g_szTypeCGN4[];
    extern const char g_szTypeDGN4[];
    extern const char g_szTypeWarnGN4[];
    extern CConVarPtrGN4* g_pCvarAGN4;
    extern CConVarPtrGN4* g_pCvarBGN4;
    extern CConVarPtrGN4* g_pCvarCGN4;
    extern CConVarPtrGN4* g_pCvarDGN4;
    extern u8* g_pTypeInfoTableGN4;
    extern CModelWrapGN4* Ent_GetModelWrapGN4(CTeamEntGN4* pEnt);
    extern bool Ent_CheckModelGN4(CTeamEntGN4* pEnt, CModelWrapGN4* pWrap);
    extern bool Team_AreAlliesGN4(s32 nTeamA, s32 nTeamB);
    extern CUtlVecSlotGN4* g_pVecPoolGN4;
    extern IMemAllocGN4* g_pMemAllocGN4;
    extern IMemAllocGN4* CreateMemAllocGN4();
    extern volatile long g_nPoolLockGN4;
    extern u32 g_nPoolOwnerGN4;
    extern u8 g_StringPoolGN4[];
    extern __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
    extern void PoolLock_SlowGN4(volatile long* pLock);
    extern void StringPool_AddGN4(u8* pPool, u16* pOut, const char* pszStr);
    extern void StringPool_SetDefaultGN4(u16* pOut, const char* pszStr);
}

// ---------------------------------------------------------------------------
// 0x140f61c40 (165B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b598f0 (176B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b1e400 (187B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b623c0 (101B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bf3b40 (126B)
// ---------------------------------------------------------------------------
// @decomp va=0x140bf3b40 symbol=SubEnt_GetTargetGN4 status=cleaned name=SubEnt_GetTargetGN4 subsys=particles
extern "C" void* SubEnt_GetTargetGN4(CSubEntGN4* pEnt)
{
    if (!SubEnt_CheckAGN4(pEnt) && !SubEnt_CheckBGN4(pEnt))
    {
        WarningGN4(g_szSubErrAGN4);
        return nullptr;
    }
    if (pEnt->m_bFlag)
    {
        WarningGN4(g_szSubErrBGN4);
        return nullptr;
    }
    return pEnt->m_hTarget.Get();
}

// ---------------------------------------------------------------------------
// 0x140b712b0 (181B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bf6640 (182B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bb4bc0 (193B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bacc50 (203B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bb5590 (205B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b48a90 (226B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b3d6e0 (241B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b1a9f0 (320B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bf7580 (320B)
// ---------------------------------------------------------------------------
