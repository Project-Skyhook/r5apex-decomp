// Source Engine Tier0/Tier1: Allocator Stats, Chunk Allocator, DataManager, JobThread,
// Thread Slots, ConCommandBase, MD5, TLS, Pearson Hash & String Utilities

#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include <cstdarg>
#include <intrin.h>

// ============================================================================
// Data Structures
// ============================================================================

struct MemBinSlot_T2
{
    u8  m_pad00[0x14];
    s32 m_nCount;        // +0x14
    u8  m_pad18[0x48];   // total 0x60
};

struct MemBinGroup_T2
{
    u8            m_pad00[0x420];
    MemBinSlot_T2 m_Bins[34]; // +0x420..+0x10DF (m_nCount at +0x434..+0x1094)
};

struct StdMemHeapLockSlot_T2
{
    u8 m_CS0[0x28]; // +0x00
    u8 m_CS1[0x28]; // +0x28
    u8 m_pad50[0x10]; // total 0x60
};

struct CStdMemAllocLayout_T2
{
    void**                m_vtable;      // +0x00
    u8                    m_pad08[0x418];
    StdMemHeapLockSlot_T2 m_BinsA[34];   // +0x420..+0x10DF
    u8                    m_pad10E0[0x410];
    StdMemHeapLockSlot_T2 m_BinsB[34];   // +0x14F0..+0x21AF
    u8                    m_pad21B0[0x10];
    u8                    m_GlobalLock[0x30]; // +0x21C0..+0x21EF (total 0x21F0)
};

struct ConCommandBase_T2
{
    void**      m_vtable;      // +0x00
    void*       m_pNext;       // +0x08
    bool        m_bRegistered; // +0x10
    u8          m_pad11[7];
    const char* m_pszName;     // +0x18
    const char* m_pszHelp;     // +0x20
    void*       m_pHost28;     // +0x28
    u64         m_pad30;
    u32         m_nFlags;      // +0x38
    u32         m_pad3C;
    void**      m_vtable1;     // +0x40
    u8          m_pad48[0x38];
    u64         m_nVal80;      // +0x80
    u64         m_nVal88;      // +0x88
    u64         m_nVal90;      // +0x90
    u32         m_nVal98;      // +0x98
};

struct CommandLineObj_T2
{
    u8   m_pad00[0x24];
    bool m_bFlag24; // +0x24
};

struct ThreadSlotObj_T2
{
    u8    m_pad00[0x10];
    void* m_pArg10;    // +0x10
    u8    m_pad18[0x18];
    s32   m_nState30;  // +0x30
    s32   m_nState34;  // +0x34
    u8    m_pad38[0x10];
    void* m_pBuf48;    // +0x48
    u64   m_nBufLen50; // +0x50
    void (*m_pfn58)(void*, u64, u64, void*); // +0x58
    void* m_pUser60;   // +0x60
    u8    m_pad68[0x18];
    void* m_hEvent;    // +0x80
    u64   m_nState88;  // +0x88
    u8    m_pad90[0x18];
    u64   m_nStateA8;  // +0xA8
    u8    m_padB0[0x108]; // total 0x1B8
};

struct AlignedCS_T2
{
    u8 m_data[0x40];
};

struct JTJob_T2
{
    void*        m_pArg;       // +0x00
    void*        m_pfnJob;     // +0x08
    u8           m_nJobType;   // +0x10
    u8           m_bFlags;     // +0x11
    u16          m_nPad12;     // +0x12
    volatile s32 m_nRefCount;  // +0x14
    u32          m_hParent;    // +0x18
    u32          m_nState1C;   // +0x1C
    volatile u64 m_nGenPacked; // +0x20
    u64          m_nReserved28;// +0x28
    u8           m_pad30[0x10];// total 0x40
};

struct JTTypeCfg_T2
{
    u8  m_pad00[0x6C];
    u32 m_nVal6C;
    u32 m_nWeight70;
    u8  m_pad74[0x0C]; // total 0x80
};

struct JTGlobalState_T2
{
    u8           m_pad00[0x08];
    s32          m_nWorkerCount; // +0x08
    u8           m_pad0C[0x4474];
    JTTypeCfg_T2 m_Types[64];    // +0x4480 (m_nVal6C at +0x44EC, m_nWeight70 at +0x44F0)
    u8           m_pad6480[0x40];
    JTJob_T2     m_Jobs[4096];   // +0x64C0
};

