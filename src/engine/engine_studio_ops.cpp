// Source Engine Core, Client, Cache, Job, Memory & Utility Operations

#include "tier0/platform.h"
#include <cstdarg>
#include <cstring>
#include <intrin.h>

// ============================================================================
// Virtual Interfaces & Data Structures
// ============================================================================

struct IAudioDispatchA_SO
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0;
    virtual void S20()=0; virtual void S21()=0; virtual void S22()=0; virtual void S23()=0;
    virtual void S24()=0; virtual void S25()=0; virtual void S26()=0; virtual void S27()=0;
    virtual void S28()=0; virtual void S29()=0; virtual void S2A()=0; virtual void S2B()=0;
    virtual void S2C()=0; virtual void S2D()=0; virtual void S2E()=0; virtual void S2F()=0;
    virtual void S30()=0; virtual void S31()=0; virtual void S32()=0; virtual void S33()=0;
    virtual void S34()=0; virtual void S35()=0; virtual void S36()=0; virtual void S37()=0;
    virtual void S38()=0; virtual void S39()=0; virtual void S3A()=0; virtual void S3B()=0;
    virtual void S3C()=0; virtual void S3D()=0; virtual void S3E()=0; virtual void S3F()=0;
    virtual void S40()=0; virtual void S41()=0; virtual void S42()=0; virtual void S43()=0;
    virtual void S44()=0; virtual void S45()=0; virtual void S46()=0; virtual void S47()=0;
    virtual void S48()=0; virtual void S49()=0; virtual void S4A()=0; virtual void S4B()=0;
    virtual void S4C()=0; virtual void S4D()=0; virtual void S4E()=0; virtual void S4F()=0;
    virtual void S50()=0; virtual void S51()=0; virtual void S52()=0; virtual void S53()=0;
    virtual void S54()=0; virtual void S55()=0; virtual void S56()=0; virtual void S57()=0;
    virtual void S58()=0; virtual void S59()=0; virtual void S5A()=0; virtual void S5B()=0;
    virtual void S5C()=0; virtual void S5D()=0; virtual void S5E()=0; virtual void S5F()=0;
    virtual void S60()=0; virtual void S61()=0; virtual void S62()=0; virtual void S63()=0;
    virtual void S64()=0; virtual void S65()=0; virtual void S66()=0; virtual void S67()=0;
    virtual void S68()=0; virtual void S69()=0; virtual void S6A()=0; virtual void S6B()=0;
    virtual void S6C()=0; virtual void S6D()=0; virtual void S6E()=0; virtual void S6F()=0;
    virtual void S70()=0; virtual void S71()=0; virtual void S72()=0; virtual void S73()=0;
    virtual void S74()=0; virtual void S75()=0; virtual void S76()=0; virtual void S77()=0;
    virtual void S78()=0; virtual void S79()=0; virtual void S7A()=0; virtual void S7B()=0;
    virtual void S7C()=0; virtual void S7D()=0; virtual void S7E()=0; virtual void S7F()=0;
    virtual void S80()=0; virtual void S81()=0; virtual void S82()=0; virtual void S83()=0;
    virtual void S84()=0; virtual void S85()=0; virtual void S86()=0; virtual void S87()=0;
    virtual void S88()=0; virtual void S89()=0; virtual void S8A()=0; virtual void S8B()=0;
    virtual void S8C()=0; virtual void S8D()=0; virtual void S8E()=0; virtual void S8F()=0;
    virtual void S90()=0; virtual void S91()=0; virtual void S92()=0; virtual void S93()=0;
    virtual void S94()=0; virtual void S95()=0; virtual void S96()=0; virtual void S97()=0;
    virtual void S98()=0; virtual void S99()=0; virtual void S9A()=0; virtual void S9B()=0;
    virtual void S9C()=0; virtual void S9D()=0; virtual void S9E()=0; virtual void S9F()=0;
    virtual void SA0()=0;
    virtual void Dispatch508(s32 a, s32 b, void* c, void* d, void* e, void* f) = 0; // +0x508
};

struct IAudioDispatchB_SO
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0;
    virtual void S20()=0; virtual void S21()=0; virtual void S22()=0; virtual void S23()=0;
    virtual void S24()=0; virtual void S25()=0; virtual void S26()=0; virtual void S27()=0;
    virtual void S28()=0; virtual void S29()=0; virtual void S2A()=0; virtual void S2B()=0;
    virtual void S2C()=0; virtual void S2D()=0; virtual void S2E()=0; virtual void S2F()=0;
    virtual void S30()=0; virtual void S31()=0; virtual void S32()=0; virtual void S33()=0;
    virtual void S34()=0; virtual void S35()=0; virtual void S36()=0; virtual void S37()=0;
    virtual void S38()=0; virtual void S39()=0; virtual void S3A()=0; virtual void S3B()=0;
    virtual void Dispatch1E0(s32 a, s32 b, void* c, void* d, void* e, void* f) = 0; // +0x1E0
};

struct IKeyValNameSys_SO
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual const char* GetStringForSymbol(s32 nSym) = 0; // +0x20
};

struct CmdTextArg_SO
{
    u64  m_nPad00;
    u64  m_nOffset08;
    char m_szText10[1];
};

struct ConCommandArgs_SO
{
    s32         m_nPad00;
    s32         m_nArgc04;
    u8          m_pad08[0x410];
    const char* m_pszArg1_418;
    const char* m_pszArg2_420;
};

struct PairU64_SO
{
    u64 a;
    u64 b;
};

struct LockedPairObj_SO
{
    u8         m_pad00[0x10];
    PairU64_SO m_Pair10;
    u8         m_pad20[0x20];
    u8         m_Lock40[40];
};

struct MDLCacheSlot24_SO
{
    u64   m_n00;
    u64   m_n08;
    void* m_pEntry10;
};
static_assert(sizeof(MDLCacheSlot24_SO) == 0x18, "MDLCacheSlot24_SO");

struct MDLCacheEntry_SO
{
    void* m_pHdr00;     // +0x00
    u8    m_pad08[0x0C];
    u16   m_wHandle14;  // +0x14
    u8    m_pad16[0x42];
    void* m_pHead58;    // +0x58
    u8    m_pad60[0x20];
    u8    m_Lock80[40]; // +0x80
};

struct MDLCacheNode_SO
{
    u8              m_pad00[0x870];
    void*           m_pOwner870;  // +0x870
    MDLCacheNode_SO* m_pPrev878;  // +0x878
    MDLCacheNode_SO* m_pNext880;  // +0x880
    u16             m_wHandle888; // +0x888
};

struct MDLHdrWrap_SO
{
    u64  m_pad00;
    u16* m_pId08;
};

struct SendProxyDesc_SO
{
    u8   m_pad00[0x48];
    void (*m_pfnProxy)(void* pData, void* pStruct, void* pOut); // +0x48
};

struct SendDecodeCtx_SO
{
    u8              m_pad00[0x20];
    u64             m_nVal20;
    u8              m_pad28[0x10];
    SendProxyDesc_SO* m_pProxy38;
    u8              m_pad40[0x10];
    void*           m_pStruct50;
    void*           m_pOut58;
    void*           m_pProp60;
    void*           m_pBuf68;
};

struct KeyValNode_SO
{
    u8  m_pad00[3];
    u8  m_nCaseLo03;
    u8  m_pad04[0x14];
    s32 m_nInt18;
    u8  m_pad1C[0x0C];
    u8  m_nType28;
    u8  m_pad29;
    u16 m_wCaseHi2A;
};

struct ChatroomSlotAC_SO
{
    u8   m_bActive00;
    u8   m_pad01[0x47];
    char m_szLastMod48[0x40];
    u8   m_bTerm88;
    u8   m_pad89[0x1F];
    s32  m_nHandleA8; // total 0xAC
};
static_assert(sizeof(ChatroomSlotAC_SO) == 0xAC, "ChatroomSlotAC_SO");

struct UtlStrObj_SO
{
    u64 m_n00;
    u64 m_n08;
    u64 m_n10;
    u64 m_n18;
};

struct ClientStateMsg30_SO
{
    u8   m_pad00[0x20];
    u32  m_nVal20;
    u32  m_nVal24;
    u16* m_pWords28;
};

struct Vec3_SO { float x, y, z; };

struct DemoIdxSlot24_SO
{
    s32 m_nIdx00;
    u8  m_pad04[0x20];
};
static_assert(sizeof(DemoIdxSlot24_SO) == 0x24, "DemoIdxSlot24_SO");

struct DemoBounds20_SO
{
    Vec3_SO m_Mins;
    u32     m_pad0C;
    Vec3_SO m_Maxs;
    u32     m_pad1C;
};
static_assert(sizeof(DemoBounds20_SO) == 0x20, "DemoBounds20_SO");

struct SortStrCtx_SO
{
    const char* m_pszNeedle;
    const char* m_pBase; // stride 0x80
};

struct ScatterCopyReq_SO
{
    u32   m_nCount00;
    u32   m_pad04;
    u8*   m_pDst08;
    void* m_pSrcs10[32];
    u32   m_nLens110[32];
};

struct NetAdr20_SO
{
    s32 m_nType00;
    u64 m_n04_lo; // pack 4 needed
};

#pragma pack(push, 4)
struct NetAdrPacked_SO
{
    s32 m_nType00;
    u64 m_n04;
    u64 m_n0C;
    u16 m_w14;
    u8  m_b16;
    u8  m_b17;
};
#pragma pack(pop)
static_assert(sizeof(NetAdrPacked_SO) == 0x18, "NetAdrPacked_SO");

struct MemBin60_SO
{
    u8 m_data[0x60];
};

struct MemHeapPool_SO
{
    u8          m_pad00[0x400];
    MemBin60_SO m_Bins[0x22];
};

struct StdMemAllocObj_SO
{
    u8          m_pad00[0x410];
    MemBin60_SO m_LargeBins410[0x22]; // +0x410..+0x10CF
    u8          m_pad10D0[0x410];
    MemBin60_SO m_SmallBins14E0[0x22]; // +0x14E0..+0x219F
    u8          m_pad21A0[0x20];
    u8          m_Lock21C0[40];       // +0x21C0
    u8          m_bCompacting21E8;    // +0x21E8
};

struct DataCacheItemRec_SO
{
    u64 m_n00;
    u64 m_nSize08;
};

struct DataCacheParent_SO
{
    u8 m_pad00[8];
    u8 m_Mgr08[0xB8];
};

struct DataCacheSec_SO
{
    u8                  m_pad00[0x68];
    DataCacheParent_SO* m_pParent68;
    u8                  m_pad70[0x10];
    u8*                 m_pLock80;
};

struct UtlTreeNode1C_SO
{
    u8  m_pad00[0x14];
    u16 m_hParent14;
    u16 m_hFirstChild16;
    u16 m_hPrevSib18;
    u16 m_hNextSib1A;
};
static_assert(sizeof(UtlTreeNode1C_SO) == 0x1C, "UtlTreeNode1C_SO");

struct UtlTree_SO
{
    UtlTreeNode1C_SO* m_pNodes00;
    u8                m_pad08[0x10];
    u16               m_hRoot18;
};

struct StudioPhysGeoms_SO
{
    void* m_vtable;
    u64   m_pad08;
    void* m_pData10;
};

struct DataMgrBaseDtor_SO
{
    void* m_vtable;
    u8    m_pad08[0x10];
    u8    m_Mem18[0x68];
};

struct LogFileWriter_SO
{
    const char* m_pszPrefix00;
    u8          m_pad08[0x68];
    const char* m_pszExt70;
    u8          m_pad78[8];
    void*       m_hFile80;
    u8          m_pad88[8];
    u64         m_nFileIdx90;
    u8          m_pad98[0x18];
    char        m_szLastPathB0[0x104];
};

struct JTJobSlot64_SO
{
    u8  m_pad00[0x10];
    u8  m_nType10;
    u8  m_pad11[0x0F];
    u64 m_nGen20;
    u8  m_pad28[0x18];
};
static_assert(sizeof(JTJobSlot64_SO) == 0x40, "JTJobSlot64_SO");

