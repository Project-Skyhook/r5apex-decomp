// Wave 6 client_entities exact matches: small helpers, script bindings, jobs, and state updates.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdarg.h>

namespace W6Sec_Small
{
struct JobChunk
{
    u8 m_pad00[0x08];
    u8* m_pBase;   // +0x08
    u32 m_nOffset; // +0x10
};

struct FloatJobNode
{
    void* m_pFn;    // +0x00
    float m_flVal;  // +0x08
    u32 m_pad0C;    // +0x0C
};

struct ByteJobNode
{
    void* m_pFn;   // +0x00
    u8 m_nFlag;    // +0x08
    u8 m_pad09[7]; // +0x09
};

struct StateJobNode
{
    void* m_pFn;   // +0x00
    u16 m_nIndex;  // +0x08
    u8 m_nValue;   // +0x0A
    u8 m_pad0B[5]; // +0x0B
};

struct SqArgValue
{
    u32 m_nType;
    u32 m_pad04;
    union
    {
        s32 m_nInt;
        float m_flVal;
    };
};

struct SqVMState
{
    u8 m_pad00[0x58];
    u8* m_pArgs; // +0x58
    u8* m_pEnv;  // +0x60
};

struct PayloadVec4
{
    u32 x, y, z, w;
};

struct AlignedPayload
{
    u8 m_pad00[0x08];
    void* m_pContext;   // +0x08
    PayloadVec4 m_vec;  // +0x10
    u32 m_nKey;         // +0x20
    u32 m_nArgE;      // +0x24
    u32 m_nRefF;      // +0x28
    u32 m_nArgG;      // +0x2C
    u32 m_nArgH;      // +0x30
    u32 m_pad34;      // +0x34
    u8 m_tail;        // +0x38
};

struct DListEntry
{
    u8 m_pad00[0x130];
    u16 m_nPrev;     // +0x130
    u16 m_nNext;     // +0x132
    u8 m_pad134[0x0C];
};

struct DListHeader
{
    DListEntry* m_pBase; // +0x00
    u16 m_nAllocCount;   // +0x08
    u8 m_pad0A[0x0E];
    u16 m_nHead;         // +0x18
    u16 m_nTail;         // +0x1A
    u16 m_pad1C;         // +0x1C
    u16 m_nCount;        // +0x1E
    u16 m_pad20;         // +0x20
    u16 m_nMaxElem;      // +0x22
};

extern "C" {
extern void* g_pMatSys_14D40B350;
extern void* g_pMatCtx_14D40B3B0;
extern void* g_pViewSys_14D40B358;
extern u8 g_bSavedRT_1422C75D9;
extern u8 g_SavedRT_1422C7620[];
extern void* g_pSavedCtx_1422C75F8;
extern int g_nSavedW_1422C7608;
extern int g_nSavedH_1422C760C;
extern u8 g_bFlag_14D4108BC;

extern int(__cdecl* g_pIsMainThread_14C1DF2F8)();
extern float g_flState_14198A014;
extern void* g_pAllocator_14D40B538;
extern s32 g_nAllocDepth_14D4138EC;

extern s32 g_nTableCountA_16447CA58;
extern u8** g_ppTableA_16447CA40;
extern s32 g_nTableCountB_16447CA28;
extern u8** g_ppTableB_16447CA10;

extern s32 g_nSoundCount_1647B4FD0;
extern u8** g_ppSoundEntries_1647B4FB8;
extern void* g_pSoundSys_14C119A68;
extern u32 g_nSoundStopState_1655B9644;

extern u32 g_nPendingMaskDisabled_164713270;
extern u32 g_nPendingMaskQueued_164713274;
extern u8 g_bPendingSingleBit_164714892;
extern u8(__cdecl* g_pQueryPendingState_14D410A20)(u16 idx);
extern void*(__cdecl* g_pAllocJobChunk_14C1DF318)(void* fn, u32 size, u32 align);
extern void(__cdecl* g_pCommitJobNode_14C1DF328)(u32 size, void* node);

extern u8 g_bScriptSystemActive_167171C48;
extern void* g_pScriptVM_14D4D9700;
extern u8 g_ScriptRegsA_141722EA0[];
extern u8 g_ScriptRegsB_141721BF0[];
extern void* g_pGameSystem_14D40B328;

extern void __cdecl Fn_140722880(void* a, void* b, void* c, u32 d, u32 e, u32* f, u32 g, u32 h);
extern void* __cdecl Fn_1403DE660(void* fn, u32 size, u32 align);
extern void __cdecl Fn_1403DF1B0(u32 size, void* node);
extern void __cdecl Fn_1403AB1E0();
extern void __cdecl Fn_1403AB240();
extern void __cdecl Fn_1403B3A40();
extern void __cdecl Warning_1408DDB70(const char* fmt, ...);
extern bool __cdecl Fn_1405ABFB0(void* vm, int idx, int flag);
extern void __cdecl Sq_PushBool_141061CD0(void* vm, int val);
extern void __cdecl Sq_Error_141055B50(void* env, void* vm);
extern u64* __cdecl Fn_1401B5A00();
extern int __cdecl __stdio_common_vsprintf(u64 options, char* buf, u64 len, const char* fmt, void* locale, va_list ap);
extern bool __cdecl Fn_1406EC790(void* self, void* entry);
extern int __cdecl Fn_1406EADB0(void* self, int a, void* b, int c);
extern void __cdecl Fn_1402EC5A0(void* dst, void* src, float scale);
extern void __cdecl Fn_14095B480(void* p);
extern void __cdecl Fn_140956660(int val);
extern void __cdecl Fn_1406B4580();
extern void __cdecl Fn_1405B9300();
extern void* __cdecl Fn_140462930();
extern void* __cdecl memset(void* dst, int val, size_t n);
extern void* __cdecl Fn_1406928A0(void* obj);
extern bool __cdecl Fn_140692FE0(void* obj, void* a, void* b, void* c);
extern void __cdecl Fn_1406EAB70();
extern void __cdecl Fn_140771CE0();
extern void __cdecl Fn_140782EF0();
extern void __cdecl Fn_140967AD0();
extern void __cdecl Fn_1408DDEF0(void* vm, void* tbl, int count);
extern void __cdecl Fn_1408DE080();
extern void __cdecl Fn_140781A50();

// @decomp va=0x1407b50a0 symbol=StreamPayload_Dispatch_1407B50A0 status=cleaned name=sub_1407b50a0 subsys=client_entities
void* __cdecl StreamPayload_Dispatch_1407B50A0(u8* pCursor)
{
    AlignedPayload* pArgs = (AlignedPayload*)(pCursor + ((-(int)(u32)(u64)pCursor) & 7));
    __declspec(align(16)) PayloadVec4 localVec = pArgs->m_vec;
    u32 localRef = pArgs->m_nRefF;
    Fn_140722880(pCursor, pArgs->m_pContext, &localVec, pArgs->m_nKey, pArgs->m_nArgE, &localRef, pArgs->m_nArgG, pArgs->m_nArgH);
    return &pArgs->m_tail;
}

// @decomp va=0x140764c40 symbol=RenderParam_SetOrQueue_140764C40 status=cleaned name=sub_140764c40 subsys=client_entities
void __cdecl RenderParam_SetOrQueue_140764C40(float flVal)
{
    if (g_pIsMainThread_14C1DF2F8())
    {
        JobChunk* pChunk = (JobChunk*)Fn_1403DE660((void*)Fn_1403AB1E0, 0x10, 7);
        FloatJobNode* pNode = (FloatJobNode*)(pChunk->m_pBase + pChunk->m_nOffset);
        memset(&pNode->m_flVal, 0, 8);
        pNode->m_pFn = (void*)RenderParam_SetOrQueue_140764C40;
        pNode->m_flVal = flVal;
        Fn_1403DF1B0(0x10, pNode);
    }
    else
    {
        g_flState_14198A014 = flVal;
    }
}

// @decomp va=0x1406ef6f0 symbol=ViewTarget_RestoreSaved_1406EF6F0 status=cleaned name=sub_1406ef6f0 subsys=client_entities
void __cdecl ViewTarget_RestoreSaved_1406EF6F0()
{
    if (!g_bSavedRT_1422C75D9)
        return;
    typedef void(__cdecl* SetTargetFn)(void*, void*);
    (*(SetTargetFn*)(*(u8**)g_pMatSys_14D40B350 + 0x48))(g_pMatSys_14D40B350, g_SavedRT_1422C7620);
    typedef void(__cdecl* ResetCtxFn)(void*, int);
    (*(ResetCtxFn*)(*(u8**)g_pMatCtx_14D40B3B0 + 0x228))(g_pMatCtx_14D40B3B0, 0);
    g_bFlag_14D4108BC = 0;
    if (g_pSavedCtx_1422C75F8)
    {
        typedef void(__cdecl* SetViewportFn)(void*, int, int);
        int nWidth = (int)(float)g_nSavedW_1422C7608;
        int nHeight = (int)(float)g_nSavedH_1422C760C;
        (*(SetViewportFn*)(*(u8**)g_pViewSys_14D40B358 + 0x40))(g_pViewSys_14D40B358, nWidth, nHeight);
    }
    g_bSavedRT_1422C75D9 = 0;
}

// @decomp va=0x1406b2ad0 symbol=ScriptColorCorrection_PollAsync_1406B2AD0 status=cleaned name=sub_1406b2ad0 subsys=client_entities
int __cdecl ScriptColorCorrection_PollAsync_1406B2AD0(u8* pVM)
{
    SqVMState* v = (SqVMState*)pVM;
    SqArgValue* pArg = (SqArgValue*)(v->m_pArgs + 0x10);
    int nIndex = (pArg->m_nType == 0x5000002) ? pArg->m_nInt : (int)pArg->m_flVal;
    bool bDone;
    if ((u32)nIndex <= 0x1F)
    {
        bDone = Fn_1405ABFB0(pVM, nIndex, 0);
    }
    else
    {
        Warning_1408DDB70("ScriptColorCorrection_PollAsync: Invalid colorcorrection index: %d\n");
        bDone = true;
    }
    Sq_PushBool_141061CD0(pVM, bDone ? 1 : 0);
    u8* pEnv = v->m_pEnv;
    if (*(s32*)(pEnv + 0x4438) == 0)
        return 1;
    Sq_Error_141055B50(*(void**)(pEnv + 0x4428), pVM);
    return -1;
}

// @decomp va=0x14074ec50 symbol=CMessageChars_vfunc7_14074EC50 status=cleaned name=CMessageChars::vfunc_7 subsys=client_entities
void __cdecl CMessageChars_vfunc7_14074EC50(u8* pSelf, int nX, void* pY, void* pColor, const char* pszFmt, ...)
{
    if (!*(void**)(pSelf + 8))
        return;
    char szBuf[0x400];
    va_list args;
    va_start(args, pszFmt);
    __stdio_common_vsprintf(*Fn_1401B5A00() | 1, szBuf, sizeof(szBuf), pszFmt, 0, args);
    szBuf[sizeof(szBuf) - 1] = '\0';
    va_end(args);
    void* pTarget = *(void**)(pSelf + 8);
    typedef void(__cdecl* DrawTextFn)(void*, int, void*, void*, const char*);
    (*(DrawTextFn*)(*(u8**)pTarget + 0x780))(pTarget, nX, pY, pColor, szBuf);
}

// @decomp va=0x1406edc40 symbol=Entry_RefreshActiveItems_1406EDC40 status=cleaned name=sub_1406edc40 subsys=client_entities
void __cdecl Entry_RefreshActiveItems_1406EDC40(void* pSelf, u8* pEntry)
{
    u8* pHeader = *(u8**)pEntry;
    if (pHeader[2] == 0)
        return;
    if (!Fn_1406EC790(pSelf, pEntry))
        return;
    u32 nCount = *(u32*)(pEntry + 0x10);
    for (u32 i = 0; i < nCount; ++i)
    {
        u8* pSub = *(u8**)(*(u8**)(pHeader + 0x10) + (s64)(s32)i * 0x20 + 0x18);
        int nKey = *(s32*)pSub;
        if (nKey != 0)
        {
            int nWeight = *(s32*)(pSub + 0xC8);
            if (nWeight > 0)
            {
                s32* pValue = (s32*)(*(u8**)(pEntry + 8) + (s64)i * 0x1C + 0x0C);
                *pValue = Fn_1406EADB0(pSelf, nKey, pSub, nWeight);
            }
        }
    }
}

// @decomp va=0x1406dabe0 symbol=BindingTableA_BindMatching_1406DABE0 status=cleaned name=sub_1406dabe0 subsys=client_entities
void __cdecl BindingTableA_BindMatching_1406DABE0(int nMatchId, u8* pObject)
{
    s64 nCount = g_nTableCountA_16447CA58;
    if (nCount <= 0)
        return;
    for (s64 i = 0; i < nCount; ++i)
    {
        u8* pEntry = g_ppTableA_16447CA40[i];
        if (*(s32*)(pEntry + 0xAC0) == nMatchId)
        {
            *(void**)(pEntry + 0xAC8) = pObject;
            u8* pUpdated = g_ppTableA_16447CA40[i];
            if (pObject)
            {
                typedef void*(__cdecl* GetDataFn)(void*);
                void* pData = (*(GetDataFn*)(*(u8**)pObject + 0xC0))(pObject);
                Fn_1402EC5A0(*(void**)(pUpdated + 0xA80), pData, 1.0f);
            }
        }
    }
}

// @decomp va=0x1406db200 symbol=BindingTableB_BindMatching_1406DB200 status=cleaned name=sub_1406db200 subsys=client_entities
void __cdecl BindingTableB_BindMatching_1406DB200(int nMatchId, u8* pObject)
{
    s64 nCount = g_nTableCountB_16447CA28;
    if (nCount <= 0)
        return;
    for (s64 i = 0; i < nCount; ++i)
    {
        u8* pEntry = g_ppTableB_16447CA10[i];
        int nEntryId = *(s32*)(pEntry + 0xAC4);
        if (nEntryId != 0 && nEntryId == nMatchId)
        {
            *(void**)(pEntry + 0xAC8) = pObject;
            u8* pUpdated = g_ppTableB_16447CA10[i];
            if (pObject)
            {
                typedef void*(__cdecl* GetDataFn)(void*);
                void* pData = (*(GetDataFn*)(*(u8**)pObject + 0xC0))(pObject);
                Fn_1402EC5A0(*(void**)(pUpdated + 0xA80), pData, 1.0f);
            }
        }
    }
}

// @decomp va=0x140750540 symbol=SoundFade_StopForTeam_140750540 status=cleaned name=sub_140750540 subsys=client_entities
void __cdecl SoundFade_StopForTeam_140750540(int nTeam)
{
    for (s64 i = (s64)(g_nSoundCount_1647B4FD0 - 1); i >= 0; --i)
    {
        u8* pEntry = g_ppSoundEntries_1647B4FB8[i];
        if (!pEntry)
            continue;
        int nEntryTeam = *(s32*)(pEntry + 0x470);
        if (nEntryTeam != nTeam && nEntryTeam != 0 && nTeam != 0)
            continue;
        u16 nHandle = *(u16*)(pEntry + 0x2D4);
        if (nHandle == 0xFFFF)
            continue;
        if (pEntry[0x47B] == 0)
            continue;
        typedef void(__cdecl* StopHandleFn)(void*, u16);
        (*(StopHandleFn*)(*(u8**)g_pSoundSys_14C119A68 + 0x1D0))(g_pSoundSys_14C119A68, nHandle);
        u8* pEvent = pEntry + 0x40C;
        if (*pEvent != 0)
        {
            g_nSoundStopState_1655B9644 = 2;
            Fn_14095B480(pEvent);
            Fn_140956660(3);
        }
    }
}

// @decomp va=0x14071fe70 symbol=PendingFlag_QueueUpdate_14071FE70 status=cleaned name=sub_14071fe70 subsys=client_entities
void __cdecl PendingFlag_QueueUpdate_14071FE70(u8 nBit)
{
    u32 nMask = 1u << nBit;
    u32 nEnabled = ~g_nPendingMaskDisabled_164713270;
    if ((nEnabled & nMask) & 0xC0)
        return;
    u32 nQueued = g_nPendingMaskQueued_164713274;
    if (!(nQueued & nMask))
    {
        nQueued |= nMask;
        g_nPendingMaskQueued_164713274 = nQueued;
        if ((nQueued & nEnabled) == nMask)
            g_bPendingSingleBit_164714892 = 1;
    }
    u16 nIndex = nBit;
    u8 nState = g_pQueryPendingState_14D410A20(nIndex);
    JobChunk* pChunk = (JobChunk*)g_pAllocJobChunk_14C1DF318((void*)Fn_1406B4580, 0x10, 7);
    StateJobNode* pNode = (StateJobNode*)(pChunk->m_pBase + pChunk->m_nOffset);
    memset(&pNode->m_nIndex, 0, 8);
    pNode->m_pFn = (void*)Fn_1405B9300;
    pNode->m_nIndex = nIndex;
    pNode->m_nValue = nState;
    g_pCommitJobNode_14C1DF328(0x10, pNode);
}

// @decomp va=0x140693900 symbol=ClientEnt_CreateAndInit_140693900 status=cleaned name=sub_140693900 subsys=client_entities
u8* __cdecl ClientEnt_CreateAndInit_140693900(void* pArgA, void* pArgB, void* pArgC)
{
    ++g_nAllocDepth_14D4138EC;
    void* pAlloc = g_pAllocator_14D40B538;
    if (!pAlloc)
    {
        pAlloc = Fn_140462930();
        g_pAllocator_14D40B538 = pAlloc;
    }
    typedef void*(__cdecl* AllocFn)(void*, u32);
    void* pRaw = (*(AllocFn*)(*(u8**)pAlloc + 8))(pAlloc, 0x1340);
    memset(pRaw, 0, 0x1340);
    u8* pObj = pRaw ? (u8*)Fn_1406928A0(pRaw) : 0;
    --g_nAllocDepth_14D4138EC;
    if (!pObj)
        return 0;
    pObj[0x1300] = 1;
    if (!Fn_140692FE0(pObj, pArgA, pArgB, pArgC))
    {
        u8* pSub = pObj + 0x18;
        typedef void(__cdecl* ReleaseFn)(void*);
        (*(ReleaseFn*)(*(u8**)pSub + 0x10))(pSub);
        return 0;
    }
    return pObj;
}

// @decomp va=0x1406b7440 symbol=IndexedList_Unlink_1406B7440 status=cleaned name=sub_1406b7440 subsys=client_entities
void __cdecl IndexedList_Unlink_1406B7440(u8* pList, u16 nIdx)
{
    DListHeader* pHdr = (DListHeader*)pList;
    if (nIdx >= pHdr->m_nAllocCount)
        return;
    if (nIdx > pHdr->m_nMaxElem)
        return;
    DListEntry* pBase = pHdr->m_pBase;
    if (pBase[nIdx].m_nPrev == nIdx)
        return;
    u16 nNext = pBase[nIdx].m_nNext;
    u16 nPrev = pBase[nIdx].m_nPrev;
    if (nPrev != 0xFFFF)
        pBase[nPrev].m_nNext = nNext;
    else
        pHdr->m_nHead = nNext;

    u16 nNext2 = pBase[nIdx].m_nNext;
    u16 nPrev2 = pBase[nIdx].m_nPrev;
    if (nNext2 != 0xFFFF)
        pHdr->m_pBase[nNext2].m_nPrev = nPrev2;
    else
        pHdr->m_nTail = nPrev2;

    pBase[nIdx].m_nNext = nIdx;
    pBase[nIdx].m_nPrev = nIdx;
    --pHdr->m_nCount;
}

// @decomp va=0x140782250 symbol=CVScriptGameSystem_vfunc7_140782250 status=cleaned name=CVScriptGameSystem::vfunc_7 subsys=client_entities
void __cdecl CVScriptGameSystem_vfunc7_140782250()
{
    Fn_1406EAB70();
    g_bScriptSystemActive_167171C48 = 0;
    JobChunk* pChunk = (JobChunk*)Fn_1403DE660((void*)Fn_1403AB240, 0x10, 7);
    ByteJobNode* pNode = (ByteJobNode*)(pChunk->m_pBase + pChunk->m_nOffset);
    memset(&pNode->m_nFlag, 0, 8);
    pNode->m_pFn = (void*)Fn_1403B3A40;
    pNode->m_nFlag = 0;
    Fn_1403DF1B0(0x10, pNode);
    Fn_140771CE0();
    Fn_140782EF0();
    Fn_140967AD0();
    Fn_1408DDEF0(g_pScriptVM_14D4D9700, g_ScriptRegsA_141722EA0, 0x36);
    Fn_1408DDEF0(g_pScriptVM_14D4D9700, g_ScriptRegsB_141721BF0, 0x5C);
    Fn_1408DE080();
    typedef void(__cdecl* ResetFn)(void*, int, int);
    (*(ResetFn*)(*(u8**)g_pGameSystem_14D40B328 + 0x1D0))(g_pGameSystem_14D40B328, 0, 0);
    (*(ResetFn*)(*(u8**)g_pGameSystem_14D40B328 + 0x1C0))(g_pGameSystem_14D40B328, 0, 0);
    Fn_140781A50();
}

} // extern "C"
} // namespace W6Sec_Small