struct CompactNode_T2
{
    u64             m_pad00;
    u64             m_nOffset; // +0x08
    u64             m_nSize;   // +0x10
    u8              m_pad18[0x10];
    CompactNode_T2* m_pNext;   // +0x28
};

struct CompactPool_T2
{
    u8              m_Data[0x2000]; // +0x0000
    u64             m_nUsed;        // +0x2000
    u8              m_pad2008[0x18];
    CompactNode_T2* m_pHead;        // +0x2020
};

struct ChunkRegion_T2
{
    u8  m_pad00[0x368];
    u32 m_nFlags368; // +0x368
    u8  m_pad36C[0x34];
    u32 m_nFlag3A0;  // +0x3A0
};

// ============================================================================
// External APIs & Globals
// ============================================================================

extern "C" {
extern u64*  CRT_PrintfOptions_T2();
extern s32   CRT_vsnprintf_T2(u64 opts, char* dst, size_t count, const char* fmt, void* loc, va_list ap);
extern void  Tier0_Tail_140461330();
extern void  Tier0_Tail_140462ce0();
extern void  CreateInterfaceInternal_T2();
extern void  CRT_Memset_T2(void* dst, int val, size_t n);
extern void  CRT_Memcpy_T2(void* dst, const void* src, size_t n);
extern void  Tier0_Tail_14047c560();
extern void  ThreadSlot_StopEvent_T2(ThreadSlotObj_T2* self);
extern void  ThreadSlot_Reset_T2(ThreadSlotObj_T2* self);
extern void  ThreadSlot_Start_T2(ThreadSlotObj_T2* self, void* pArg, u8 bFlag);
extern void  ThreadSlot_FlushMode_T2(ThreadSlotObj_T2* self, s32 nMode);
extern void  SizedDelete_T2(void* ptr, size_t size);
extern void  JT_EnqueueJob_T2(u8 nType, u32 nSlot);
extern void  JT_WakeWorkers_T2(u8 nType, s32 nCount);
extern void  ConVar_Create_T2(ConCommandBase_T2* self, const char* pName, const char* pDef, u32 nFlags, const char* pHelp, bool bMin, float fMin, bool bMax, float fMax, void* pCb, const char* pUsage);
extern void  ChunkAlloc_InitParams_T2();
extern ChunkRegion_T2* ChunkAlloc_InitRegion_T2(void* pMem, u64 nSize);
extern float CRT_floorf_T2(float x);

extern __declspec(dllimport) void* __stdcall TlsGetValue(u32 dwTlsIndex);
extern __declspec(dllimport) s32   __stdcall TlsSetValue(u32 dwTlsIndex, void* lpTlsValue);
extern __declspec(dllimport) void  __stdcall EnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void  __stdcall LeaveCriticalSection(void* lpCS);
extern __declspec(dllimport) void  __stdcall DeleteCriticalSection(void* lpCS);
extern __declspec(dllimport) s32   __stdcall CloseHandle(void* hObject);
extern __declspec(dllimport) s32   __stdcall WriteFile(void* hFile, const void* lpBuf, u32 nBytes, u32* lpWritten, void* lpOverlapped);
extern __declspec(dllimport) s32   __stdcall SetFilePointerEx(void* hFile, s64 liDist, s64* lpNewPtr, u32 dwMoveMethod);
extern __declspec(dllimport) s32   __stdcall FlushFileBuffers(void* hFile);
extern __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddr, size_t dwSize, u32 flAllocType, u32 flProtect);

extern u32              g_TlsCounterSlot_T2;
extern ThreadSlotObj_T2 g_ThreadSlots_T2[64];
extern AlignedCS_T2     g_ThreadSlotLocks_T2[64];
extern void*            g_IMemAllocBaseVTable_T2;
extern JTGlobalState_T2 g_JTGlobalState_T2;
extern s32              g_nRingFmtIdx_T2;
extern char             g_szRingFmtBuf_T2[8][512];
extern void*            g_ConVarVTable0_T2;
extern void*            g_ConVarVTable1_T2;
extern u64              g_nChunkAlign_T2;
extern u64              g_nChunkPageGran_T2;
extern u32              g_PearsonTab_T2[256];
}