struct JTGlobals_SO
{
    u8             m_pad00[0x64C0];
    JTJobSlot64_SO m_Jobs[4096]; // +0x64C0 (m_nType10 at +0x64D0, m_nGen20 at +0x64E0)
};

// ============================================================================
// External APIs & Globals
// ============================================================================

extern "C" {
extern __declspec(dllimport) void  __stdcall EnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void  __stdcall LeaveCriticalSection(void* lpCS);
extern __declspec(dllimport) s32   __stdcall TryEnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void* __stdcall CreateFileA(const char* name, u32 access, u32 share, void* sec, u32 disp, u32 flags, void* tmpl);

extern void  CmdBuf_InsertText_SO(void* pBuf, const char* pszText, s32 nZero, s32 nNeg1);
extern s32   V_vsnprintf_SO(char* dst, s32 maxLen, const char* fmt, va_list ap);
extern s32   V_snprintf_SO(char* dst, s32 maxLen, const char* fmt, ...);
extern void  SendDecode_A_SO(SendDecodeCtx_SO* ctx, void* prop, void* buf, void* out);
extern void  SendDecode_B_SO(SendDecodeCtx_SO* ctx, void* prop, void* buf, void* out);
extern void  SendDecode_C_SO(SendDecodeCtx_SO* ctx, void* prop, void* buf, void* out);
extern void  SendDecode_D_SO(SendDecodeCtx_SO* ctx, void* prop, void* buf, void* out);
extern u64   MemBin_CompactSmall_SO(MemBin60_SO* pBin, bool bSingle);
extern u64   MemBin_CompactLarge_SO(MemBin60_SO* pBin, bool bSingle);
extern void  MemHeap_TrimOS_SO();
extern s32   CRT_atoi_SO(const char* s);
extern void  TSList_SetThreads_SO(s32 n);
extern void  TSList_RunAll_SO();
extern const char* Engine_GetBuildString_SO();
extern KeyValNode_SO* KeyValues_FindKey_SO(void* pKV, const char* pszKey, bool bCreate);
extern void  KeyVal_SetStringVal_SO(KeyValNode_SO* pNode, const char* pszVal);
extern const char* KeyVal_GetString_SO(void* pKV, const char* pszKey, const char* pszDef);
extern void  Matchmaking_AbortSearchHandle_SO(s32 hSearch);
extern void  UtlStr_Assign_SO(UtlStrObj_SO* self, const char* pszStr, u64 nLen);
extern const char* V_stristr_SO(const char* pStr, const char* pSub);
extern s32   V_stricmp_SO(const char* a, const char* b);
extern s32   CRT_strcmp_SO(const char* a, const char* b);
extern s32   CRT_tolower_SO(s32 c);
extern void* CRT_memcpy_SO(void* dst, const void* src, size_t n);
extern void* CRT_strncpy_SO(char* dst, const char* src, size_t n);
extern void  MDLCache_LockEntry_SO(void* pLock);
extern void  MDLCache_UnlockEntry_SO(void* pLock);
extern u64   OriginGetDefaultPersona_SO();
extern void  OriginGrantAchievement_SO(void* pMgr, u64 persona, u32 id, s32 one, const char* guid, s32 timeout, void* cb, void* user);
extern void* StringBuf_Create_SO(const char* init);
extern void  StringBuf_AppendFmt_SO(const char* fmt, const char* sep, const char* item);
extern void  NetAdr_SetFromString_SO(NetAdrPacked_SO* pAdr, const char* pszStr, bool bResolve);
extern void  NetAdr_Dispatch_SO(void* unused, const NetAdrPacked_SO* pAdr, const char* pszArg2);
extern s32   StdMutex_Lock_SO(void* pMtx);
extern s32   StdMutex_Unlock_SO(void* pMtx);
extern void  StdMutex_Throw_SO(s32 err);
extern void* JsonWriteRichPresenceObj_SO(void* pBuf, void* unused, u32 nSeq, void* unused3, void* pArg);
extern u64   DataCache_GetFirst_SO(DataCacheSec_SO* self);
extern u64   DataCache_GetNext_SO(DataCacheSec_SO* self, u64 hItem);
extern DataCacheItemRec_SO* DataCache_Lookup_SO(void* pMgr, u64 hItem);
extern bool  DataCache_Evict_SO(DataCacheSec_SO* self, u64 hItem, s32 nFlags);
extern u16   UtlTree_AllocNode_SO(UtlTree_SO* self);
extern void  UtlTree_InitNode_SO(UtlTree_SO* self, u16 hNode);
extern void  StudioPhysGeoms_Free_SO(void* pData);
extern void  DataMgrBase_DestroyMem_SO(void* pMem);
extern void  SizedDelete_SO(void* pMem, size_t nSize);
extern u32   CRT_time32_SO(void* pNull);
extern const char* Log_GetBaseDir_SO();
extern void  Log_FormatPath_SO(char* pOut, const char* fmt, const char* dir, const char* prefix, u32 ts, u64 idx, const char* ext);
extern void  Log_CopyPath_SO(char* dst, const char* src, u32 nMax);
extern void  Engine_Warning_SO(s32 nChan, const char* fmt, const char* arg);
extern void  Log_CloseCurrent_SO(LogFileWriter_SO* self);
extern void  JT_HelpWithJobTypes_SO(void* pfnPred, u32 hJob, u64 nTypes, u64 nMask);
extern void  JT_HelpWithJobTypesOrSleep_SO(void* pfnPred, u32 hJob, u64 nTimeout, u64 nMask, void* pGenAddr, bool bZero);
extern void  JT_Pred_IsDone_SO();

extern IAudioDispatchA_SO* g_pAudioDispatchA_SO;
extern IAudioDispatchB_SO* g_pAudioDispatchB_SO;
extern s32                 g_nSplitClientCount_SO;
extern u8                  g_CmdBufLock_SO[40];
extern u8                  g_CmdBufSlot0_SO[0x2698];
extern u8                  g_CmdBufSlot1_SO[0x2698];
extern u8                  g_CmdBufSlot2_SO[0x2698];
extern u8                  g_CmdBufSlot3_SO[0x2698];
extern s32                 g_nMemCompactSmallCursor_SO;
extern s32                 g_nMemCompactLargeCursor_SO;
extern u8                  g_GlobalPairLock_SO[40];
extern PairU64_SO          g_GlobalPairVal_SO;
extern u8                  g_MDLCacheTableLock_SO[40];
extern MDLCacheSlot24_SO*  g_pMDLCacheSlots_SO;
extern s32                 g_nTSListItemCount_SO;
extern void*               g_pTSListTestObj_SO;
extern u8                  g_TSListGlobalObj_SO[16];
extern s32                 g_nMapsConnected_SO;
extern double              g_flLastTimestampSec_SO;
extern ChatroomSlotAC_SO   g_ChatroomSlots_SO[2];
extern s32                 g_nDemoCount_SO;
extern DemoIdxSlot24_SO*   g_pDemoIdxSlots_SO;
extern DemoBounds20_SO*    g_pDemoBounds_SO;
extern u32                 g_nClientMsgA_SO;
extern u32                 g_nClientMsgB_SO;
extern s32                 g_nClientMsgWordCount_SO;
extern u16*                g_pClientMsgWords_SO;
extern u8                  g_bOriginAchFlag_SO;
extern u8                  g_bOriginReady_SO;
extern s32                 g_nOriginDisabled_SO;
extern void*               g_pOriginMgr_SO;
extern s32                 g_OriginDummyCb_SO();
extern s32                 g_nJoinStrCount_SO;
extern const char**        g_pJoinStrItems_SO;
extern const char*         g_szNibbleNames_SO[16];
extern u8                  g_RichPresMutex_SO[80];
extern u32                 g_nRichPresSeq_SO;
extern u8                  g_RichPresBuf_SO[64];
extern void*               g_pRichPresLast_SO;
extern u8                  g_bInheritEnabled_SO;
extern void*               g_pInheritCurKV_SO;
extern void*               g_pInheritRootKV_SO;
extern u8                  g_KeyValNameSysMem_SO[16];
extern char                g_szVFunc402Key_SO[16];
extern char                g_szVFunc402Dst_SO[16];
extern s32                 g_nVFunc402Flag_SO;
extern void*               g_StudioPhysVTableA_SO[];
extern void*               g_StudioPhysVTableB_SO[];
extern void*               g_DataMgrBaseVTable_SO[];
extern u32                 g_nLogSessionTime_SO;
extern JTGlobals_SO        g_JTGlobals_SO;
}

// ============================================================================
// Verified Exact Match (Kept from Wave 5)
// ============================================================================

// @decomp va=0x140297b30 symbol=Audio_DispatchFiltered status=cleaned name=sub_140297b30 subsys=engine_core
extern "C" DECOMP_NOINLINE void Audio_DispatchFiltered(
    s32 nFlags,
    s32 nArg1,
    s32 nMask,
    void* pArg3,
    void* pArg4,
    void* pArg5,
    void* pArg6)
{
    if (!(nFlags & nMask))
        return;
    g_pAudioDispatchA_SO->Dispatch508(nFlags, nArg1, pArg3, pArg4, pArg5, pArg6);
    g_pAudioDispatchB_SO->Dispatch1E0(nFlags, nArg1, pArg3, pArg4, pArg5, pArg6);
}

// ============================================================================
// Batch B: Clean Direct-Call, Lock & Loop Engine Functions
// ============================================================================










// @decomp va=0x1402185e0 symbol=SendTable_DecodeProxyU64 status=cleaned name=sub_1402185e0 subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_DecodeProxyU64(SendDecodeCtx_SO* self)
{
    SendDecode_A_SO(self, self->m_pProp60, self->m_pBuf68, &self->m_nVal20);
    if (self->m_pProxy38 && self->m_pProxy38->m_pfnProxy)
    {
        self->m_pProxy38->m_pfnProxy(self, self->m_pStruct50, self->m_pOut58);
        return;
    }
    *(u64*)self->m_pOut58 = self->m_nVal20;
}

// @decomp va=0x140216c00 symbol=SendTable_DecodeProxyU32A status=cleaned name=sub_140216c00 subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_DecodeProxyU32A(SendDecodeCtx_SO* self)
{
    SendDecode_B_SO(self, self->m_pProp60, self->m_pBuf68, &self->m_nVal20);
    if (self->m_pProxy38 && self->m_pProxy38->m_pfnProxy)
    {
        self->m_pProxy38->m_pfnProxy(self, self->m_pStruct50, self->m_pOut58);
        return;
    }
    *(u32*)self->m_pOut58 = (u32)self->m_nVal20;
}

// @decomp va=0x1402189d0 symbol=SendTable_DecodeProxyU32B status=cleaned name=sub_1402189d0 subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_DecodeProxyU32B(SendDecodeCtx_SO* self)
{
    SendDecode_C_SO(self, self->m_pProp60, self->m_pBuf68, &self->m_nVal20);
    if (self->m_pProxy38 && self->m_pProxy38->m_pfnProxy)
    {
        self->m_pProxy38->m_pfnProxy(self, self->m_pStruct50, self->m_pOut58);
        return;
    }
    *(u32*)self->m_pOut58 = (u32)self->m_nVal20;
}

// @decomp va=0x140218e70 symbol=SendTable_DecodeProxyU32C status=cleaned name=sub_140218e70 subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_DecodeProxyU32C(SendDecodeCtx_SO* self)
{
    SendDecode_D_SO(self, self->m_pProp60, self->m_pBuf68, &self->m_nVal20);
    if (self->m_pProxy38 && self->m_pProxy38->m_pfnProxy)
    {
        self->m_pProxy38->m_pfnProxy(self, self->m_pStruct50, self->m_pOut58);
        return;
    }
    *(u32*)self->m_pOut58 = (u32)self->m_nVal20;
}

// @decomp va=0x14045f5f0 symbol=MemHeap_CompactSmallBins status=cleaned name=sub_14045f5f0 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 MemHeap_CompactSmallBins(MemHeapPool_SO* self, bool bSingle)
{
    u64 nFreed = 0;
    if (bSingle)
    {
        ++g_nMemCompactSmallCursor_SO;
        u64 r = 0;
        for (s32 i = 0; i < 0x22; ++i)
        {
            s32 idx = (g_nMemCompactSmallCursor_SO + i) % 0x22;
            r = MemBin_CompactSmall_SO(&self->m_Bins[idx], bSingle);
            if (r)
            {
                g_nMemCompactSmallCursor_SO = idx;
                break;
            }
        }
        return r;
    }
    for (s32 i = 0; i < 0x22; ++i)
        nFreed += MemBin_CompactSmall_SO(&self->m_Bins[i], false);
    return nFreed;
}

// @decomp va=0x14045fbf0 symbol=MemHeap_CompactLargeBins status=cleaned name=sub_14045fbf0 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 MemHeap_CompactLargeBins(MemHeapPool_SO* self, bool bSingle)
{
    u64 nFreed = 0;
    if (bSingle)
    {
        ++g_nMemCompactLargeCursor_SO;
        u64 r = 0;
        for (s32 i = 0; i < 0x22; ++i)
        {
            s32 idx = (g_nMemCompactLargeCursor_SO + i) % 0x22;
            r = MemBin_CompactLarge_SO(&self->m_Bins[idx], bSingle);
            if (r)
            {
                g_nMemCompactLargeCursor_SO = idx;
                break;
            }
        }
        return r;
    }
    for (s32 i = 0; i < 0x22; ++i)
        nFreed += MemBin_CompactLarge_SO(&self->m_Bins[i], false);
    return nFreed;
}





#pragma float_control(precise, on, push)
// @decomp va=0x140233010 symbol=Engine_WriteStateKeyValues status=cleaned name=sub_140233010 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_WriteStateKeyValues(void* pKV)
{
    const char* pszBuild = Engine_GetBuildString_SO();
    KeyValNode_SO* pK1 = KeyValues_FindKey_SO(pKV, "state.buildString", true);
    if (pK1)
        KeyVal_SetStringVal_SO(pK1, pszBuild);
    s32 nMaps = g_nMapsConnected_SO;
    KeyValNode_SO* pK2 = KeyValues_FindKey_SO(pKV, "state.totalMapsFullyConnectedTo", true);
    if (pK2)
    {
        pK2->m_nInt18 = nMaps;
        pK2->m_nType28 = 2;
    }
    s32 nMins = (s32)(g_flLastTimestampSec_SO / 60.0);
    KeyValNode_SO* pK3 = KeyValues_FindKey_SO(pKV, "state.lastTimeStampInMinutes", true);
    if (pK3)
    {
        pK3->m_nInt18 = nMins;
        pK3->m_nType28 = 2;
    }
}
#pragma float_control(pop)











// @decomp va=0x140234fa0 symbol=Engine_JoinStringsWithSep status=cleaned name=sub_140234fa0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* Engine_JoinStringsWithSep()
{
    void* pBuf = StringBuf_Create_SO("");
    for (s32 i = 0; i < g_nJoinStrCount_SO; ++i)
        StringBuf_AppendFmt_SO("%s%s", i ? "," : "", g_pJoinStrItems_SO[i]);
    return pBuf;
}













// ============================================================================
// Batch E2: Medium & Large Clean Engine/Studio/Cache/VGui Operations (96B - 357B)
// ============================================================================

#define VPAD1(p, i) virtual void p##_##i() = 0
#define VPAD4(p, b) VPAD1(p, b##_0); VPAD1(p, b##_1); VPAD1(p, b##_2); VPAD1(p, b##_3)
#define VPAD8(p, b) VPAD4(p, b##_a); VPAD4(p, b##_b)
#define VPAD16(p, b) VPAD8(p, b##_a); VPAD8(p, b##_b)

struct RTL_CS_E2 { u8 data[40]; };
struct SRWLOCK_E2 { void* ptr; };
struct Vec3_E2 { float x, y, z; };
struct Vec4_E2 { float x, y, z, w; };

struct TraceBoxData_E2
{
    u8      m_pad00[0x428];
    s64     m_nEntCount;     // +0x428
    void*   m_pTraceOwner;   // +0x430
    u64     m_pad438;
    Vec4_E2 m_vMins;         // +0x440
    Vec4_E2 m_vMaxs;         // +0x450
};

struct ITraceBoxSelf_E2
{
    VPAD16(tb, 0);
    VPAD4(tb, 1);
    VPAD1(tb, 20);
    virtual void* GetBspA8() = 0;  // +0xA8 (slot 21)
    virtual u16   GetRootB0() = 0; // +0xB0 (slot 22)
};

struct IDataMgrLock_E2
{
    virtual void Lock() = 0;   // +0x00
    virtual void S01() = 0;
    virtual void Unlock() = 0; // +0x10
};

struct DataMgrItem18_E2
{
    u16   m_wRef;    // +0x00
    u16   m_wGen;    // +0x02
    u32   m_pad04;
    void* m_pObj;    // +0x08
    u16   m_wPrev;   // +0x10
    u16   m_wNext;   // +0x12
    u32   m_pad14;   // total 0x18
};

struct DataMgrObj_E2
{
    void**            m_vtable;    // +0x00
    u64               m_pad08;
    u64               m_nMemUsed;  // +0x10
    DataMgrItem18_E2* m_pItems;    // +0x18
    u8                m_pad20[0x4C];
    s32               m_nMaxItems; // +0x6C
    u8                m_pad70[8];
    u16               m_wList78;   // +0x78
    u16               m_wList7A;   // +0x7A
    u16               m_wList7C;   // +0x7C
};

struct ITexFinish_E2
{
    VPAD16(tf, 0); VPAD16(tf, 1); VPAD16(tf, 2); VPAD16(tf, 3); VPAD16(tf, 4);
    VPAD1(tf, 80); VPAD1(tf, 81); VPAD1(tf, 82);
    virtual void Finish298() = 0; // +0x298 (slot 83)
};

struct IMatRenderCtx_E2
{
    virtual void S00() = 0;
    virtual void Release08() = 0; // +0x08 (slot 1)
    VPAD16(mr, 0); VPAD16(mr, 1); VPAD16(mr, 2); VPAD16(mr, 3); VPAD16(mr, 4);
    VPAD4(mr, 5);
    virtual bool Skip2B0() = 0;   // +0x2B0 (slot 86)
};

struct IMatSysFull_E2
{
    VPAD16(ms, 0);
    VPAD4(ms, 1);
    virtual bool IsReadyA0() = 0; // +0xA0 (slot 20)
    VPAD16(ms, 2); VPAD16(ms, 3); VPAD16(ms, 4); VPAD16(ms, 5); VPAD16(ms, 6);
    VPAD1(ms, 101); VPAD1(ms, 102);
    virtual ITexFinish_E2* FindTex338(const char* name, u8 flag, s32 a, bool b, void* extra) = 0; // +0x338 (slot 103)
    VPAD16(ms, 7); VPAD4(ms, 8); VPAD1(ms, 124); VPAD1(ms, 125);
    virtual IMatRenderCtx_E2* GetRenderCtx3F0() = 0; // +0x3F0 (slot 126)
};

struct LoadTexReq_E2
{
    char           m_szName[0x108]; // +0x00
    void*          m_pExtra108;     // +0x108
    u8             m_bFlag110;      // +0x110
    u8             m_pad111[7];
    ITexFinish_E2** m_ppTexOut;     // +0x118
};

struct IDataCacheClient_E2
{
    virtual void S00() = 0;
    virtual bool Notify08(void* pMsg) = 0; // +0x08
    virtual void Dump10(void* key, void* data, char* buf, s32 len) = 0; // +0x10
};

struct DataCacheTbl_E2
{
    u8         m_pad00[8];
    u8         m_Sub08[0x100]; // +0x08
    RTL_CS_E2* m_pLock108;     // +0x108
};

struct DataCacheNode_E2
{
    void* m_pData00; // +0x00
    u64   m_nSize08; // +0x08
    void* m_pKey10;  // +0x10
    struct { u8 pad[0x60]; IDataCacheClient_E2* pClient; }* m_pSec18; // +0x18
};

struct IStudioRender_E2
{
    VPAD8(sr, 0); VPAD1(sr, 8); VPAD1(sr, 9); VPAD1(sr, 10);
    virtual void Notify58(void* p) = 0; // +0x58 (slot 11)
    VPAD16(sr, 1); VPAD4(sr, 2);
    virtual void Free100(s32 idx) = 0;  // +0x100 (slot 32)
};

struct ModelRdrSlot20_E2
{
    u8    m_pad00[0x10];
    void* m_pData10;   // +0x10
    u32   m_pad18;
    s32   m_nNextFree; // +0x1C (total 0x20)
};

struct ModelRdrObj_E2
{
    u64                m_pad00;
    ModelRdrSlot20_E2* m_pSlots;     // +0x08
    u8                 m_pad10[0x18];
    s32                m_nFirstFree; // +0x28
};

struct ILogBuf_E2
{
    virtual void Reset00() = 0; // +0x00
    u8   m_bMode08;             // +0x08
    char m_szBuf[0x100];        // +0x09
    u8   m_pad109[7];
    u64  m_nLen110;             // +0x110
};

struct IPanel00_E2
{
    virtual void* Get00() = 0; // +0x00
};

struct IVGuiRoot_E2
{
    VPAD16(vg, 0); VPAD16(vg, 1); VPAD16(vg, 2);
    virtual void SetPtr180(void* p) = 0; // +0x180 (slot 48)
    VPAD16(vg, 3); VPAD16(vg, 4); VPAD16(vg, 5); VPAD16(vg, 6); VPAD16(vg, 7);
    VPAD8(vg, 8); VPAD4(vg, 9); VPAD1(vg, 141);
    virtual void SetBool470(bool b) = 0; // +0x470 (slot 142)
    virtual void SetBool478(bool b) = 0; // +0x478 (slot 143)
};

struct EngineVGui51_E2
{
    u8           m_pad00[0x48];
    IPanel00_E2* m_pPanelA; // +0x48
    u8           m_pad50[0x20];
    IPanel00_E2* m_pPanelB; // +0x70
    IVGuiRoot_E2* m_pRoot78; // +0x78
};

struct IMaterial00_E2
{
    virtual const char* GetName00() = 0; // +0x00
};

struct IFileSysCross_E2
{
    VPAD16(fc, 0); VPAD1(fc, 16);
    virtual const char* RelToFull88(const char* rel, const char* pathId, char* out, u64 maxLen, u32 flags, void* p) = 0; // +0x88 (slot 17)
};

struct IShellExec_E2
{
    VPAD16(se, 0); VPAD16(se, 1);
    virtual void ShellExec100(const char* verb, const char* file, const char* params) = 0; // +0x100 (slot 32)
};

struct IDataMgrSec4_E2
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void* GetName10() = 0; // +0x10
    u64 m_pad08;
    u64 m_nMemUsed;                // +0x10
    u64 m_nItemCnt;                // +0x18
    u8  m_pad20[0x40];
    IDataCacheClient_E2* m_pClient60; // +0x60
    struct {
        u8 m_pad00[0xB0];
        volatile long long m_nTotalMem;   // +0xB0
        volatile long long m_nTotalItems; // +0xB8
        u8 m_padC0[0x40];
        u8 m_bFlag100;                    // +0x100
    }* m_pCache68;                 // +0x68
};

struct DataMgrNode4_E2
{
    void*            m_pData00; // +0x00
    u64              m_nSize08; // +0x08
    void*            m_pKey10;  // +0x10
    IDataMgrSec4_E2* m_pSec18;  // +0x18
};

struct DataMgrNotifyMsg_E2
{
    s32   m_nType;    // +0x00
    u32   m_pad04;
    void* m_pSecName; // +0x08
    void* m_pKey;     // +0x10
    void* m_pData;    // +0x18
    u64   m_nSize;    // +0x20
};