// ============================================================================
// Preserved Verified Exact Matches
// ============================================================================

// @decomp va=0x14047cc70 symbol=V_vsnprintf_Safe status=cleaned name=sub_14047cc70 subsys=engine_core
extern "C" DECOMP_NOINLINE s64 V_vsnprintf_Safe(char* pDest, s64 maxLen, const char* pFormat, va_list params)
{
    if (maxLen <= 0)
        return 0;
    s32 r = CRT_vsnprintf_T2(*CRT_PrintfOptions_T2() | 1, pDest, (size_t)maxLen, pFormat, nullptr, params);
    s64 len = (r < 0) ? -1 : r;
    if (len < 0 || len >= maxLen)
    {
        len = maxLen - 1;
        pDest[len] = '\0';
    }
    return len;
}

// @decomp va=0x140469480 symbol=Tls_DecDepthCounter status=cleaned name=sub_140469480 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Tls_DecDepthCounter(void* self)
{
    s32 val = (g_TlsCounterSlot_T2 != 0xFFFFFFFF) ? (s32)(s64)TlsGetValue(g_TlsCounterSlot_T2) : 0;
    s32 next = val - 1;
    self = nullptr;
    *(s32*)&self = next;
    if (g_TlsCounterSlot_T2 != 0xFFFFFFFF)
        TlsSetValue(g_TlsCounterSlot_T2, self);
    return next;
}

// @decomp va=0x1404694d0 symbol=Tls_IncDepthCounter status=cleaned name=sub_1404694d0 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Tls_IncDepthCounter(void* self)
{
    s32 val = (g_TlsCounterSlot_T2 != 0xFFFFFFFF) ? (s32)(s64)TlsGetValue(g_TlsCounterSlot_T2) : 0;
    s32 next = val + 1;
    self = nullptr;
    *(s32*)&self = next;
    if (g_TlsCounterSlot_T2 != 0xFFFFFFFF)
        TlsSetValue(g_TlsCounterSlot_T2, self);
    return next;
}

// ============================================================================
// Tiny Tier0/Tier1 Accessors & Tail-Calls (4B - 5B)
// ============================================================================

// @decomp va=0x14046f4a0 symbol=ConCommandBase_AddFlags status=cleaned name=ConCommandBase::AddFlags subsys=engine_core
extern "C" DECOMP_NOINLINE void ConCommandBase_AddFlags(ConCommandBase_T2* self, u32 nFlags)
{
    self->m_nFlags |= nFlags;
}

// @decomp va=0x14046f4c0 symbol=ConCommandBase_GetFlags status=cleaned name=vgui::TextImage::GetUnlocalizedTextSymbol subsys=engine_core
extern "C" DECOMP_NOINLINE u32 ConCommandBase_GetFlags(const ConCommandBase_T2* self)
{
    return self->m_nFlags;
}

// @decomp va=0x14045d310 symbol=CCommandLine_vfunc_13 status=cleaned name=CCommandLine::vfunc_13 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CCommandLine_vfunc_13(const CommandLineObj_T2* self)
{
    return self->m_bFlag24;
}

// @decomp va=0x1404613b0 symbol=Tier0_TailJump_4613b0 status=cleaned name=sub_1404613b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tier0_TailJump_4613b0()
{
    Tier0_Tail_140461330();
}

// @decomp va=0x1404629a0 symbol=Tier0_TailJump_4629a0 status=cleaned name=sub_1404629a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tier0_TailJump_4629a0()
{
    Tier0_Tail_140462ce0();
}

// @decomp va=0x14046f4d0 symbol=ConCommandBase_GetHelpText status=cleaned name=ConCommandBase::GetHelpText subsys=engine_core
extern "C" DECOMP_NOINLINE const char* ConCommandBase_GetHelpText(const ConCommandBase_T2* self)
{
    return self->m_pszHelp;
}

// @decomp va=0x14046f4e0 symbol=CMoveHelperClient_GetHost status=cleaned name=CMoveHelperClient::GetHost subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMoveHelperClient_GetHost(const ConCommandBase_T2* self)
{
    return self->m_pHost28;
}