struct IBSPFileSys_E2
{
    virtual void S00() = 0;
    virtual u64 Write08(const void* data, u64 len, void* h) = 0; // +0x08
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual u64 Tell28(void* h) = 0;                             // +0x28
};

struct BSPLumpHdr_E2
{
    s32 m_nFileOfs;  // +0x00
    s32 m_nFileLen;  // +0x04
    u64 m_nVersion;  // +0x08
};

struct BSPHeader_E2
{
    u8            m_pad00[0x0C];
    u32           m_nMaxLump; // +0x0C
    BSPLumpHdr_E2 m_Lumps[1]; // +0x10
};

struct IConVarNotify_E2
{
    VPAD8(cn, 0); VPAD4(cn, 1); VPAD1(cn, 12); VPAD1(cn, 13);
    virtual void SetStr70(const char* s) = 0; // +0x70 (slot 14)
    virtual void S15() = 0;
    virtual void SetInt80(s32 val) = 0;       // +0x80 (slot 16)
};

struct MatchSlot_E2
{
    u8  m_bActive;       // +0x00
    u8  m_bAborting;     // +0x01
    u8  m_pad02[0xED0E];
    s32 m_nSearchHandle; // +0xED10
    u8  m_padED14[0xB2C];// total 0xF840
};

struct Datacenter_E2
{
    u8   m_pad00[0x44];
    char m_szName[0x64]; // +0x44
    s32  m_nPing;        // +0xA8
    u8   m_padAC[8];     // total 0xB4
};

struct MDLCache52Item_E2
{
    u8    m_pad00[0x10];
    void* m_pArg10; // +0x10
};

struct MDLCache52Obj_E2
{
    u8                  m_pad00[0x70];
    MDLCache52Item_E2** m_ppItems; // +0x70
    u8                  m_pad78[0x10];
    s32                 m_nCount;  // +0x88
    u8                  m_pad8C[0x24];
    void (*m_pfnCb)(void*);        // +0xB0
};

struct MDLCache41Node_E2
{
    u8  m_pad00[0x20];
    u8* m_pSub20;     // +0x20
    u8  m_Data28[8];  // +0x28
};

struct MDLCache41Entry_E2
{
    u8                 m_pad00[0x10];
    MDLCache41Node_E2* m_pNode; // +0x10 (total 0x18)
};

struct StringPoolAlloc_E2
{
    void* (*m_pfnAlloc)(StringPoolAlloc_E2* self, u64 size, s32 align);
};

struct IPrecacheNode_E2
{
    virtual void Uncache00(void* pCtx, s32 flags) = 0; // +0x00
    u64               m_pad08;
    IPrecacheNode_E2* m_pNext;                         // +0x10
};

struct PrecacheSys_E2
{
    u64               m_pad00;
    IPrecacheNode_E2* m_pLists[4]; // +0x08
};

struct RefArrayAlloc_E2
{
    u64 m_pad00;
    void (*m_pfnFree)(RefArrayAlloc_E2* self, void* p); // +0x08
};

struct ITraceEnum_E2
{
    virtual void S00() = 0;
    virtual void Enum08(void* pEnt) = 0; // +0x08
};

struct TraceEntPair_E2
{
    void* m_pEnt00; // +0x00
    void* m_pObj08; // +0x08
};

struct TraceEntList_E2
{
    u64              m_pad00;
    TraceEntPair_E2* m_pEnts;   // +0x08
    u8               m_pad10[0x418];
    s64              m_nCount;  // +0x428
};

struct IModelListener_E2
{
    VPAD8(ml, 0); VPAD4(ml, 1); VPAD1(ml, 12);
    virtual void Notify68() = 0; // +0x68 (slot 13)
};

struct ModelLdrFlagObj_E2
{
    u8   m_pad00[0x1B8];
    struct { IModelListener_E2* pListener; u8 pad[0x18]; }* m_pListeners; // +0x1B8
    u32  m_nListenerCount; // +0x1C0
};

struct ModelLdrDesc_E2
{
    u8  m_pad00[0x108];
    u32 m_nFlags; // +0x108
};

struct IDestroy00_E2
{
    virtual void Destroy00(s32 flags) = 0; // +0x00
};

struct NetStrTblCont_E2
{
    u8              m_pad00[0x18];
    IDestroy00_E2** m_ppTables; // +0x18
    u8              m_pad20[0x10];
    s32             m_nCount;   // +0x30
};

struct IMDLCacheRdr_E2
{
    VPAD8(mc, 0); VPAD4(mc, 1); VPAD1(mc, 12);
    virtual void* GetStudio68(u16 h, s32 flag) = 0; // +0x68 (slot 13)
};

struct IBinkTex_E2
{
    VPAD16(bt, 0); VPAD1(bt, 16);
    virtual void Clear88(s32 a, s32 b, s32 c) = 0; // +0x88 (slot 17)
};

struct BinkSeekObj_E2
{
    u8           m_pad00[0x10];
    IBinkTex_E2* m_pTex[4];   // +0x10..+0x28
    u8*          m_pBink30;   // +0x30
    u8           m_pad38[0x130];
    RTL_CS_E2    m_Lock168;   // +0x168
};

struct ConVarInt_E2
{
    u8  m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

extern "C" {
extern void Trace_EnumLeavesBox_E2(void* pBsp, u16 root, Vec4_E2* pBox, s32 flags, TraceBoxData_E2* pData);

extern SRWLOCK_E2      g_MatTexLock_E2;
extern IMatSysFull_E2* g_pMatSys_E2;
extern void (*g_pfnAcquireSRW_E2)(SRWLOCK_E2*);
extern void (*g_pfnReleaseSRW_E2)(SRWLOCK_E2*);

extern void (*g_pfnEnterCS_E2)(RTL_CS_E2*);
extern void (*g_pfnLeaveCS_E2)(RTL_CS_E2*);
extern DataCacheNode_E2* DataCache_FindItem_E2(void* pSub, void* handle);

extern IStudioRender_E2* g_pStudioRender_E2;
extern void ModelRdr_FreeSlot_E2(void* pSub, s32 idx);
extern void SizedDelete_E2(void* p, u64 sz);

extern void LogBuf_VFormat_E2(char* dst, s32 size, u8 mode, const char* fmt, void* args);

extern IFileSysCross_E2* g_pFileSysCross_E2;
extern IShellExec_E2*    g_pShellExec_E2;
extern IMaterial00_E2*   GetMaterialAtCrossHair_E2();
extern void V_snprintf_E2(char* dst, s32 size, const char* fmt, ...);

extern RTL_CS_E2        g_DataMgrPoolLock_E2;
extern DataMgrNode4_E2* g_pDataMgrFreeHead_E2;
extern s32              g_nDataMgrAllocCnt_E2;

extern s32            g_BSPLumpFlags_E2[1];
extern BSPHeader_E2*  g_pBSPHeader_E2;
extern IBSPFileSys_E2* g_pBSPFileSys_E2;
extern void*          g_hBSPFile_E2;
extern void Error_E2(const char* fmt, ...);
extern void BSP_AlignWrite_E2(void* hFile, s32 align, u64 pos);

extern IConVarNotify_E2* g_pMatchNotifyA_E2;
extern IConVarNotify_E2* g_pMatchNotifyB_E2;
extern u16               g_wMatchReset_E2;
extern u8                g_MatchSearchStatus_E2[0x1C4];
extern MatchSlot_E2      g_MatchSlots_E2[0x82];
extern void Party_UpdatePartySearchStatus_E2(void* p);
extern void Matchmaking_AbortSearchHandle_E2(s32 h);

extern Datacenter_E2     g_Datacenters_E2[1];
extern float Datacenters_GetPacketLoss_E2(s32 idx);
extern u8                g_bDatacenterState_E2;
extern s32               g_nDatacenterBestA_E2;
extern s32               g_nDatacenterBestB_E2;
extern IConVarNotify_E2* g_pCvarDatacenterA_E2;
extern IConVarNotify_E2* g_pCvarDatacenterB_E2;

extern void Studio_DrawDirect_E2(void* pCtx, s32 a, void* b, u32 flags);
extern void Studio_DrawDeferred_E2(void* self, void* pCtx, s32 a, void* b);

extern RTL_CS_E2            g_MDLCacheLock_E2;
extern u8                   g_bMDLCacheActive_E2;
extern MDLCache41Entry_E2*  g_pMDLCacheEntries_E2;

extern void RefPair_Release_E2(void* p);

extern ConVarInt_E2*    g_pCvarStudioDraw_E2;
extern IMDLCacheRdr_E2* g_pMDLCacheRdr_E2;
extern void Studio_DrawFallback_E2(void* self);
extern void Studio_DrawSubmit_E2(s32 a, void* b, u16 c, void* d, void* e, void* f, void* g, void* h, float i, s32 j);

extern void (*g_pfnBinkGoto_E2)(void* hBink, s32 frame, s32 flags);
extern void Bink_UpdateTextures_E2(BinkSeekObj_E2* self);
}


// @decomp va=0x140471790 symbol=DataManager_SetEntry status=cleaned name=sub_140471790 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 DataManager_SetEntry(DataMgrObj_E2* self, u16 idx, void* pObj, u64 nSize)
{
    reinterpret_cast<IDataMgrLock_E2*>(self)->Lock();
    self->m_pItems[idx].m_pObj = pObj;
    self->m_nMemUsed += nSize;
    u16 gen = self->m_pItems[idx].m_wGen;
    reinterpret_cast<IDataMgrLock_E2*>(self)->Unlock();
    return (static_cast<u64>(gen) << 16) | static_cast<u16>(idx + 1);
}











// @decomp va=0x140246150 symbol=Datacenters_SelectBest status=cleaned name=sub_140246150 subsys=engine_core
extern "C" DECOMP_NOINLINE void Datacenters_SelectBest(s32 idx)
{
    if (g_Datacenters_E2[idx].m_nPing < 0)
        return;
    if (_mm_cvtss_si32(_mm_set_ss(Datacenters_GetPacketLoss_E2(idx) * 100.0f)) < 0)
        return;
    g_bDatacenterState_E2 = 5;
    g_nDatacenterBestA_E2 = idx;
    g_pCvarDatacenterA_E2->SetStr70(g_Datacenters_E2[idx].m_szName);
    g_nDatacenterBestB_E2 = idx;
    g_pCvarDatacenterB_E2->SetStr70(g_Datacenters_E2[idx].m_szName);
}

// @decomp va=0x14027b390 symbol=Studio_DrawModelWithCtx status=cleaned name=sub_14027b390 subsys=engine_core
extern "C" DECOMP_NOINLINE void Studio_DrawModelWithCtx(void* self, s32 a, void* b, u32 flags)
{
    IMatRenderCtx_E2* pCtx = g_pMatSys_E2->GetRenderCtx3F0();
    if (flags & 0x2C000000u)
        Studio_DrawDirect_E2(pCtx, a, b, flags);
    else
        Studio_DrawDeferred_E2(self, pCtx, a, b);
    if (pCtx)
        pCtx->Release08();
}







// @decomp va=0x1404505f0 symbol=Studio_RenderDispatch status=cleaned name=sub_1404505f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Studio_RenderDispatch(
    void* self, s32 a, u16 hModel, void* pMat, void* pArg5, void* pArg6, void* pArg7, IMatRenderCtx_E2* pCtx, float flScale, s32 nFlag)
{
    if (!pCtx)
        return;
    if (pCtx->Skip2B0())
        return;
    if (g_pCvarStudioDraw_E2->m_nValue == 0)
    {
        Studio_DrawFallback_E2(self);
        return;
    }
    void* pStudio = g_pMDLCacheRdr_E2->GetStudio68(hModel, 0);
    Studio_DrawSubmit_E2(a, pStudio, hModel, pMat, pArg5, pArg6, pArg7, pCtx, flScale, nFlag);
}



// ============================================================================
// Batch F3: Cbuf, Job Launching, Studio Draw, Collideable & Startup Init
// ============================================================================

#define VP1_F3(p, i) virtual void p##_##i() = 0
#define VP4_F3(p, b) VP1_F3(p, b##_0); VP1_F3(p, b##_1); VP1_F3(p, b##_2); VP1_F3(p, b##_3)
#define VP8_F3(p, b) VP4_F3(p, b##_a); VP4_F3(p, b##_b)
#define VP16_F3(p, b) VP8_F3(p, b##_a); VP8_F3(p, b##_b)

struct IRandGen18_F3
{
    VP1_F3(rg, 0); VP1_F3(rg, 1); VP1_F3(rg, 2);
    virtual s32 RandomInt18(s32 lo, s32 hi) = 0; // +0x18 (3)
};

struct IMatCtx5A8_F3
{
    VP1_F3(mc, 0);
    virtual void Release08() = 0; // +0x08 (1)
    VP16_F3(mc, 2); VP16_F3(mc, 18); VP16_F3(mc, 34); VP16_F3(mc, 50); VP16_F3(mc, 66);
    VP16_F3(mc, 82); VP16_F3(mc, 98); VP16_F3(mc, 114); VP16_F3(mc, 130); VP16_F3(mc, 146);
    VP16_F3(mc, 162); VP1_F3(mc, 178); VP1_F3(mc, 179); VP1_F3(mc, 180);
    virtual void DrawBatch5A8(u32 count, u8* pA, u32 countB, u8* pB, u32 val) = 0; // +0x5A8 (181)
};

struct IMatSys3F0_F3
{
    VP16_F3(ms, 0); VP16_F3(ms, 16); VP16_F3(ms, 32); VP16_F3(ms, 48);
    VP16_F3(ms, 64); VP16_F3(ms, 80); VP16_F3(ms, 96); VP8_F3(ms, 112); VP4_F3(ms, 120); VP1_F3(ms, 124); VP1_F3(ms, 125);
    virtual IMatCtx5A8_F3* GetRenderCtx3F0() = 0; // +0x3F0 (126)
};

struct ICmdLine58_F3
{
    VP8_F3(cl, 0); VP1_F3(cl, 8); VP1_F3(cl, 9); VP1_F3(cl, 10);
    virtual s32 CheckParm58(const char* pszKey) = 0; // +0x58 (11)
};

struct Vec3_F3 { float x, y, z; };
struct Mat3x4_F3 { float m[3][4]; };

struct ICollideableBnd_F3
{
    VP1_F3(cb, 0);
    virtual const Vec3_F3* OBBMins08() = 0;       // +0x08 (1)
    virtual const Vec3_F3* OBBMaxs10() = 0;       // +0x10 (2)
    VP8_F3(cb, 3); VP4_F3(cb, 11);
    virtual const Vec3_F3* GetOrigin78() = 0;     // +0x78 (15)
    VP1_F3(cb, 16);
    virtual const Mat3x4_F3* GetMatrix88(Mat3x4_F3* pTmp) = 0; // +0x88 (17)
    virtual s32 GetSolid90() = 0;                 // +0x90 (18)
    virtual u32 GetSolidFlags98() = 0;            // +0x98 (19)
    VP4_F3(cb, 20); VP1_F3(cb, 24);
    virtual void WorldSpaceBoundsC8(Vec3_F3* pMin, Vec3_F3* pMax) = 0; // +0xC8 (25)
};

struct ICollideableTrace_F3
{
    VP16_F3(ct, 0); VP1_F3(ct, 16); VP1_F3(ct, 17);
    virtual s32 GetSolid90() = 0;      // +0x90 (18)
    virtual u32 GetSolidFlags98() = 0; // +0x98 (19)
};

struct ITraceHelper_F3
{
    VP16_F3(th, 0); VP1_F3(th, 16); VP1_F3(th, 17);
    virtual ICollideableTrace_F3* GetCollideable90(void* pEnt) = 0; // +0x90 (18)
};

struct TraceListPair_F3
{
    void*                 m_pEnt;
    ICollideableTrace_F3* m_pCol;
};

struct TraceListVec_F3
{
    TraceListPair_F3* m_pData;   // +0x00
    s64               m_nAlloc;  // +0x08
    u8                m_pad10[0x410];
    s64               m_nCount;  // +0x420
};

struct TraceListData_F3
{
    void*           m_vtable;    // +0x00
    TraceListVec_F3 m_Vec08;     // +0x08
    ITraceHelper_F3* m_pHelper;  // +0x430
};

struct CbufVec_F3
{
    s32* m_pData;  // +0x00
    s64  m_nAlloc; // +0x08
    u64  m_nGrow;  // +0x10
    s32  m_nCount; // +0x18
};

struct CbufSlot_F3
{
    u8 m_data[0x2698];
};

struct StudioDrawEntry_F3
{
    u8  m_pad00[0x0C];
    u32 m_nStartA;  // +0x0C
    u32 m_nEndA;    // +0x10
    u32 m_nStartB;  // +0x14
    u32 m_nEndB;    // +0x18
    u32 m_nVal1C;   // +0x1C (stride 0x20)
};

struct StudioDrawBatch_F3
{
    StudioDrawEntry_F3 m_Entries[0x400]; // +0x00..+0x7FFF
    u8                 m_Extra8000[0x10000];
    u32                m_nCount18000;    // +0x18000
    u32                m_pad18004;
    u8*                m_pData18008;     // +0x18008
};

struct SendProxyItem_F3
{
    u32   m_pad00;
    s32   m_nOffset04; // +0x04
    u8    m_pad08[0x18];
    void* m_pChild20;  // +0x20
    u8    m_pad28[0x28];
    void (*m_pfnProxy50)(SendProxyItem_F3* pItem, void** ppOut, u8* pBase, s32 idx); // +0x50
};

struct SendNode_F3
{
    s32              m_nId00;        // +0x00
    u8               m_pad04[0x14];
    SendProxyItem_F3* m_ppItems18[1];// +0x18
    u8               m_pad20[0x498];
    s32              m_nCount4B8;    // +0x4B8
};

struct SendCollectSlot_F3
{
    u8    m_bActive; // +0x00
    u8    m_pad01[7];
    void* m_pPtr08;  // +0x08
    void* m_pNode10; // +0x10 (total 0x18)
};

struct Struct24_F3
{
    u64 a, b, c;
};

struct StaticJobSlot24_F3
{
    u8* m_pBuf00; // +0x00
    u32 m_hJob08; // +0x08
    u32 m_n0C;    // +0x0C
    u32 m_n10;    // +0x10
    u8  m_b14;    // +0x14
    u8  m_pad15[3]; // total 0x18
};

struct StaticJobCtx_F3
{
    u8                 m_pad00[0x1005C];
    u32                m_nBase1005C;    // +0x1005C
    u8                 m_pad10060[0x8030];
    StaticJobSlot24_F3 m_Slots[4];      // +0x18090 (0x1006 * 3 * 8 = 0x18090!)
};

struct WorldVisJob_F3
{
    void* m_pBuf00;  // +0x00
    u32   m_hDep08;  // +0x08
    u32   m_hSelf0C; // +0x0C
};

struct WorldVisRoot_F3
{
    u8  m_pad00[0x20];
    u32 m_nCount20; // +0x20
};

struct VisZone50_F3
{
    u8 m_bFlags00;
    u8 m_pad01[0x4F]; // total 0x50
};

struct JTJob64_F3
{
    void*        m_pArg00;
    void*        m_pfn08;
    u8           m_nType10;
    u8           m_bFlag11;
    u16          m_w12;
    volatile s32 m_nRef14;
    u32          m_hParent18;
    u32          m_n1C;
    u64          m_nGen20;
    u64          m_n28;
    u64          m_n30;
    u32          m_n38;
    u32          m_n3C;
};
static_assert(sizeof(JTJob64_F3) == 0x40, "JTJob64_F3");

extern IMatSys3F0_F3* g_pStudioMatSys_F3;

extern "C" {
extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern __declspec(dllimport) s32  __stdcall BCryptOpenAlgorithmProvider(void** phAlg, const wchar_t* pszAlgId, const wchar_t* pszImpl, u32 dwFlags);
extern __declspec(dllimport) s32  __stdcall BCryptGenRandom(void* hAlg, void* pbBuf, u32 cbBuf, u32 dwFlags);

extern CbufVec_F3  g_CbufMarkers_F3;
extern u8          g_RandGenObj_F3[64];
extern void        CbufVec_Grow_F3(CbufVec_F3* pVec, s64 delta);
extern s32         V_snprintf_F3(char* dst, s32 cap, const char* fmt, ...);
extern u8          g_CbufCS_F3[40];
extern CbufSlot_F3 g_CbufSlots_F3[4];
extern void        Cbuf_InsertText_F3(CbufSlot_F3* pSlot, const char* pszText, s32 a, s32 b);

extern void* (*g_pfnAllocA8_F3)(u64 sz, u8 tag);
extern u8    g_nJobTypeA_F3;
extern u32   JT_AllocateJob_F3();
extern void  StaticJob_Fn0_F3();
extern void  StaticJob_Fn1_F3();
extern void  StaticJob_Fn2_F3();
extern u32   JT_SubmitWithDeps_F3(u8 type, u32 parent, void* pfn, void* pArg, s32 nDeps, u32* pDeps, u32 hJob, void* pJob, u8 flag);
extern JTJob64_F3 g_JTJobs_F3[4096];

extern WorldVisRoot_F3* g_pWorldVis_F3;
extern u32              g_nVisMask_F3;
extern VisZone50_F3     g_VisZones_F3[32];
extern void             Vis_ProcessZone_F3(s32 zero, VisZone50_F3* pZone, u32 bit, void* pBuf);
extern void             Vis_FinishDirect_F3(void* pBuf);
extern u8               g_nVisJobType_F3;
extern void             JT_FinishJob_F3(u32 h, JTJob64_F3* pJob);

extern u32  JT_TryAllocJob_F3();
extern void JT_QueueJob_F3(u8 type, u32 hJob);
extern void JT_WakeWorkers_F3(u8 type, u64 count);

extern void TraceListVec_Grow_F3(TraceListVec_F3* pVec, s64 delta);
extern void ExpandBoundsToCylinder_F3(Vec3_F3* pMin, Vec3_F3* pMax);

extern void*       g_hRngAlg_F3;
extern void        Engine_Error_F3(const char* fmt, ...);
extern u8          g_RngCS_F3[40];
extern u32         g_nRngSeed_F3;
extern u8          g_LangCS_F3[40];
extern const char* EbisuSDK_GetLanguage_F3();
extern const char* g_pszLang_F3;
extern char        g_szDCFile_F3[0x80];
extern Struct24_F3* GetDefaultDC_F3();
extern Struct24_F3 g_DefaultDC_F3;
extern u8          g_bCmdLineInit_F3;
extern u8          g_CmdLineObj_F3[64];
extern u8          g_bPartyDedi_F3;
extern u8          g_bTrainDedi_F3;
extern u8          g_bStageDedi_F3;
extern u8          g_bRangeDedi_F3;
}










// ============================================================================
// Batch I1: Low-Branch Straight-Line Engine Functions & Clone Probe
// ============================================================================

#define VP1_I1(p, i) virtual void p##_##i() = 0
#define VP4_I1(p, b) VP1_I1(p, b##_0); VP1_I1(p, b##_1); VP1_I1(p, b##_2); VP1_I1(p, b##_3)
#define VP8_I1(p, b) VP4_I1(p, b##_a); VP4_I1(p, b##_b)
#define VP16_I1(p, b) VP8_I1(p, b##_a); VP8_I1(p, b##_b)

struct PoolBucket96_I1
{
    u8  m_pad00[0x54];
    s32 m_nVal54;      // +0x54 (first at 0x3E0 + 0x54 = 0x434)
    u8  m_pad58[8];    // total 0x60
};
static_assert(sizeof(PoolBucket96_I1) == 0x60, "PoolBucket96_I1");