// @decomp va=0x14046f560 symbol=ConCommandBase_IsRegistered status=cleaned name=ConCommandBase::IsRegistered subsys=engine_core
extern "C" DECOMP_NOINLINE bool ConCommandBase_IsRegistered(const ConCommandBase_T2* self)
{
    return self->m_bRegistered;
}

// @decomp va=0x1404727a0 symbol=Tier1_CreateInterfaceThunk status=cleaned name=sub_1404727a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tier1_CreateInterfaceThunk()
{
    CreateInterfaceInternal_T2();
}

// @decomp va=0x14047c3a0 symbol=Tier1_MemsetThunk status=cleaned name=sub_14047c3a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tier1_MemsetThunk(void* dst, int val, size_t n)
{
    CRT_Memset_T2(dst, val, n);
}

// @decomp va=0x14047c640 symbol=Tier1_TailJump_47c640 status=cleaned name=sub_14047c640 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tier1_TailJump_47c640()
{
    Tier0_Tail_14047c560();
}

// ============================================================================
// Straight-Line Tier0 / Tier1 Functions (141B - 550B)
// ============================================================================



// @decomp va=0x140468420 symbol=Tier0_WriteFileChunked status=cleaned name=sub_140468420 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 Tier0_WriteFileChunked(
    void (*pfnEncode)(u64 cur, u64 end, u64* pNext, u8* pBuf, u64 bufSize, u64* pOutLen, void* pUser),
    void* pUser,
    void* hFile,
    u64 nStart,
    u64 nSize)
{
    u64 nEnd = nStart + nSize;
    u64 nCur = nStart;
    u64 nTotal = 0;
    while (nCur < nEnd)
    {
        u8 buf[0x1000];
        u64 nOutLen = 0;
        u64 nNext = 0;
        pfnEncode(nCur, nEnd, &nNext, buf, 0x1000, &nOutLen, pUser);
        u32 nWritten = 0;
        WriteFile(hFile, buf, (u32)nOutLen, &nWritten, nullptr);
        nCur = nNext;
        nTotal += nOutLen;
    }
    return nTotal;
}















// ============================================================================
// Batch G1: Tier0/Tier1 Allocator, DataManager, CommandLine, UtlDict & Hash
// ============================================================================

#define VP1_G1(p, i) virtual void p##_##i() = 0
#define VP4_G1(p, b) VP1_G1(p, b##_0); VP1_G1(p, b##_1); VP1_G1(p, b##_2); VP1_G1(p, b##_3)
#define VP8_G1(p, b) VP4_G1(p, b##_a); VP4_G1(p, b##_b)

struct IDataMgr_G1
{
    virtual void Lock00() = 0;               // +0x00 (0)
    VP1_G1(dm, 1);
    virtual void Unlock10() = 0;             // +0x10 (2)
    VP1_G1(dm, 3); VP1_G1(dm, 4);
    virtual u64  GetSize28(void* pRes) = 0;  // +0x28 (5)
    u64   m_pad08;
    u64   m_nMemUsed10;     // +0x10
    u8*   m_pEntries18;     // +0x18 (stride 0x18: +00 u16 lock, +02 u16 gen, +08 void* pRes)
    u8    m_pad20[0x10];
    u8*   m_pLists30;       // +0x30 (stride 10: +00 u16 head)
    u8    m_pad38[0x40];
    u16   m_hUnlocked78;    // +0x78
    u16   m_hLocked7A;      // +0x7A
    u16   m_hFree7C;        // +0x7C
};

struct DataMgrEntry_G1
{
    u16   m_wLockCount; // +0x00
    u16   m_wGen;       // +0x02
    u32   m_pad04;
    void* m_pResource;  // +0x08
    u64   m_pad10;      // total 0x18
};
static_assert(sizeof(DataMgrEntry_G1) == 0x18, "DataMgrEntry_G1");

struct DataMgrList10_G1
{
    u16 m_wHead;
    u16 m_wTail;
    u16 m_wCount;
    u16 m_pad06;
    u16 m_pad08;
};
static_assert(sizeof(DataMgrList10_G1) == 10, "DataMgrList10_G1");

struct CCommandLine8_G1
{
    VP8_G1(cl, 0); VP1_G1(cl, 8); VP1_G1(cl, 9); VP1_G1(cl, 10);
    virtual s32 CheckParm58(const char* pszKey) = 0; // +0x58 (11)
    u8          m_pad08[0x20];
    s32         m_nCount28;   // +0x28
    u32         m_pad2C;
    const char* m_ppArgs30[1];// +0x30
};

struct UtlDictNode10_G1
{
    u64   m_pad00;
    void* m_pVal08; // +0x08 (total 0x10)
};

struct UtlDict_G1
{
    u64               m_pad00;
    UtlDictNode10_G1* m_pNodes08; // +0x08
    u16               m_wAlloc10; // +0x10
    u8                m_pad12[0x14];
    u16               m_wMax26;   // +0x26
};

struct UtlStrBuf_G1
{
    char* m_pBuf00;   // +0x00
    s64   m_nAlloc08; // +0x08
    u64   m_pad10;
    s64   m_nLen18;   // +0x18
};

struct FastLockTbl_G1
{
    u8            m_pad00[0x60];
    volatile long m_nLock60;  // +0x60
    u32           m_nOwner64; // +0x64
};

struct HashEntry_G1
{
    u64 m_pad00;
    s32 m_nType08; // +0x08
};

struct ModeMatTable_G1
{
    u8    m_pad00[0x48];
    void* m_pSlots48[1]; // +0x48
    u8    m_pad50[0xE8];
    s32   m_nModes138[3];// +0x138
    s32   m_nCurIdx144;  // +0x144
};

struct ModeMatSub_G1
{
    u8     m_pad00[0x60];
    void** m_ppTable60; // +0x60
};

struct PtrWrap_G1
{
    u8    m_pad00[0x10];
    void* m_pNext10; // +0x10
};

extern "C" {
extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern __declspec(dllimport) u32  __stdcall GetCurrentThreadId();
extern __declspec(dllimport) void* __stdcall GetProcAddress(void* hMod, const char* pszName);

extern void  MemHeap_SmallStats_G1(void* pHeap, u64* pCommit, u64* pUsed);
extern void  MemHeap_LargeStats_G1(void* pHeap, u64* pCommit, u64* pUsed);

extern u32   Hash_Aligned_G1(const char* s);
extern u32   Hash_Unaligned_G1(const char* s);
extern void  RefStr_Init_G1(void* pOut, const char* s);
extern HashEntry_G1* HashTbl_Lookup_G1(void* unused, u32* pHash, void* pRefStr);
extern u8    g_TagA_G1[4];
extern u8    g_TagB_G1[4];

extern void  SymTbl_EnsureInit_G1();
extern FastLockTbl_G1* g_pSymTbl_G1;
extern void  FastMutex_LockSlow_G1(volatile long* pLock);
extern void  SymTbl_AddString_G1(FastLockTbl_G1* pTbl, u16* pOut, const char* s);

extern u8    g_KVCondEval_G1[64];
extern bool  KVCond_Evaluate_G1(void* pEval, bool* pOut, const char* pszCond, void* pArg);
extern void  KVCond_ReportError_G1(void* self, const char* pszMsg);

extern s32   g_nDataMgrWarnCnt_G1;
extern void  DataMgr_Unlink_G1(void* pList, u16 hList, u16 hElem);
extern void  DataMgr_LinkHead_G1(void* pList, u16 hList, u16 prev, u16 hElem);
extern u16   DataMgr_AllocNode_G1(void* pList);

extern u8    g_CmdLineCS_G1[40];
extern s32   Atoi_G1(const char* s);

extern u16   UtlDict_FindKey_G1(UtlDict_G1* self, const void* pKey);
extern u16*  UtlDict_GetNode_G1(UtlDict_G1* self, u16 idx);

extern ModeMatSub_G1* g_pModeMatSub_G1;
extern void**         g_ppModeMatArr_G1[2];

extern void  UtlStrBuf_Grow_G1(UtlStrBuf_G1* self, s64 delta);

extern void* g_hMatProxyMod_G1;
extern void  PtrWrap_Release_G1(void* p);
}

// ============================================================================
// Batch M1: Scalar/Vector Deleting Destructors & Fixed-Buffer Formatters
// ============================================================================

struct IMemAlloc_M1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void Free28(void* p) = 0; // +0x28
};