struct PoolStats_I1
{
    u8              m_pad00[0x3E0];
    PoolBucket96_I1 m_Buckets[34]; // 0x3E0 + 0x54 = 0x434 .. 0x1094
};

struct IMemAlloc28_I1
{
    VP4_I1(ma, 0); VP1_I1(ma, 4);
    virtual void Free28(void* p) = 0; // +0x28 (5)
};

struct OomSink_I1
{
    void* m_pFile; // +0x00
    u8    m_bA;    // +0x08
    u8    m_bB;    // +0x09
    u8    m_pad[6];
};

struct ProcessMemCounters_I1
{
    u8  m_pad00[0x10];
    u64 m_WorkingSet10;   // +0x10 (+0x50 from rsp)
    u8  m_pad18[0x30];
    u64 m_PagefileUsage48;// +0x48 (+0x88 from rsp)
};
static_assert(sizeof(ProcessMemCounters_I1) == 0x50, "ProcessMemCounters_I1");

struct DataCacheListEntry10_I1
{
    u16 m_wHead00;
    u16 m_wTail02;
    u16 m_wCount04;
    u16 m_pad06;
    u16 m_pad08;
};
static_assert(sizeof(DataCacheListEntry10_I1) == 0x0A, "DataCacheListEntry10_I1");

struct DataCacheCtorObj_I1
{
    void*                    m_pVtbl00;   // +0x00
    u64                      m_nMax08;    // +0x08
    u64                      m_nCur10;    // +0x10
    void*                    m_pMem18;    // +0x18
    u64                      m_nAlloc20;  // +0x20
    u64                      m_nGrow28;   // +0x28
    DataCacheListEntry10_I1* m_pLists30;  // +0x30
    u64                      m_nLAlloc38; // +0x38
    u64                      m_nLGrow40;  // +0x40
    u32                      m_nVal48;    // +0x48
    u32                      m_nVal4C;    // +0x4C
    u32                      m_nVal50;    // +0x50
    u32                      m_pad54;
    void*                    m_pDbg58;    // +0x58
    u64                      m_nVal60;    // +0x60
    u64                      m_nVal68;    // +0x68
    void*                    m_pDbg70;    // +0x70
    u16                      m_wListA78;  // +0x78
    u16                      m_wListB7A;  // +0x7A
    u16                      m_wListC7C;  // +0x7C
    u16                      m_wFlags7E;  // +0x7E
};

struct BikChannel_I1
{
    u32  m_nIdx00;
    char m_szName04[0x104];
    u8   m_pad108[0x6A8]; // total 0x7B0
};
static_assert(sizeof(BikChannel_I1) == 0x7B0, "BikChannel_I1");

struct BikObj_I1
{
    u8            m_pad00[0x88];
    BikChannel_I1 m_Channels[10]; // +0x88
};

struct BikTexDesc_I1
{
    u64         m_n00;     // +0x00
    const char* m_pszName08; // +0x08
    u32         m_n10;     // +0x10
    u16         m_pad14;
    u16         m_w16;     // +0x16
    u32         m_n18;     // +0x18
    u16         m_w1C;     // +0x1C
    u16         m_pad1E;
    u8          m_b20;     // +0x20
    u16         m_w21;     // +0x21 (unaligned!)
    u8          m_pad23[0x14D];
    u8          m_b170;    // +0x170
    u8          m_pad171[7];
};

struct Color_I1
{
    u32 m_rgba;
    Color_I1() {}
    Color_I1(u32 v) : m_rgba(v) {}
};

struct IScheme_I1
{
    VP1_I1(sc, 0); VP1_I1(sc, 1);
    virtual void* GetBorder10(const char* pszName) = 0;              // +0x10 (2)
    virtual u32   GetFont18(const char* pszName, bool bProp) = 0;    // +0x18 (3)
};

struct IVGuiChild_I1
{
    VP16_I1(vc, 0); VP16_I1(vc, 16); VP16_I1(vc, 32); VP16_I1(vc, 48); VP1_I1(vc, 64); VP1_I1(vc, 65);
    virtual void SetBgColor210(u32 col) = 0; // +0x210 (66)
};

struct IVGuiTree_I1
{
    VP16_I1(vt, 0); VP8_I1(vt, 16); VP1_I1(vt, 24); VP1_I1(vt, 25); VP1_I1(vt, 26);
    virtual bool IsPropD8() = 0;                                                       // +0xD8 (27)
    VP16_I1(vt, 28); VP16_I1(vt, 44); VP4_I1(vt, 60); VP1_I1(vt, 64); VP1_I1(vt, 65);
    virtual void SetBgColor210(Color_I1 col) = 0;                                      // +0x210 (66)
    VP4_I1(vt, 67); VP1_I1(vt, 71); VP1_I1(vt, 72); VP1_I1(vt, 73);
    virtual void SetBorder250(void* pBorder) = 0;                                      // +0x250 (74)
    VP1_I1(vt, 75); VP1_I1(vt, 76);
    virtual void SetPaintBg268(bool b) = 0;                                            // +0x268 (77)
    VP8_I1(vt, 78); VP4_I1(vt, 86); VP1_I1(vt, 90); VP1_I1(vt, 91);
    virtual Color_I1 GetSchemeColor2E0(const char* pszName, Color_I1 def, IScheme_I1* pScheme) = 0; // +0x2E0 (92)
    virtual Color_I1 GetSchemeColor2E8(const char* pszName, IScheme_I1* pScheme) = 0;  // +0x2E8 (93)
    VP16_I1(vt, 94); VP16_I1(vt, 110); VP16_I1(vt, 126); VP16_I1(vt, 142);
    VP16_I1(vt, 158); VP16_I1(vt, 174); VP16_I1(vt, 190); VP16_I1(vt, 206);
    VP16_I1(vt, 222); VP8_I1(vt, 238); VP1_I1(vt, 246); VP1_I1(vt, 247); VP1_I1(vt, 248);
    virtual void SetFont7C8(u32 hFont) = 0;                                            // +0x7C8 (249)
    u8             m_pad08[0xDC];
    u32            m_nBgColE4;   // +0xE4
    u8             m_padE8[0x228];
    IVGuiChild_I1* m_pChild310;  // +0x310
};

struct IMatSys1C8_I1
{
    VP16_I1(ms, 0); VP16_I1(ms, 16); VP16_I1(ms, 32); VP8_I1(ms, 48); VP1_I1(ms, 56);
    virtual void GetBackBufferDim1C8(s32& w, s32& h) = 0; // +0x1C8 (57)
};

struct IVGuiPanel270_I1
{
    virtual void* GetVPanel00() = 0;               // +0x00 (0)
    VP16_I1(vp, 1); VP16_I1(vp, 17); VP4_I1(vp, 33); VP1_I1(vp, 37);
    virtual void SetVisible130(bool b) = 0;        // +0x130 (38)
    VP16_I1(vp, 39); VP8_I1(vp, 55); VP4_I1(vp, 63); VP1_I1(vp, 67);
    virtual void SetMouseInput220(s32 b) = 0;      // +0x220 (68)
    VP4_I1(vp, 69); VP1_I1(vp, 73); VP1_I1(vp, 74); VP1_I1(vp, 75);
    virtual void SetPaintBorder260(bool b) = 0;    // +0x260 (76)
    virtual void SetPaintBg268(bool b) = 0;        // +0x268 (77)
    virtual void SetPostChild270(bool b) = 0;      // +0x270 (78)
};

struct IVGuiSurface88_I1
{
    VP16_I1(vs, 0); VP1_I1(vs, 16);
    virtual void SetZPos88(void* pVPanel, s32 z) = 0; // +0x88 (17)
};

struct NetDtorObj_I1
{
    void* m_pVtbl00;           // +0x00
    u8    m_pad08[0x78];
    void* m_pPtr80;            // +0x80
    u16   m_w88;               // +0x88
    u8    m_pad8A[2];
    u32   m_n8C;               // +0x8C
    u32   m_n90;               // +0x90
    u32   m_n94;               // +0x94
    u32   m_n98;               // +0x98
    s32   m_n9C;               // +0x9C
    s32   m_nA0;               // +0xA0
    s32   m_nA4;               // +0xA4
    u8    m_padA8[8];
    u64   m_qB0;               // +0xB0
    u64   m_qB8;               // +0xB8
    u64   m_qC0;               // +0xC0
    u8    m_BufC8[0x1800];     // +0xC8
    u8    m_b18C8;             // +0x18C8
    u8    m_pad18C9[0x3F];
    u8    m_Buf1908[0x300];    // +0x1908
    void* m_pBuf1C08;          // +0x1C08
    u8    m_b1C10;             // +0x1C10
};
static_assert(offsetof(NetDtorObj_I1, m_Buf1908) == 0x1908, "NetDtorObj_I1");
static_assert(offsetof(NetDtorObj_I1, m_pBuf1C08) == 0x1C08, "NetDtorObj_I1");

struct MDLCacheUnlinkNode_I1
{
    u8                     m_pad00[0x870];
    void*                  m_pOwner870;  // +0x870
    MDLCacheUnlinkNode_I1* m_pPrev878;   // +0x878
    MDLCacheUnlinkNode_I1* m_pNext880;   // +0x880
    u16                    m_wHandle888; // +0x888
};

struct MDLCacheUnlinkEntry_I1
{
    u8                     m_pad00[0x58];
    MDLCacheUnlinkNode_I1* m_pHead58;    // +0x58
    u8                     m_pad60[0x20];
    u8                     m_Lock80[0x18]; // +0x80
};

struct MDLCacheSlot24_I1
{
    u64                     m_pad00;
    u64                     m_pad08;
    MDLCacheUnlinkEntry_I1* m_pEntry10;  // +0x10
};

extern IMemAlloc28_I1*    g_pMemAlloc_I1;
extern IMatSys1C8_I1*     g_pMatSys_I1;
extern IVGuiSurface88_I1* g_pVGuiPanel_I1;

extern "C" {
extern __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern __declspec(dllimport) s32   __stdcall K32GetProcessMemoryInfo(void* hProc, void* pPmc, u32 cb);
extern __declspec(dllimport) u32   __stdcall GetCurrentProcessId();
extern __declspec(dllimport) void  __stdcall BinkSetMemory(void* (*pAlloc)(u64), void (*pFree)(void*));

extern IMemAlloc28_I1* CreateGlobalMemAlloc_I1();
extern void*           g_pReserveBlock_I1;
extern u64             g_nOomSize_I1;
extern u64             Time64_I1(void* p);
extern const char*     GetPrefix_I1();
extern s32             Sprintf_I1(char* dst, const char* fmt, ...);
extern void*           Fopen_I1(const char* path, const char* mode);
extern void            LogSink_Printf_I1(void* pSink, const char* fmt, ...);
extern void            Mem_DumpSummary_I1(void* pSink);
extern s32             Fclose_I1(void* fp);
extern s32             FormatCmd_I1(char* dst, const char* fmt, ...);
extern void            LaunchCrashMsg_I1(const char* cmd);

extern void*           g_DataCacheVtbl_I1[];
extern u16             DataCache_AllocListHead_I1(void* pSub, u16 invalid);

extern void*           BinkAlloc_I1(u64 sz);
extern void            BinkFree_I1(void* p);
extern u8              g_BinkBlankTex_I1[0x178];
extern u8              g_BinkFmt_I1[16];
extern void (*g_pfnCreateTex_I1)(void* pDesc, void* pFmt, s64 neg1, void* pPair);

extern void            VGuiTree_BaseApplyScheme_I1(IVGuiTree_I1* self, IScheme_I1* pScheme);
extern void            VGuiPanel_SetBounds_I1(IVGuiPanel270_I1* pPanel, s32 x, s32 y, s32 w, s32 h);

extern void*           g_NetDtorVtbl_I1[];

extern u8              g_ArrA_I1[0x1F0480];
extern u8              g_ArrB_I1[0x7800];
extern u64             g_nBitCount_I1;
extern u64             g_BitMasks_I1[4];
extern u8              g_BitItems_I1[256 * 0x68];
extern void            BitItem_Cleanup_I1(void* pItem);

extern u8              g_MDLCacheCS_I1[40];
extern MDLCacheSlot24_I1* g_pMDLCacheSlots_I1;
extern void            MDL_Lock80_I1(void* pLock);
extern void            MDL_Unlock80_I1(void* pLock);

extern void*           g_UtlMemPtr_I1;
extern s64             g_UtlMemAlloc_I1;
extern s64             g_UtlMemGrow_I1;
}