struct ICollideFree70_M1
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0;
    virtual void Destroy70(void* p) = 0; // +0x70
};

struct StudioRes18_M1
{
    void** m_vtable;
    u64    m_pad08;
    void*  m_pData10;
};

extern "C" {
extern void  Dtor_M1(void* self);
extern void  DtorSub_M1(void* pSub);
extern void* g_VtblBase_M1[];
extern void* g_VtblDer_M1_141324D18[];
extern void* g_VtblDer_M1_141324AC0[];
extern void* g_VtblDer_M1_141324CD0[];
extern IMemAlloc_M1*      g_pMemAlloc_M1;
extern void*              CreateGlobalMemAlloc_M1();
extern ICollideFree70_M1* g_pPhysCollide_M1;
extern ICollideFree70_M1* g_pStudioRender_M1;
extern s32                V_vsnprintf_M1(char* pDst, u64 nMaxLen, const char* pszFmt, va_list ap);
}

#define DEFINE_SCALAR_DEL_DTOR_M1(va_hex, sym_name, canon_name, obj_size) \
// end macro helper



























// @decomp va=0x1401e37e0 symbol=CStudioVertices_ScalarDelDtor status=cleaned name=CStudioVertices::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE StudioRes18_M1* CStudioVertices_ScalarDelDtor(StudioRes18_M1* self, u32 nFlags)
{
    self->m_vtable = g_VtblDer_M1_141324D18;
    IMemAlloc_M1* pAlloc = g_pMemAlloc_M1;
    if (!pAlloc)
    {
        pAlloc = static_cast<IMemAlloc_M1*>(CreateGlobalMemAlloc_M1());
        g_pMemAlloc_M1 = pAlloc;
    }
    pAlloc->Free28(self->m_pData10);
    self->m_vtable = g_VtblBase_M1;
    if (nFlags & 1)
        operator_delete_sized(self, 0x18);
    return self;
}

// @decomp va=0x1401e3850 symbol=CStudioAssetRef_ScalarDelDtor status=cleaned name=CStudioAssetRef::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE StudioRes18_M1* CStudioAssetRef_ScalarDelDtor(StudioRes18_M1* self, u32 nFlags)
{
    self->m_vtable = g_VtblDer_M1_141324AC0;
    IMemAlloc_M1* pAlloc = g_pMemAlloc_M1;
    if (!pAlloc)
    {
        pAlloc = static_cast<IMemAlloc_M1*>(CreateGlobalMemAlloc_M1());
        g_pMemAlloc_M1 = pAlloc;
    }
    pAlloc->Free28(self->m_pData10);
    self->m_vtable = g_VtblBase_M1;
    if (nFlags & 1)
        operator_delete_sized(self, 0x18);
    return self;
}

// @decomp va=0x1401e38c0 symbol=CStudioBoneWeightsExtra_ScalarDelDtor status=cleaned name=CStudioBoneWeightsExtra::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE StudioRes18_M1* CStudioBoneWeightsExtra_ScalarDelDtor(StudioRes18_M1* self, u32 nFlags)
{
    self->m_vtable = g_VtblDer_M1_141324CD0;
    IMemAlloc_M1* pAlloc = g_pMemAlloc_M1;
    if (!pAlloc)
    {
        pAlloc = static_cast<IMemAlloc_M1*>(CreateGlobalMemAlloc_M1());
        g_pMemAlloc_M1 = pAlloc;
    }
    pAlloc->Free28(self->m_pData10);
    self->m_vtable = g_VtblBase_M1;
    if (nFlags & 1)
        operator_delete_sized(self, 0x18);
    return self;
}

// ============================================================================
// Batch N1: Deleting Destructors (ConCommand, CommandLine, Mixer, Network, Bik)
// ============================================================================

struct ConCmdBaseObj_N1
{
    void** m_vtable;
    u8     m_pad08[0x28];
    void*  m_pName30; // +0x30
};

struct CmdLineObj_N1
{
    void** m_vtable;
    void*  m_pCmdLine08; // +0x08
};

struct UtlMemPurge160_N1
{
    u8    m_pad00[0x108];
    void* m_pData108;  // +0x108
    s64   m_nAlloc110; // +0x110
    s64   m_nGrow118;  // +0x118
};