// ============================================================================
// Batch P2: Spatial Queries, ClientCmd, RingBuffers, OutOfBandPrintf & Cache
// ============================================================================

struct SpatialQueryBufA_P2
{
    u8    m_pad00[0x1C70];
    u8    m_Sub1C70[0x1A50];
    void* m_pArg36C0;       // at rsp+0x36F0 (0x30 + 0x36C0)
    u8    m_pad36C8[0x0C];
    u32   m_nCount36D4;     // at rsp+0x3704
    void* m_pItems36D8[1];  // at rsp+0x3708
    u8    m_padEnd[0xD320 - 0x36E0];
};
static_assert(sizeof(SpatialQueryBufA_P2) == 0xD320, "SpatialQueryBufA_P2");

struct SpatialQueryBufB_P2
{
    u8  m_pad00[0x1C70];
    u8  m_Sub1C70[0x1A4C];
    u16 m_wArg36BC;        // at rsp+0x36EC (0x30 + 0x36BC)
    u8  m_pad36BE[0x0E];
    u32 m_nCount36CC;      // at rsp+0x36FC
    u16 m_wItems36D0[1];   // at rsp+0x3700
    u8  m_padEnd[0x76D0 - 0x36D4];
};
static_assert(sizeof(SpatialQueryBufB_P2) == 0x76D0, "SpatialQueryBufB_P2");

struct ISpatialCbA_P2
{
    VPAD16(sa, 0); VPAD16(sa, 16); VPAD16(sa, 32); VPAD16(sa, 48);
    VPAD16(sa, 64); VPAD1(sa, 80);
    virtual void Notify288(void* pItem, void* pArg) = 0; // +0x288 (81)
};

struct ISpatialCbB_P2
{
    VPAD4(sb, 0);
    virtual void Notify20(u16 item, u16 arg) = 0; // +0x20 (4)
};

struct JobBufObj_P2
{
    u8    m_pad00[0x18004];
    u8    m_bFlag18004;
    u8    m_pad18005[3];
    void* m_pBufA18008;
    void* m_pBufB18010;
    u32   m_nCap18018;
    u32   m_pad1801C;
};
static_assert(sizeof(JobBufObj_P2) == 0x18020, "JobBufObj_P2");

struct JobSlotTable_P2
{
    u8           m_pad00[0x10060];
    JobBufObj_P2* m_Slots[1][3]; // stride 0x18
};

struct CCommandTok_P2
{
    s32   m_n00;
    s32   m_n04;
    void* m_p08;
    u8    m_b10;
    u8    m_pad11[0x5F7]; // total 0x608
};

struct IMemAlloc08_P2
{
    virtual void  S00() = 0;
    virtual void* Alloc08(u64 sz) = 0; // +0x08
};

struct CmdLineObj_P2
{
    u8    m_pad00[0x28];
    s32   m_nArgc28;
    u32   m_pad2C;
    char* m_ppArgv30[256];
};

struct DataCacheSec10_P2
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void Notify28(s32 zero, s32 one) = 0; // +0x28 (5)
    void*               m_pSub08;       // +0x08
    u8                  m_pad10[0x10];
    s64                 m_nLocked20;    // +0x20
    s64                 m_nLockCnt28;   // +0x28
    u8                  m_pad30[0x38];
    u8*                 m_pParent68;    // +0x68
    u8                  m_pad70[0x10];
    void*               m_pLock80;      // +0x80
};

extern "C" {
extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

extern void           Spatial_InitA_P2(SpatialQueryBufA_P2* pBuf, void* pArg);
extern void           Spatial_InitB_P2(SpatialQueryBufB_P2* pBuf, u16 hArg);
extern u8             g_SpatialRootA_P2[16];
extern u8             g_SpatialRootB_P2[16];
extern void           Spatial_Query_P2(void* pRoot, s32 two, void** ppSub, s32 flag, void* pBuf);
extern ISpatialCbA_P2* g_pSpatialCbA_P2;
extern ISpatialCbB_P2* g_pSpatialCbB_P2;

extern JobBufObj_P2*  g_pSharedJobBuf_P2;
extern void* (*g_pfnAllocAligned_P2)(void* pAlloc, u64 sz, u32 align);

extern u8             g_bBreakSetInit_P2;
extern u8             g_BreakSet_P2[0x100];
extern void           CCommand_Tokenize_P2(CCommandTok_P2* pCmd, const char* pszStr);
extern void           Cmd_ForwardToServer_P2(CCommandTok_P2* pCmd);

extern s32            g_nRingIdxA_P2;
extern char           g_RingBufsA_P2[8][0x200];
extern s32            g_nRingIdxB_P2;
extern char           g_RingBufsB_P2[8][0x200];
extern u64*           COM_GetPrintOpts_P2();
extern s32            CRT_Vsnprintf_P2(u64 opts, char* dst, u64 cnt, const char* fmt, void* loc, va_list ap);
extern void           NET_SendPacket_P2(void* pChan, s32 sock, void* pAdr, const void* pData, s32 nLen, void* pVoice, bool bCompress, s32 a7, bool bForce);

extern u8             g_CmdLineCS_P2[40];
extern IMemAlloc08_P2* g_pMemAlloc_P2;
extern IMemAlloc08_P2* CreateGlobalMemAlloc_P2();
extern s32            DataMgr_Unlock_P2(void* pSub, void* hItem);
extern u8*            DataMgr_GetItem_P2(void* pMgr, void* hItem);
}

// ============================================================================
// Batch Q2: Clean Single-Branch & QCall Sweetspot Engine Functions
// ============================================================================

struct QCallStream_Q2
{
    u64 m_pad00;
    u8* m_pBase08;  // +0x08
    u32 m_nWrite10; // +0x10
};

struct QCallItem30_Q2
{
    void* m_pfn00;
    void* m_pThis08;
    void* m_pArg10;
    u32   m_nArg18;
    u32   m_pad1C;
    void* m_pArg20;
    u32   m_nArg28;
    u32   m_pad2C;
};

struct QCallItem20A_Q2
{
    void* m_p00;
    u8    m_b08;
    u8    m_pad09[7];
    void* m_p10;
    u32   m_n18;
    u32   m_pad1C;
};

struct QCallItem18A_Q2
{
    void* m_pfn00;
    u32   m_n08;
    u32   m_n0C;
    u32   m_n10;
    u32   m_pad14;
};

struct QCallItem20B_Q2
{
    void* m_p00;
    u32   m_n08;
    u32   m_pad0C;
    void* m_p10;
    u32   m_n18;
    u32   m_pad1C;
};

struct QCallItem18B_Q2
{
    void* m_p00;
    void* m_p08;
    u32   m_n10;
    u32   m_pad14;
};

struct QCallItem18C_Q2
{
    void* m_pfn00;
    void* m_pThis08;
    u32   m_n10;
    u32   m_pad14;
};

struct QCallItem10_Q2
{
    void* m_pfn00;
    void* m_pArg08;
};

struct BikArrObj_Q2
{
    u8 m_pad00[0x88];
    u8 m_Items[10][0x7B0];
};

struct JTJobSlot40_Q2
{
    void*         m_pArg00;      // +0x00
    void*         m_pfn08;       // +0x08
    u8            m_nType10;     // +0x10
    u8            m_bFlag11;     // +0x11
    u16           m_w12;         // +0x12
    volatile long m_nRefCount14; // +0x14
    u32           m_hParent18;   // +0x18
    u32           m_n1C;         // +0x1C
    u64           m_nGenRaw20;   // +0x20
    void*         m_p28;         // +0x28
    u64           m_pad30[2];    // total 0x40
};
static_assert(sizeof(JTJobSlot40_Q2) == 0x40, "JTJobSlot40_Q2 size");

struct SubJobItem10_Q2
{
    u32   m_n00;
    u32   m_pad04;
    void* m_p08;
};

struct SubJobMgr_Q2
{
    SubJobItem10_Q2 m_Items[16]; // +0x00..0xFF
    s32             m_nCount100; // +0x100
    u8              m_pad104[0x28];
    u32             m_hParent12C;// +0x12C
};

struct NetU64Entry10_Q2
{
    u64 m_nKey00;
    u32 m_nTick08;
    u32 m_pad0C;
};

struct NetU64Tbl11_Q2
{
    u8                m_pad00[0x1C];
    u32               m_nTick1C;   // +0x1C
    u32               m_nLast20;   // +0x20
    u32               m_pad24;
    s32               m_nCount28;  // +0x28
    u32               m_pad2C;
    NetU64Entry10_Q2* m_pEntries30;// +0x30
    u32               m_nDictCnt38;// +0x38
    u32               m_pad3C;
    u64*              m_pDict40;   // +0x40
    u32*              m_pHash48;   // +0x48
    u8                m_pad50[8];
    u32               m_n58;       // +0x58
    u32               m_n5C;       // +0x5C
};

struct StudioLookupSub_Q2
{
    u8   m_pad00[0x68];
    u8*  m_p68;  // +0x68
    u8   m_pad70[0x38];
    s32* m_pA8;  // +0xA8 (pairs of s32)
};

struct StudioLookupObj_Q2
{
    u64                 m_pad00;
    u8*                 m_pHdr08; // +0x08
    StudioLookupSub_Q2* m_pSub10; // +0x10
};

struct StudioMatReq_Q2
{
    u8     m_pad00[0x108];
    void*  m_pArg108;   // +0x108
    u8     m_bArg110;   // +0x110
    u8     m_pad111[7];
    void** m_ppOut118;  // +0x118
};

struct KVPackHeader_Q2
{
    u32 m_nCount00;
    u32 m_nCap04;
    union
    {
        struct { u64 m_pData : 48; };
        struct { u8 m_pad08[6]; u16 m_nTag; };
    };
};

struct KVPackCtx_Q2
{
    u8    m_pad00[0x10];
    void* m_pAlloc10; // +0x10
    u8    m_pad18[0x20];
    u8*   m_pCur38;   // +0x38
};

struct KVStackEntry10_Q2
{
    union
    {
        u64 m_q00;
        u32 m_nId00;
    };
    union
    {
        u64 m_q08;
        struct { u64 m_nPtr48 : 48; };
        struct { u8 m_pad08[6]; u16 m_nTag0E; };
    };
};

struct KVStack_Q2
{
    u8                 m_pad00[0x18];
    KVStackEntry10_Q2* m_pCur18; // +0x18
    KVStackEntry10_Q2* m_pEnd20; // +0x20
};

struct KVStackWrap_Q2
{
    u8         m_pad00[0x20];
    KVStack_Q2 m_Stack20;
};

struct MDLCacheSlot18_Q2
{
    u8    m_pad00[0x10];
    void*** m_ppEntry10; // +0x10 (total 0x18)
};

struct DataCacheRec_Q2
{
    void* m_p00;
    u64   m_pad08;
    void* m_p10;
    u8*   m_pSub18; // -> +0x60 is vtable obj
};

struct DataCacheSec_Q2
{
    u8    m_pad00[8];
    u8    m_Sub08[0x100];
    void* m_pCS108; // +0x108
};

struct StdMemAllocObj_Q2
{
    u8 m_pad00[0x10];
    u8 m_PoolSmall10[0x10D0];
    u8 m_PoolLarge10E0[0x100];
};

struct BikListSlot10_Q2
{
    u8* m_pItem00;
    u64 m_pad08;
};

struct BikMgr_Q2
{
    u64               m_pad00;
    BikListSlot10_Q2* m_pSlots08;
};

#define VF_PAD_Q2(n) virtual void S##n() = 0
#define VF_PAD8_Q2(p) VF_PAD_Q2(p##0); VF_PAD_Q2(p##1); VF_PAD_Q2(p##2); VF_PAD_Q2(p##3); VF_PAD_Q2(p##4); VF_PAD_Q2(p##5); VF_PAD_Q2(p##6); VF_PAD_Q2(p##7)

struct IMDLCacheSys_Q2
{
    VF_PAD8_Q2(c0); VF_PAD_Q2(c10); VF_PAD_Q2(c11); VF_PAD_Q2(c12); VF_PAD_Q2(c13); VF_PAD_Q2(c14); // 13 = 0x68
    virtual u8* GetStudioHdr68(u16 hMDL, s32 zero) = 0; // +0x68
};

struct IVRenderCtx_Q2
{
    VF_PAD_Q2(r0);
    virtual void Release08() = 0; // +0x08 (1)
    VF_PAD_Q2(r2); VF_PAD_Q2(r3); VF_PAD_Q2(r4); VF_PAD_Q2(r5); VF_PAD_Q2(r6); VF_PAD_Q2(r7);
    VF_PAD8_Q2(r1); VF_PAD_Q2(r20); VF_PAD_Q2(r21); VF_PAD_Q2(r22); // 19 = 0x98
    virtual void Bind98(void* pMat, s32 zero) = 0; // +0x98 (19)
    VF_PAD_Q2(r24); VF_PAD_Q2(r25); VF_PAD_Q2(r26); VF_PAD_Q2(r27);
    VF_PAD8_Q2(r3); VF_PAD8_Q2(r4); VF_PAD8_Q2(r5); VF_PAD8_Q2(r6);
    VF_PAD8_Q2(r7); VF_PAD8_Q2(r8); VF_PAD8_Q2(r9); VF_PAD8_Q2(ra);
    VF_PAD8_Q2(rb); VF_PAD8_Q2(rc); // 104 = 0x340
    virtual void Draw340(void* pBuf, s32 z0, u32* pCnt, s32 z1, u32 nCnt, void* pNull, s32 two) = 0; // +0x340 (104)
};

struct IMatSysV_Q2
{
    VF_PAD8_Q2(m0); VF_PAD8_Q2(m1); VF_PAD8_Q2(m2); VF_PAD8_Q2(m3);
    VF_PAD8_Q2(m4); VF_PAD8_Q2(m5); VF_PAD8_Q2(m6); VF_PAD8_Q2(m7);
    VF_PAD8_Q2(m8); VF_PAD8_Q2(m9); VF_PAD8_Q2(ma); VF_PAD8_Q2(mb);
    VF_PAD8_Q2(mc); VF_PAD8_Q2(md); VF_PAD8_Q2(me);
    VF_PAD_Q2(mf0); VF_PAD_Q2(mf1); VF_PAD_Q2(mf2); VF_PAD_Q2(mf3); VF_PAD_Q2(mf4); VF_PAD_Q2(mf5); // 126 = 0x3F0
    virtual IVRenderCtx_Q2* GetRenderContext3F0() = 0; // +0x3F0 (126)
};

struct IStudioMaterial_Q2
{
    VF_PAD8_Q2(s0); VF_PAD8_Q2(s1); VF_PAD8_Q2(s2); VF_PAD8_Q2(s3);
    VF_PAD8_Q2(s4); VF_PAD8_Q2(s5); VF_PAD8_Q2(s6); VF_PAD8_Q2(s7);
    VF_PAD8_Q2(s8); VF_PAD8_Q2(s9);
    VF_PAD_Q2(sa0); VF_PAD_Q2(sa1); VF_PAD_Q2(sa2); // 83 = 0x298
    virtual void Touch298() = 0; // +0x298 (83)
};

struct IStudioMatSys_Q2
{
    VF_PAD8_Q2(t0); VF_PAD8_Q2(t1); VF_PAD_Q2(t20); VF_PAD_Q2(t21); VF_PAD_Q2(t22); VF_PAD_Q2(t23); // 20 = 0xA0
    virtual bool IsReadyA0() = 0; // +0xA0 (20)
    VF_PAD_Q2(t25); VF_PAD_Q2(t26); VF_PAD_Q2(t27);
    VF_PAD8_Q2(t3); VF_PAD8_Q2(t4); VF_PAD8_Q2(t5); VF_PAD8_Q2(t6);
    VF_PAD8_Q2(t7); VF_PAD8_Q2(t8); VF_PAD8_Q2(t9); VF_PAD8_Q2(ta);
    VF_PAD8_Q2(tb); VF_PAD8_Q2(tc);
    VF_PAD_Q2(td0); VF_PAD_Q2(td1); VF_PAD_Q2(td2); // 103 = 0x338
    virtual IStudioMaterial_Q2* CreateMat338(StudioMatReq_Q2* pReq, u8 bFlag, s32 three, bool bOne, void* pArg) = 0; // +0x338 (103)
};

struct IDataCacheClient_Q2
{
    VF_PAD_Q2(d0); VF_PAD_Q2(d1);
    virtual void GetName10(void* a1, void* a2, char* pBuf, s32 nMax) = 0; // +0x10 (2)
};

struct IVGuiSrc_Q2
{
    virtual void* GetVal00() = 0; // +0x00
};

struct IVGuiDst_Q2
{
    VF_PAD8_Q2(v0); VF_PAD8_Q2(v1); VF_PAD8_Q2(v2); VF_PAD8_Q2(v3);
    VF_PAD8_Q2(v4); VF_PAD8_Q2(v5); // 48 = 0x180
    virtual void SetVal180(void* pVal) = 0; // +0x180 (48)
    VF_PAD_Q2(v61); VF_PAD_Q2(v62); VF_PAD_Q2(v63); VF_PAD_Q2(v64); VF_PAD_Q2(v65); VF_PAD_Q2(v66); VF_PAD_Q2(v67);
    VF_PAD8_Q2(v7); VF_PAD8_Q2(v8); VF_PAD8_Q2(v9); VF_PAD8_Q2(va);
    VF_PAD8_Q2(vb); VF_PAD8_Q2(vc); VF_PAD8_Q2(vd); VF_PAD8_Q2(ve);
    VF_PAD8_Q2(vf); VF_PAD8_Q2(vg);
    VF_PAD_Q2(vh0); VF_PAD_Q2(vh1); VF_PAD_Q2(vh2); VF_PAD_Q2(vh3); VF_PAD_Q2(vh4); VF_PAD_Q2(vh5); // 142 = 0x470
    virtual void SetFlag470(bool bFlag) = 0; // +0x470 (142)
    virtual void SetFlag478(bool bFlag) = 0; // +0x478 (143)
};

struct IModelRenderSys_Q2
{
    VF_PAD8_Q2(r0); VF_PAD8_Q2(r1); VF_PAD8_Q2(r2); VF_PAD8_Q2(r3); // 32 = 0x100
    virtual void Remove100(s32 hIdx) = 0; // +0x100 (32)
};

struct MDLState10_Q2
{
    u8 m_nState00;
    u8 m_pad01[15];
};

struct EngineVGui_Q2
{
    u8           m_pad00[0x48];
    IVGuiSrc_Q2* m_pObj48; // +0x48
    u8           m_pad50[0x20];
    IVGuiSrc_Q2* m_pObj70; // +0x70
    IVGuiDst_Q2* m_pObj78; // +0x78
};

struct WorkerSlot40_Q2
{
    u8 m_Lock00[8];
    u8 m_CV08[8];
    u8 m_pad10[0x30];
};
static_assert(sizeof(WorkerSlot40_Q2) == 0x40, "WorkerSlot40_Q2 size");

struct ModelRenderSlot20_Q2
{
    u8    m_pad00[0x10];
    void* m_pMem10;   // +0x10
    u32   m_pad18;
    s32   m_nNext1C;  // +0x1C
};

struct ModelRender_Q2
{
    u64                   m_pad00;
    ModelRenderSlot20_Q2* m_pSlots08; // +0x08
    u8                    m_pad10[0x18];
    s32                   m_nFreeHead28; // +0x28
};

extern "C" {
extern __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern __declspec(dllimport) void __stdcall WakeConditionVariable(void* pCV);
extern __declspec(dllimport) s32  __stdcall BinkCheckStatus_Q2(void* hBink);

extern QCallStream_Q2* (*g_pfnQCallAlloc_Q2)(void* pfnExec, u32 nSize, u32 nAlignMask);
extern void (*g_pfnQCallCommitA_Q2)(u32 nSize);
extern void (*g_pfnQCallCommitB_Q2)(u32 nSize);
extern s32  (*g_pfnQCallIsQueued_Q2)();

extern void QCall_Exec30_Q2();
extern void QCall_Exec20A_Q2();
extern void QCall_Exec18A_Q2();
extern void QCall_Exec20B_Q2();
extern void QCall_Exec18B_Q2();
extern void QCall_Exec10_Q2();
extern void QCall_Target30_Q2();
extern void QCall_Target18A_Q2();
extern void QCall_Target18C_Q2();
extern void QCall_TargetBik_Q2();
extern u8   g_StudioRenderObj_Q2[16];

extern JTJobSlot40_Q2 g_JTJobs_Q2[0x1000];
extern void JT_EnqueueSlot_Q2(u8 nType, u32 hSlot);
extern void JT_WakeWorkers_Q2(u8 nType, s32 nCount);
extern u32  JT_AllocateJob_Q2();
extern void Engine_Error_Q2(const char* fmt, s32 nMax);
extern u8   g_nSubJobType_Q2;
extern void SubJobWorker_Q2();
extern u32  JTGuts_AddJob_Internal_Q2(u8 nType, u32 hParent, void* pfn, void* pArg, u32 hSlot, JTJobSlot40_Q2* pSlot);

extern u64* NetU64_InsertKey_Q2(void* pDict, u64 nKey, bool* pbInserted);
extern IMDLCacheSys_Q2* g_pMDLCacheSys_Q2;
extern IMatSysV_Q2*     g_pMatSys_Q2;
extern void*            g_pVRenderFlag_Q2;
extern void*            g_pVRenderMat_Q2;
extern u8               g_VRenderBuf_Q2[0x38];
extern u32              g_nVRenderCnt_Q2;

extern u8               g_StudioMatLock_Q2[8];
extern IStudioMatSys_Q2* g_pStudioMatSys_Q2;

extern void*            KVPack_Alloc_Q2(void* pAlloc, u64 nSize);
extern void             KVStack_Grow_Q2(KVStack_Q2* pStk);

extern u8                g_MDLCacheCS_Q2[40];
extern MDLCacheSlot18_Q2* g_pMDLCacheArr_Q2;
extern u8                g_MDLStateLock_Q2[8];
extern MDLState10_Q2     g_MDLStateArr_Q2[0x1000];

extern DataCacheRec_Q2* DataCache_Find_Q2(void* pSub, void* hItem);
extern void MemPool_GetStatsSmall_Q2(void* pPool, u64* pUsed, u64* pCommit);
extern void MemPool_GetStatsLarge_Q2(void* pPool, u64* pUsed, u64* pCommit);

extern WorkerSlot40_Q2   g_WorkerSlots_Q2[64];
extern IModelRenderSys_Q2* g_pModelRenderSys_Q2;
extern void            ModelRender_Remove_Q2(void* pSub, s32 hIdx);
extern void            SizedFree80_Q2(void* pMem, u64 nSize);
}























// @decomp va=0x140285ae0 symbol=CEngineVGui_vfunc_51 status=cleaned name=CEngineVGui::vfunc_51 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_vfunc_51(EngineVGui_Q2* self, bool bFlag)
{
    void* pVal;
    if (bFlag)
        pVal = self->m_pObj48->GetVal00();
    else
        pVal = self->m_pObj70->GetVal00();
    self->m_pObj78->SetVal180(pVal);
    self->m_pObj78->SetFlag470(bFlag);
    self->m_pObj78->SetFlag478(bFlag);
}

