struct MixerControlsObj_N1
{
    void** m_vtable;
    void*  m_hMixer08; // +0x08
    u8     m_pad10[0x10];
    u64    m_n20;
    u64    m_n28;
    u64    m_n30;
    u64    m_n38;
    u32    m_n40;
};

struct GlpiImplObj_N1
{
    void** m_vtable;
    void*  m_pData08; // +0x08
    u32    m_n10;     // +0x10
};

struct NetStrDictObj_N1
{
    void** m_vtable;
    u64    m_pad08;
    u64    m_Sub10;    // +0x10
    void*  m_pData18;  // +0x18
    s64    m_nAlloc20; // +0x20
    s64    m_nGrow28;  // +0x28
};

struct TraceListDataObj_N1
{
    void** m_vtable;
    void*  m_pData08;     // +0x08
    s64    m_nAlloc10;    // +0x10
    s64    m_nGrow18;     // +0x18
    u8     m_pad20[0x408];
    u64    m_nCount428;   // +0x428
};

struct NetU64TableObj_N1
{
    void** m_vtable;
    u8     m_pad08[0x14];
    u32    m_n1C;      // +0x1C
    u32    m_n20;      // +0x20
    u32    m_pad24;
    u32    m_n28;      // +0x28
    u32    m_pad2C;
    void*  m_p30;      // +0x30
    u32    m_n38;      // +0x38
    u32    m_pad3C;
    u64    m_pad40;
    void*  m_p48;      // +0x48
    u64    m_n50;      // +0x50
    u64    m_n58;      // +0x58
    u32    m_n60;      // +0x60
    u32    m_pad64;
    void*  m_p68;      // +0x68
    void*  m_p70;      // +0x70
};

struct IBikTex_N1
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0;
    virtual void DecRef68() = 0;            // +0x68 (13)
    virtual void S0E() = 0;
    virtual void SetRegen78(s32 neg1) = 0;  // +0x78 (15)
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0; virtual void S1B() = 0;
    virtual void S1C() = 0; virtual void S1D() = 0;
    virtual void ReleaseF0() = 0;           // +0xF0 (30)
};

struct BikMaterialObj_N1
{
    IBikTex_N1* m_pMat00;      // +0x00
    u8          m_bFlag08;     // +0x08
    u8          m_pad09[7];
    IBikTex_N1* m_pTex10;      // +0x10
    IBikTex_N1* m_pTex18;      // +0x18
    IBikTex_N1* m_pTex20;      // +0x20
    IBikTex_N1* m_pTex28;      // +0x28
    u8          m_pad30[0xD0];
    void**      m_pRegen100;   // +0x100
    u8          m_pad108[0x10];
    void**      m_pRegen118;   // +0x118
    u8          m_pad120[0x10];
    void**      m_pRegen130;   // +0x130
    u8          m_pad138[0x10];
    void**      m_pRegen148;   // +0x148
    u8          m_pad150[0x18];
    u8          m_CS168[0x28]; // +0x168
    u8          m_CS190[0x28]; // +0x190
};

extern "C" {
extern __declspec(dllimport) u32  __stdcall mixerClose(void* hmx);
extern __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);
extern void  CmdLine_ClearArgs_N1(void* self);
extern void  NetStrDict_Purge_N1(void* pSub);
extern void* CRT_Memset_N1(void* dst, s32 val, u64 sz);
extern void* g_pMatSys_N1;
}

// ============================================================================
// CUtlRBTree Template Clone Verification (RotateLeft / RotateRight)
// ============================================================================

template <typename I, size_t Stride>
struct UtlRBNode_T
{
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
    u8 m_pad[Stride - sizeof(I) * 4];
};

template <typename I, size_t Stride>
struct UtlRBTree_T
{
    u64                   m_pad00;
    UtlRBNode_T<I, Stride>* m_pElements; // +0x08
    u8                    m_pad10[0x10];
    I                     m_Root;        // +0x20
};

extern "C" {
extern UtlRBNode_T<s32, 0x20>* RBTree20_Links_C2(UtlRBTree_T<s32, 0x20>* self, s32 i);
extern UtlRBNode_T<u16, 0x10>* RBTree10_Links_C2(UtlRBTree_T<u16, 0x10>* self, u16 i);
}
































