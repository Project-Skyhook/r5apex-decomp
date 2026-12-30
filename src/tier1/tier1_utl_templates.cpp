// Source Engine Tier0/Tier1/Engine Core Batch A (Clean Linear, Loop, Math & Direct-Call Functions)

#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"
#include <cstdarg>
#include <cstring>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// ============================================================================
// Data Structures & Interfaces
// ============================================================================

struct Vec3_BA { float x, y, z; };
struct Color4_BA { u8 r, g, b, a; };

struct StudioArg04_BA
{
    s32 m_n00;
    s32 m_n04;
};

struct GlobStateObj_BA
{
    s32 m_nState00;
    u8  m_pad04[0x174];
};

struct SRWLock64_BA
{
    u8 m_data[0x40];
};

struct MatchSearchSlot_BA
{
    u8  m_bActive00;       // +0x00
    u8  m_bAborting01;     // +0x01
    u8  m_pad02[0x0A];
    u8  m_bFlag0C;         // +0x0C
    u8  m_pad0D[3];
    float m_flStartTime10; // +0x10
    u8  m_pad14[4];
    u8  m_bFlag18;         // +0x18
    u8  m_pad19[0xEC97];
    u8  m_bFlagECB0;       // +0xECB0
    u8  m_padECB1[0x5F];
    s32 m_nHandleED10;     // +0xED10
    u8  m_padED14[0xB24];
    u8  m_bFlagF838;       // +0xF838
    u8  m_padF839[7];      // total 0xF840
};
static_assert(sizeof(MatchSearchSlot_BA) == 0xF840, "MatchSearchSlot_BA");

struct ILevelLoader138_BA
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
    virtual void S24()=0; virtual void S25()=0; virtual void S26()=0;
    virtual void Load138(void* a, void* b) = 0; // +0x138
};

struct KeyValColor_BA
{
    u8 m_pad00[0x18];
    u8 m_r;
    u8 m_g;
    u8 m_b;
    u8 m_a;
    u8 m_pad1C[0x0C];
    u8 m_nType28;
};

struct MspaceChunk_BA
{
    u64 m_nPrevFoot;
    u64 m_nHead;
};

struct MspaceState_BA
{
    u8  m_pad00[0x10];
    u64 m_nTopSize10;      // +0x10
    u8* m_pBase18;         // +0x18
    u8  m_pad20[0x08];
    u8* m_pTop28;          // +0x28
    u64 m_nMagic30;        // +0x30
    u64 m_nMax38;          // +0x38
    u64 m_nMparams40;      // +0x40
    u8  m_pad48[0x310];
    u64 m_nSegSize358;     // +0x358
    u64 m_nFootprint360;   // +0x360
    u32 m_nFlags368;       // +0x368
    u8  m_pad36C[0x1C];
    u8* m_pSegBase388;     // +0x388
    u64 m_nSegLen390;      // +0x390
    u8  m_pad398[0x10];
    u64 m_nVal3A8;         // +0x3A8
    u64 m_nVal3B0;         // +0x3B0
    u8  m_pad3B8[0x18];    // total 0x3D0
};
static_assert(sizeof(MspaceState_BA) == 0x3D0, "MspaceState_BA");

struct UtlVecU32_BA
{
    u32* m_pMemory;  // +0x00
    s64  m_nAlloc;   // +0x08
    s64  m_nGrow;    // +0x10
    s32  m_nSize;    // +0x18
};

struct RapidJsonVal_BA
{
    union {
        struct {
            u32 m_nLen00;
            u32 m_nVal04;
            u64 m_nPtr08; // low 48 bits ptr, top 16 bits flags
        };
        struct {
            u64 m_nRaw00;
            u64 m_nRaw08;
        };
        struct {
            u8  m_pad00[0x0E];
            u16 m_wFlags0E;
        };
    };
};
static_assert(sizeof(RapidJsonVal_BA) == 0x10, "RapidJsonVal_BA");

struct RapidJsonStack_BA
{
    u8               m_pad00[0x18];
    RapidJsonVal_BA* m_pTop18;  // +0x18
    RapidJsonVal_BA* m_pEnd20;  // +0x20
};

struct RapidJsonDoc_BA
{
    u8                m_pad00[0x10];
    void*             m_pAlloc10; // +0x10
    u8                m_pad18[0x08];
    RapidJsonStack_BA m_Stack20;  // +0x20 (+0x38 is m_pTop18)
};

struct TimerInfo_BA
{
    u64 m_nPad00;
    u64 m_nFreq08;
};

struct JTJob64_BA
{
    u64          m_n00;
    u64          m_n08;
    u32          m_n10;
    volatile s32 m_nRefCount14;
    u32          m_nParent18;
    u32          m_n1C;
    u64          m_nGen20;
    u64          m_n28;
    u8           m_pad30[0x10];
};
static_assert(sizeof(JTJob64_BA) == 0x40, "JTJob64_BA");

struct NetU64Table_BA
{
    u8  m_pad00[0x10];
    u64 m_n10;
    u32 m_n18;
    u8  m_pad1C[0x0C];
    u32 m_nCount28;
};

struct NetU64Msg_BA
{
    u8    m_pad00[0x20];
    u64   m_n20;
    u32   m_n28;
    u32   m_nCount2C;
    u8    m_bFlag30;
    u8    m_pad31[3];
    u64   m_n34_unaligned; // pack 4 needed
    u32   m_n3C;
    u8    m_pad40[0x48];
    void* m_pBuf88;
    u32   m_nBytes90;
    u32   m_nBits94;
    u32   m_nCurBit98;
    u8    m_bOverflow9C;
};

#pragma pack(push, 4)
struct NetU64MsgPacked_BA
{
    u8    m_pad00[0x20];
    u64   m_n20;
    u32   m_n28;
    u32   m_nCount2C;
    u8    m_bFlag30;
    u8    m_pad31[3];
    u64   m_n34;
    u32   m_n3C;
    u8    m_pad40[0x48];
    void* m_pBuf88;
    u32   m_nBytes90;
    u32   m_nBits94;
    u32   m_nCurBit98;
    u8    m_bOverflow9C;
};
#pragma pack(pop)

struct DataMgrList10_BA
{
    u16 m_wHead00;
    u16 m_wTail02;
    u16 m_wCount04;
    u16 m_pad06;
    u16 m_pad08;
};
static_assert(sizeof(DataMgrList10_BA) == 10, "DataMgrList10_BA");

struct DataMgrBase_BA
{
    void*             m_vtable;    // +0x00
    u64               m_nMax08;    // +0x08
    u64               m_nUsed10;   // +0x10
    void*             m_pMem18;    // +0x18
    u64               m_nAlloc20;  // +0x20
    u64               m_nGrow28;   // +0x28
    DataMgrList10_BA* m_pList30;   // +0x30
    u64               m_nAlloc38;  // +0x38
    u64               m_nGrow40;   // +0x40
    u32               m_n48;       // +0x48
    u32               m_n4C;       // +0x4C
    u32               m_n50;       // +0x50
    u32               m_pad54;
    DataMgrList10_BA* m_pList58;   // +0x58
    u64               m_n60;       // +0x60
    u64               m_n68;       // +0x68
    void*             m_pMem70;    // +0x70
    u16               m_hList78;   // +0x78
    u16               m_hList7A;   // +0x7A
    u16               m_hList7C;   // +0x7C
    u16               m_wFlags7E;  // +0x7E
};

struct RayFull_BA
{
    Vec3_BA m_Start;       // +0x00
    u32     m_pad0C;       // +0x0C
    Vec3_BA m_Delta;       // +0x10
    u32     m_pad1C;       // +0x1C
    Vec3_BA m_StartOffset; // +0x20
    u32     m_pad2C;       // +0x2C
    Vec3_BA m_Extents;     // +0x30
    float   m_flExtDiff3C; // +0x3C
    u64     m_n40;         // +0x40
    u64     m_n48;         // +0x48
    u64     m_pMatrix50;   // +0x50
    u32     m_n58;         // +0x58
    bool    m_bIsRay5C;    // +0x5C
    bool    m_bIsSwept5D;  // +0x5D
    u16     m_pad5E;
    u64     m_n60;         // +0x60
};

struct SortTmpBuf_BA
{
    u64 m_pData;
    s64 m_nCap;
};

struct RenderItem90_BA
{
    u8 m_data[0x90];
};

// ============================================================================
// External Symbols
// ============================================================================

extern "C" {
extern __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lpLock);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lpLock);
extern __declspec(dllimport) void __stdcall AcquireSRWLockShared(void* lpLock);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void* lpLock);

extern void   DebugOverlay_V9_BA(void* p);
extern void   DebugOverlay_V5_BA(void* p);
extern void   DebugOverlay_V2_BA(void* p);
extern void   DebugOverlay_AddEntText_BA(void* p);
extern void   DebugOverlay_V4_BA(void* p);
extern void   Engine_Error_BA(const char* pszFmt, u64 a, u32 b);
extern void   Engine_VFunc0_Impl_BA(void* a, void* b, bool c, float d, void* e, void* f, void* g_unused, void* h);
extern void   Matchmaking_AbortSearchHandle_BA(s32 hSearch);
extern void   Mod_LoadLoadscreenPakForLevel_BA(void* pLevel);
extern double Plat_FloatTime_BA();
extern KeyValColor_BA* KeyValues_FindKey_BA(void* self, const char* pszKey, bool bCreate);
extern u64*   COM_GetPrintMessageBuffer_BA();
extern u64*   CRT_GetScanOpts_BA();
extern void*  CRT_acrt_iob_func_BA(u32 nIdx);
extern s32    CRT_vfprintf_BA(u64 opts, void* stream, const char* fmt, void* loc, va_list ap);
extern s32    CRT_vsnprintf_BA(u64 opts, char* buf, size_t n, const char* fmt, void* loc, va_list ap);
extern s32    CRT_vsscanf_BA(u64 opts, const char* buf, size_t maxLen, const char* fmt, void* loc, va_list ap);
extern void   UtlVecU32_Grow_BA(UtlVecU32_BA* self, s64 nDelta);
extern void*  RapidJson_Alloc_BA(void* pAlloc, size_t nBytes);
extern void   RapidJson_ExpandStack_BA(RapidJsonStack_BA* pStack);
extern void*  CRT_memcpy_BA(void* dst, const void* src, size_t n);
extern void*  CRT_memset_BA(void* dst, s32 val, size_t n);
extern void*  CRT_strncpy_BA(char* dst, const char* src, size_t n);
extern TimerInfo_BA* Platform_GetTimerInfo_BA();
extern void*  Engine_LookupStr_BA(void* pArg);
extern u32    JT_AllocateJob_BA();
extern s32    NetU64Table_WriteEntries_BA(NetU64Table_BA* self, s32 nStart, void* pBuf, s32 nMax);
extern double Net_RandUnit_BA(void* pRng);
extern s64    Net_GetCurTimeUs_BA();
extern u32    Plat_MSTime_BA();
extern void   CRT_srand_BA(u32 seed);
extern void*  TSList_RunThreads_BA(void* pFn, s32 nThreads, s32 nExtra);
extern void   TSList_Setup_BA();
extern void   TSList_Wait_BA();
extern void   TSList_Cleanup_BA(void* pHandle);
extern void   Mspace_InitBins_BA(MspaceState_BA* pState);
extern u16    DataMgr_AllocList_BA(void* pListMem, u16 wInvalid);
extern void   Sort_Insertion_BA(u8* first, u8* last, s64 count, SortTmpBuf_BA* buf, u8 pred);
extern void   Sort_Chunk_BA(u8* first, u8* last, s64 count, SortTmpBuf_BA* buf, u8 pred);
extern void   Sort_Merge_BA(u8* first, u8* mid, u8* last, s64 len1, s64 len2, SortTmpBuf_BA* buf, u8 pred);
extern void   Render_StepA_BA();
extern void   Render_StepB_BA();
extern void   Render_StepC_BA();
extern void   Render_StepD_BA();
extern void   Render_ItemDtor_BA(RenderItem90_BA* pItem);
extern void   Render_ResizePool_BA(void* pPool, s64 nCount);

extern u8               g_bGlob45d_BA;
extern u8               g_Glob45dObj_BA[16];
extern s32              g_nGlobC20Flag_BA;
extern GlobStateObj_BA  g_GlobC20Obj_BA;
extern s32              g_nGlobC40Flag_BA;
extern GlobStateObj_BA  g_GlobC40Obj_BA;
extern float            g_flRenderViewF_BA;
extern u32              g_nRenderViewU_BA;
extern Vec3_BA          g_vRenderView_BA;
extern SRWLock64_BA     g_ThreadLocks_BA[16];
extern MatchSearchSlot_BA g_MatchSlots_BA[0x82];
extern ILevelLoader138_BA* g_pLevelLoaderObj_BA;
extern u8               g_LevelLoaderMem_BA[64];
extern u64              g_nMspaceMagic_BA;
extern u64              g_nMspaceParams_BA;
extern u32              g_nMspaceFlags_BA;
extern SRWLock64_BA     g_BitArrayLock_BA;
extern u32              g_BitArray_BA[64];
extern char             g_szClientLookupSrc_BA[256];
extern u64              g_nTimerFreq_BA;
extern double           g_flTimerMsPerTick_BA;
extern double           g_flTimerUsPerTick_BA;
extern JTJob64_BA       g_JTJobs_BA[4096];
extern s32              g_nBackoffCount_BA;
extern u8               g_BackoffRng_BA[64];
extern s64              g_nBackoffCur_BA;
extern s64              g_nBackoffMax_BA;
extern double           g_flBackoffHi_BA;
extern double           g_flBackoffLo_BA;
extern s64              g_nBackoffNextTime_BA;
extern volatile long    g_TSAtomicA_BA;
extern volatile long    g_TSAtomicB_BA;
extern volatile long    g_TSAtomicC_BA;
extern volatile long    g_TSAtomicD_BA;
extern volatile long    g_TSAtomicE_BA;
extern volatile long    g_TSAtomicF_BA;
extern u8               g_bTSFlag_BA;
extern s32              g_nTSCount_BA;
extern void*            g_pTSBuf_BA;
extern s32              g_nTSThreads_BA;
extern s32              g_nTSExtra_BA;
extern u8               g_TSWorkerFn_BA[1];
extern Vec3_BA          g_NoiseGradTable_BA[12];
extern void*            g_DataMgrVTable_BA[];
extern s32              g_nRenderFlagA_BA;
extern s32              g_nRenderItemCount_BA;
extern RenderItem90_BA* g_pRenderItems_BA;
extern s32              g_nRenderPoolWant_BA;
extern s64              g_nRenderPoolCur_BA;
extern s64              g_nRenderPoolCap_BA;
extern u64              g_nRenderPool58_BA;
extern u64              g_nRenderPool68_BA;
extern __m128i          g_vRenderPool70_BA;
extern u64              g_nRenderPool80_BA;
extern s32              g_nRenderFlagEnd_BA;
}

// ============================================================================
// T1 Clean Tiny & Small Functions (1B - 64B)
// ============================================================================






// @decomp va=0x14023d780 symbol=ThreadSlots_SyncAllLocks status=cleaned name=sub_14023d780 subsys=engine_core
extern "C" DECOMP_NOINLINE void ThreadSlots_SyncAllLocks()
{
    for (s32 i = 0; i < 16; ++i)
    {
        AcquireSRWLockExclusive(&g_ThreadLocks_BA[i]);
        ReleaseSRWLockExclusive(&g_ThreadLocks_BA[i]);
    }
}



// @decomp va=0x14023bf40 symbol=Mod_LoadLevelAndNotify status=cleaned name=sub_14023bf40 subsys=engine_core
extern "C" DECOMP_NOINLINE void Mod_LoadLevelAndNotify(void* pLevel, void* pArg2)
{
    if (pLevel)
        Mod_LoadLoadscreenPakForLevel_BA(pLevel);
    reinterpret_cast<ILevelLoader138_BA*>(g_LevelLoaderMem_BA)->Load138(pLevel, pArg2);
}

// @decomp va=0x1402476a0 symbol=MatchSlot_ResetTimestamp status=cleaned name=sub_1402476a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void MatchSlot_ResetTimestamp(MatchSearchSlot_BA* self)
{
    if (!self->m_bActive00)
        return;
    self->m_bAborting01 = 0;
    self->m_bFlagECB0 = 0;
    self->m_bFlag18 = 1;
    self->m_bFlagF838 = 0;
    float flNow = (float)Plat_FloatTime_BA();
    self->m_bFlag0C = 0;
    self->m_flStartTime10 = flNow;
}



// ============================================================================
// T2 Clean Medium Functions (69B - 137B)
// ============================================================================


















// ============================================================================
// T3 Clean Large Functions (202B - 504B)
// ============================================================================

// @decomp va=0x140467b80 symbol=TSListTests_RunHarness status=cleaned name=sub_140467b80 subsys=engine_core
extern "C" DECOMP_NOINLINE void TSListTests_RunHarness(bool bExtra)
{
    CRT_srand_BA(Plat_MSTime_BA());
    _InterlockedExchange(&g_TSAtomicA_BA, 0);
    (void)g_TSAtomicA_BA;
    _InterlockedExchange(&g_TSAtomicB_BA, 0);
    (void)g_TSAtomicB_BA;
    _InterlockedExchange(&g_TSAtomicC_BA, 0);
    (void)g_TSAtomicC_BA;
    _InterlockedExchange(&g_TSAtomicD_BA, 0);
    (void)g_TSAtomicD_BA;
    g_bTSFlag_BA = 0;
    _InterlockedExchange(&g_TSAtomicE_BA, 0);
    long c = g_TSAtomicE_BA;
    _InterlockedExchange(&g_TSAtomicF_BA, c);
    (void)g_TSAtomicF_BA;
    CRT_memset_BA(g_pTSBuf_BA, 0, (size_t)g_nTSCount_BA * 4);
    void* pHandle = TSList_RunThreads_BA(g_TSWorkerFn_BA, g_nTSThreads_BA, bExtra ? g_nTSExtra_BA : 0);
    TSList_Setup_BA();
    TSList_Wait_BA();
    TSList_Cleanup_BA(pHandle);
}

// ============================================================================
// Batch T_CLONES: Probe 1 Representative From Each Massive Clone Family
// ============================================================================

struct IMemAlloc28_CL
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0;
    virtual void Free28(void* p) = 0; // +0x28
};

struct GlobalUtlMem_CL
{
    void* m_pMem;
    s64   m_nAlloc;
    s64   m_nGrow;
};

struct RBLinksU16_CL
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad[0x10]; // total 0x18
};

struct RBLinksS32_CL
{
    s32 m_Left;
    s32 m_Right;
    s32 m_Parent;
    s32 m_Tag;
    u8  m_pad[0x08]; // total 0x18
};

struct RBTreeU16_CL
{
    u64            m_pad00;
    RBLinksU16_CL* m_pElements; // +0x08
    u8             m_pad10[0x10];
    u16            m_Root;      // +0x20
};

struct RBTreeS32_CL
{
    u64            m_pad00;
    RBLinksS32_CL* m_pElements; // +0x08
    u8             m_pad10[0x10];
    s32            m_Root;      // +0x20
};

struct NetMsgBase_CL
{
    void* m_vtable;   // +0x00
    u8    m_pad08[0x18];
    void* m_pMem20;   // +0x20
    s64   m_nAlloc28; // +0x28
    s64   m_nGrow30;  // +0x30
    s32   m_nSize38;  // +0x38
};

struct CmdOffsetStr_CL
{
    u64 m_pad00;
    s64 m_nOff08;
    u8  m_Base10[1];
};

struct UtlLLNode10_CL
{
    u64 m_Val00;
    u16 m_Prev08;
    u16 m_Next0A;
    u32 m_pad0C;
};

struct UtlLLGlob_CL
{
    UtlLLNode10_CL* m_pMem00;   // +0x00
    u8              m_pad08[0x10];
    u16             m_Head18;   // +0x18
    u16             m_Tail1A;   // +0x1A
    u16             m_FirstFree1C; // +0x1C
    u16             m_ElemCount1E; // +0x1E
    u16             m_NumAlloc20;  // +0x20
    u16             m_LastAlloc22; // +0x22
};

extern "C" {
extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

extern IMemAlloc28_CL* g_pMemAlloc_CL;
extern IMemAlloc28_CL* CreateGlobalMemAlloc_CL();
extern GlobalUtlMem_CL g_UtlMem_CL;

extern void* VGui_GetSymMgr_CL();
extern void* VGui_LookupSym_CL(void* pMgr, const char* pszName);

extern RBLinksU16_CL* RBTreeU16_Links_CL(RBTreeU16_CL* self, u16 i);
extern void RBTreeU16_RotLeft_CL(RBTreeU16_CL* self, u16 i);
extern void RBTreeU16_RotRight_CL(RBTreeU16_CL* self, u16 i);

extern RBLinksS32_CL* RBTreeS32_Links_CL(RBTreeS32_CL* self, s32 i);
extern void RBTreeS32_RotLeft_CL(RBTreeS32_CL* self, s32 i);
extern void RBTreeS32_RotRight_CL(RBTreeS32_CL* self, s32 i);

extern void* g_NetMsgVTable_CL[];
extern void  NetMsg_FreePlacement_CL(void* p, size_t sz);

extern s32  g_nCmdActive_CL;
extern u8   g_CmdCS_CL[40];
extern u8   g_CmdBuf_CL[16];
extern void CmdBuf_AddText_CL(void* pBuf, const char* pszText, s32 zero, s32 neg1);

extern void* g_pPlaylistsRoot_CL;
extern void* g_pPlaylistCur_CL;
extern void* KV_FindKey_CL(void* pKV, const char* pszKey, bool bCreate);
extern const char* KV_GetStr_CL(void* pKV, const char* pszKey, const char* pszDef);
extern s32   CRT_atoi_CL(const char* s);

extern UtlLLGlob_CL g_UtlLL_CL;
}

// Family 1 (18 clones, 1692B): 0x1401e0310 Global CUtlMemory dtor

// Family 2 (10 clones, 1060B): 0x1402818f0 Magic static panel symbol lookup

// Family 3 (8 clones, 1336B): 0x1401ea0e0 CUtlRBTree<T, u16>::Links

// Family 4 (5 clones, 709B): 0x1401f8a50 CUtlRBTree<T, s32>::Links

// Family 5 (7 clones, 4072B): 0x1401eacf0 CUtlRBTree<T, u16>::InsertRebalance

// Family 6 (3 clones, 1710B): 0x1401f8ae0 CUtlRBTree<T, s32>::InsertRebalance

// Family 7 (4 clones, 644B): 0x1401fb290 NetMsg dtor

// Family 8 (4 clones, 376B): 0x1401fb380 CLC_ClaimClientSidePickup::vfunc_0

// Family 9 (4 clones, 432B): 0x140212a20 CmdBuf_ForwardOffsetStr

// Family 10 (3 clones, 554B): 0x140279960 Playlists_IsVisible

// Family 11 (3 clones, 395B): 0x1402236b0 UtlLinkedList_RemoveAll


// ============================================================================
// Batch S1: Direct-Call-Heavy Tier1 & Container Functions
// ============================================================================

struct RBNode10_S1
{
    s32 m_nLeft;
    s32 m_nRight;
    s32 m_nParent;
    s32 m_nColor;
};

struct ConCmdArgs_S1
{
    u32         m_n00;
    s32         m_nArgc04;
    u8          m_pad08[0x410];
    const char* m_pArg1_418;
    const char* m_pArg2_420;
};

struct NetU64Entry10_S1
{
    u64 m_nKey00;
    u64 m_nMeta08;
};

struct NetU64Tbl16_S1
{
    u8                m_pad00[0x28];
    s32               m_nCount28;
    u32               m_pad2C;
    NetU64Entry10_S1* m_pEntries30;
};

struct ICmdLineBase_S1
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0;
    virtual s32  FindParm58(const char* psz) = 0; // +0x58 (11)
    u8          m_pad08[0x20];
    s32         m_nArgc28;
    u32         m_pad2C;
    const char* m_ppArgv30[256];
};

struct KVChildNode_S1
{
    u8              m_pad00[3];
    u8              m_cCase1_03;
    u8              m_pad04[0x26];
    u16             m_wCase2_2A;
    u32             m_pad2C;
    KVChildNode_S1* m_pPeer30;
    KVChildNode_S1* m_pSub38;
};

struct IKVNameSys20_S1
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual const char* GetName20(u32 nSym) = 0; // +0x20 (4)
};

struct MspaceObj_S1
{
    u8  m_pad00[0x368];
    u32 m_nFlags368;
    u8  m_pad36C[0x34];
    u32 m_nVal3A0;
};

struct KeyValBool_S1
{
    u8  m_pad00[0x18];
    s32 m_nVal18;
    u8  m_pad1C[0x0C];
    u8  m_nType28;
};

struct StrDictSub_S1
{
    u8  m_pad00[0x10];
    u16 m_wMax10;
    u8  m_pad12[0x14];
    u16 m_wCap26;
};

struct StrDictWrap_S1
{
    u8            m_pad00[0x10];
    StrDictSub_S1 m_Sub10;
};

struct ClientMsg34_S1
{
    u8   m_pad00[0x20];
    char m_szName20[256];
};

extern "C" {
extern __declspec(dllimport) void  __stdcall EnterCriticalSection(void* cs);
extern __declspec(dllimport) void  __stdcall LeaveCriticalSection(void* cs);
extern __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddr, size_t dwSize, u32 flAllocType, u32 flProtect);

extern RBNode10_S1* RBTree_GetNode_S1(void* self, s32 idx);
extern bool         Med3_Less_S1(u64* pPred, const u64* a, const u64* b);

extern u8   DispatchCheck_S1(void* self, s32 nType, void (*pfn)());
extern void DispatchCbA_S1();
extern void DispatchCbB_S1();
extern void DispatchCbC_S1();
extern void DispatchCbD_S1();

extern s32  CRT_atoi_S1(const char* s);
extern s32  g_nBenchCount_S1;
extern void* g_pBenchObj_S1;
extern u8   g_BenchTarget_S1[16];
extern void Bench_SetThreads_S1(s32 n);
extern void Bench_Run_S1();

extern void BitBuf_WriteUBitLong_S1(void* pBuf, u32 nVal, s32 nBits);
extern u8   g_CmdLineCS_S1[40];

extern s32  CRT_tolower_S1(s32 c);
extern u32  g_PearsonTbl_S1[256];

extern u8   g_KVNameSysBuf_S1[16];
extern s32  V_snprintf_S1(char* dst, size_t maxLen, const char* fmt, ...);
extern void* KV_FindOrCreate_S1(KVChildNode_S1* self, const char* pszName);

extern void          Mspace_InitParams_S1();
extern u64           g_nMspaceGran_S1;
extern u64           g_nMspacePage_S1;
extern MspaceObj_S1* Mspace_InitState_S1(void* pMem, u64 nSize);

extern u16* StrDict_GetSlot_S1(StrDictSub_S1* pSub, u16 idx);
extern void ClientState_OnStr34_S1(const char* psz);
}















// ============================================================================
// Batch R2: Clean Leaf & Single-Branch Tier1 / Engine Functions
// ============================================================================

struct InitObj5C_R2
{
    u64 m_pad00;
    u64 m_q08;
    u64 m_q10;
    u64 m_q18;
    u64 m_q20;
    u16 m_w28;
    u16 m_pad2A;
    u32 m_pad2C;
    u64 m_q30;
    u32 m_n38;
    u32 m_n3C;
    u64 m_q40;
    u64 m_q48;
    u64 m_q50;
    u32 m_n58;
};

struct CompactSlot28_R2
{
    u16 m_wIdx00;
    u8  m_pad02;
    u8  m_bFlag03;
    u8  m_pad04[0x24];
};
static_assert(sizeof(CompactSlot28_R2) == 0x28, "CompactSlot28_R2 size");

struct BitBufWrite_R2
{
    u8* m_pData00;   // +0x00
    u32 m_nBytes08;  // +0x08
    s32 m_nMaxBits0C;// +0x0C
    s32 m_nCurBit10; // +0x10
    u8  m_bOver14;   // +0x14
};

struct BikItemDC_R2
{
    u8  m_pad00[0xDC];
    s32 m_nDC;
    s32 m_nE0;
};

struct BikListSlot10_R2
{
    BikItemDC_R2* m_pItem00;
    u64           m_pad08;
};

struct BikMgr_R2
{
    u64               m_pad00;
    BikListSlot10_R2* m_pSlots08;
};

struct ModelIdxEntry24_R2
{
    s32 m_nBoundsIdx00;
    u8  m_pad04[0x20];
};
static_assert(sizeof(ModelIdxEntry24_R2) == 0x24, "ModelIdxEntry24_R2 size");

struct ModelBounds20_R2
{
    Vec3_BA m_vMins00;
    u32     m_pad0C;
    Vec3_BA m_vMaxs10;
    u32     m_pad1C;
};
static_assert(sizeof(ModelBounds20_R2) == 0x20, "ModelBounds20_R2 size");

struct TexVolObj_R2
{
    u32 m_pad00;
    s32 m_nDim04;
    s32 m_nDim08;
    s32 m_nDim0C;
    u8  m_pad10[0x110];
    s32 m_nFmt120[0xE0]; // +0x120..+0x49F
    u32 m_nBitMask4A0;   // +0x4A0
};

struct ClientStateMsg30_R2
{
    u8   m_pad00[0x20];
    u32  m_nA20;
    u32  m_nB24;
    u16* m_pWords28;
};

struct MDLCacheSlot18_R2
{
    u8      m_pad00[0x10];
    void*** m_ppEntry10;
};

struct ClientState18_R2
{
    u8  m_pad00[0x88];
    s32 m_nState88;
};

struct ClientMsg18_R2
{
    u8  m_pad00[0x20];
    u32 m_n20;
    u32 m_n24;
    u32 m_n28;
    u32 m_n2C;
    u32 m_n30;
    u8  m_Data34[4];
};

#define VF_PAD_R2(n) virtual void S##n() = 0
#define VF_PAD8_R2(p) VF_PAD_R2(p##0); VF_PAD_R2(p##1); VF_PAD_R2(p##2); VF_PAD_R2(p##3); VF_PAD_R2(p##4); VF_PAD_R2(p##5); VF_PAD_R2(p##6); VF_PAD_R2(p##7)

struct IClientNet158_R2
{
    VF_PAD8_R2(n0); VF_PAD8_R2(n1); VF_PAD8_R2(n2); VF_PAD8_R2(n3); VF_PAD8_R2(n4);
    VF_PAD_R2(n50); VF_PAD_R2(n51); VF_PAD_R2(n52); // 43 = 0x158
    virtual void Dispatch158(u32 a, u32 b, void* c, u32 d, u32 e, u32 f) = 0; // +0x158
};

struct IModelCacheObj_R2
{
    VF_PAD_R2(m0); VF_PAD_R2(m1); VF_PAD_R2(m2); VF_PAD_R2(m3);
    virtual const char* GetName20(void* pModel) = 0; // +0x20 (4)
    VF_PAD_R2(m5);
    virtual void* GetInfo30(void* pModel) = 0;       // +0x30 (6)
    VF_PAD_R2(m7);
    virtual void* LoadModel40(void* pArg) = 0;       // +0x40 (8)
};

struct IModelInfoSelf_R2
{
    VF_PAD_R2(s0);
    virtual void* GetModel08(s32 idx) = 0; // +0x08 (1)
};

struct IMDLCache68_R2
{
    VF_PAD8_R2(d0); VF_PAD_R2(d10); VF_PAD_R2(d11); VF_PAD_R2(d12); VF_PAD_R2(d13); VF_PAD_R2(d14); // 13 = 0x68
    virtual u8* GetHdr68(u16 hMDL, s32 zero) = 0; // +0x68
};

struct StaticPropEntry20_R2
{
    u16 m_hMDL00;
    u8  m_pad02[0x1E];
};

struct EngineObj_R2
{
    u64 m_pad00;
    s32 m_n08;
    s32 m_n0C;
};

struct HunkStat_R2
{
    const char* m_pszName;
    u32         m_nSize;
};

struct ColorArg_R2
{
    u8 r, g, b, a;
};

extern "C" {
extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

extern u32 g_PearsonTbl_R2[256];
extern CompactSlot28_R2 g_CompactSlots_R2[512];
extern u16              g_nCompactCount_R2;
extern s32              g_CompactOrder_R2[512];
extern u32              g_WriteBitMasks_R2[32][33];

extern s32                g_nModelBoundsCount_R2;
extern ModelIdxEntry24_R2* g_pModelIdxArr_R2;
extern ModelBounds20_R2*  g_pModelBoundsArr_R2;
extern u64                g_FmtSizeTbl_R2[64];

extern u32  g_nNetStateA_R2;
extern u32  g_nNetStateB_R2;
extern s32  g_nNetWordCount_R2;
extern u16* g_pNetWords_R2;

extern void* MDLCache_FindModel_R2(void* self, u16 hMDL, s32 zero);
extern u8                g_MDLCacheCS_R2[40];
extern MDLCacheSlot18_R2* g_pMDLCacheArr_R2;

extern u32        Hunk_GetSize_R2();
extern HunkStat_R2 g_HunkStat_R2;
extern s32        g_nHunkCount_R2;

extern IClientNet158_R2* g_pClientNet158_R2;
extern s32  Str_CmpIgnoreCase_R2(const char* a, const char* b);
extern char g_szKey402_R2[16];
extern char g_szDst402_R2[16];
extern s32  g_nFlag402_R2;

extern u8               g_ModelCacheObj_R2[16];
extern IMDLCache68_R2*  g_pMDLCache68_R2;
extern StaticPropEntry20_R2* g_pStaticProps_R2;

extern s32  Engine_InitStage_R2(EngineObj_R2* self, void* a2, bool a1);
extern void Engine_PostInit_R2();
}

































// ============================================================================
// Batch F4: SplitClient, CBik, KeyValues, StringTable, CommandLine & Helpers
// ============================================================================

#define VP1_F4(p, i) virtual void p##_##i() = 0
#define VP4_F4(p, b) VP1_F4(p, b##_0); VP1_F4(p, b##_1); VP1_F4(p, b##_2); VP1_F4(p, b##_3)
#define VP8_F4(p, b) VP4_F4(p, b##_a); VP4_F4(p, b##_b)
#define VP16_F4(p, b) VP8_F4(p, b##_a); VP8_F4(p, b##_b)

struct ISplitMgr28_F4
{
    VP4_F4(sm, 0); VP1_F4(sm, 4);
    virtual s32 GetSlot28() = 0; // +0x28 (5)
};

struct SplitSlot56_F4
{
    u8  m_pad00[0x18D2C];
    s32 m_nTick18D2C;   // +0x18D2C
    s32 m_nVec[3];      // +0x18D30
    s32 m_nVal18D3C;    // +0x18D3C
    s32 m_nIdx18D40;    // +0x18D40
    s32 m_nMin18D44;    // +0x18D44
    u8  m_padEnd[0x34A28 - 0x18D48];
};
static_assert(sizeof(SplitSlot56_F4) == 0x34A28, "SplitSlot56_F4");

struct VecGrowItem_F4
{
    u64 m_a;
    u64 m_b;
};

struct VecGrowObj_F4
{
    VecGrowItem_F4* m_pData;  // +0x00
    u32             m_nSize;  // +0x08
    u32             m_nCap;   // +0x0C
    u32             m_nMin;   // +0x10
    u32             m_nMax;   // +0x14
};

struct BikSubItem_F4
{
    s32 m_nState00; // +0x00
};

struct BikNode10_F4
{
    BikSubItem_F4* m_pObj00; // +0x00
    u16            m_wPrev08;// +0x08
    u16            m_wNext0A;// +0x0A
    u32            m_pad0C;  // total 0x10
};

struct CBikObj15_F4
{
    VP16_F4(bk, 0);
    virtual u16 FindActive80() = 0; // +0x80 (16)
    u8           m_pad08[0x30];
    BikNode10_F4* m_pNodes38;       // +0x38
    u8           m_pad40[0x14];
    u16          m_wFreeHead54;     // +0x54
};

struct KVNode_F4
{
    u8         m_pad00[3];
    u8         m_nLo03;    // +0x03
    u8         m_pad04[0x26];
    u16        m_wHi2A;    // +0x2A
    u32        m_pad2C;
    KVNode_F4* m_pPeer30;  // +0x30
    KVNode_F4* m_pSub38;   // +0x38
};

struct ISymTbl20_F4
{
    VP4_F4(st, 0);
    virtual const char* GetStr20(u32 id) = 0; // +0x20 (4)
};

struct INetDict48_F4
{
    VP8_F4(nd, 0); VP1_F4(nd, 8);
    virtual void* GetItem48(s32 idx) = 0; // +0x48 (9)
};

struct NetStrTable14_F4
{
    u8             m_pad00[0x20];
    s32            m_nTick20;  // +0x20
    u8             m_pad24[0x24];
    INetDict48_F4* m_pDict48;  // +0x48
    INetDict48_F4* m_pDict50;  // +0x50
};

struct IIdItem40_F4
{
    VP8_F4(id, 0);
    virtual s32 GetId40() = 0; // +0x40 (8)
};

struct IdListObj_F4
{
    u8             m_pad00[0x178];
    IIdItem40_F4** m_ppItems178; // +0x178
    u8             m_pad180[0x10];
    s32            m_nCount190;  // +0x190
};

struct CCommandLineObj_F4
{
    VP8_F4(cl, 0); VP1_F4(cl, 8); VP1_F4(cl, 9); VP1_F4(cl, 10);
    virtual s32 CheckParm58(const char* pszKey) = 0; // +0x58 (11)
    u8           m_pad08[0x20];
    s32          m_nCount28;   // +0x28
    u32          m_pad2C;
    const char*  m_ppArgs30[1];// +0x30
};

struct ISndMgr68_F4
{
    VP8_F4(sn, 0); VP1_F4(sn, 8); VP1_F4(sn, 9); VP1_F4(sn, 10);
    virtual void V58(u16 h) = 0;        // +0x58 (11)
    VP1_F4(sn, 12);
    virtual void V68(u16 h, u16 id) = 0;// +0x68 (13)
};

struct SndObjAF4_F4
{
    u16 m_wId00;       // +0x00
    u8  m_pad02[0x106];
    u16 m_wState108;   // +0x108
    u8  m_pad10A[0x61E];
    u8  m_Sub728[8];   // +0x728
};

struct IModelGetter70_F4
{
    VP8_F4(mg, 0); VP4_F4(mg, 8); VP1_F4(mg, 12); VP1_F4(mg, 13);
    virtual u8* GetModel70() = 0; // +0x70 (14)
};

struct IModelInfo30_F4
{
    VP4_F4(mi, 0); VP1_F4(mi, 4); VP1_F4(mi, 5);
    virtual u8* GetStudio30(u8* pModel) = 0; // +0x30 (6)
};

struct TraceHitObj_F4
{
    u8                 m_bFlags00; // +0x00
    u8                 m_pad01[0x13];
    u32                m_nVal14;   // +0x14
    IModelGetter70_F4* m_pEnt18;   // +0x18
    u8                 m_b20;      // +0x20
    u8                 m_bSurf21;  // +0x21
    u16                m_wSurf22;  // +0x22
    u32                m_nProps24; // +0x24
    const char*        m_pszName28;// +0x28
};

struct CmdArgs98_F4
{
    s32         m_pad00;
    s32         m_nArgc;     // +0x04
    u8          m_pad08[0x410];
    const char* m_ppArgv[4]; // +0x418
};

struct IRdr150_F4
{
    VP16_F4(rd, 0); VP16_F4(rd, 16); VP8_F4(rd, 32); VP1_F4(rd, 40); VP1_F4(rd, 41);
    virtual void V150(s32 val) = 0; // +0x150 (42)
};

struct EntryPtr08_F4
{
    u64   m_pad00;
    void* m_pKey08;
};

extern ISndMgr68_F4* g_pSndMgr_F4;

extern "C" {
extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

extern u8   g_SplitObj_F4[0x100000];
extern void VecGrow_Reserve_F4(VecGrowObj_F4* self, u32 newCap);
extern void VecGrow_DestroyItem_F4(VecGrowItem_F4* pItem);

extern void Bik_DestroySub_F4(BikSubItem_F4* p);
extern void SizedDelete_F4(void* p, u64 sz);
extern void Bik_UnlinkNode_F4(void* pList, u16 h);

extern u8   g_SymTblObj_F4[64];
extern s32  Atoi_F4(const char* s);
extern s32  V_snprintf_F4(char* dst, s32 cap, const char* fmt, ...);
extern void* KV_FindOrCreate_F4(KVNode_F4* self, const char* key);

extern bool NetStr_SetData_F4(void* pItem, s32 tick, s32 len, const void* pData);
extern void NetStr_OnChanged_F4(NetStrTable14_F4* self, s32 idx, void* pItem);

extern u8   g_CmdLineCS_F4[40];

extern u32  g_hJob27C_F4;
extern void JT_WaitForJob_F4(u32 h, s32 a, s64 b);
extern s32  g_nJobItems27C_F4;
extern u16* g_pJobItems27C_F4;
extern void Job27C_Process_F4(u16 id);

extern void SndObj_Reset728_F4(void* pSub, void* pArg);
extern u8   g_ModelInfoObj_F4[64];

extern void* g_pKVRoot_F4;
extern void* KV_FindKey_F4(void* pKV, const char* key, bool bCreate);
extern const char* KV_GetString_F4(void* pKV, const char* key, const char* defVal);

extern s32  StrToL_F4(const char* s, char** end, s32 base);
extern u8   g_RdrObj150_F4[64];

extern u8             g_ListCS268_F4[40];
extern s32            g_nListCnt268_F4;
extern EntryPtr08_F4** g_ppList268_F4;
}









// @decomp va=0x1402af420 symbol=Sound_ResetAndDispatch status=cleaned name=sub_1402af420 subsys=engine_core
extern "C" DECOMP_NOINLINE void Sound_ResetAndDispatch(SndObjAF4_F4* self, void* pArg, u16 h)
{
    if (!pArg || h == 0xFFFF)
        return;
    SndObj_Reset728_F4(self->m_Sub728, pArg);
    if (self->m_wState108 != 0xFFFF)
        g_pSndMgr_F4->V68(h, self->m_wId00);
    else
        g_pSndMgr_F4->V58(h);
}





// ============================================================================
// Batch U1: Playlists, KeyValues Traversal & Engine Core Utilities
// ============================================================================

struct KeyValPL_U1
{
    u8           m_pad00[3];
    u8           m_nCaseLo03;
    u8           m_pad04[0x24];
    u8           m_nType28;
    u8           m_pad29;
    u16          m_wCaseHi2A;
    u32          m_pad2C;
    KeyValPL_U1* m_pPeer30;
    KeyValPL_U1* m_pSub38;
};

struct IKVNameSys_U1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual const char* GetStringForSymbol(s32 nSym) = 0; // +0x20
};

struct IServerGamemode_U1
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0;
    virtual void SetGamemode70(const char* pszName) = 0; // +0x70
};

struct INetSlotReset_U1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void Reset10(s32 nIdx) = 0; // +0x10
};

struct PlaylistOverride_U1
{
    u8   m_pad00[0x80];
    char m_szValue80[1];
};

struct ConCmdArgs_U1
{
    s32         m_nPad00;
    s32         m_nArgc04;
    u8          m_pad08[0x408];
    const char* m_ppArgv410[64]; // +0x410 (arg1 at +0x418, arg2 at +0x420)
};

struct NetSlotTables_U1
{
    u8  m_pad00[0x2D07600];
    u16 m_Flags2D07600[0x4000];  // +0x2D07600 (0x8000 bytes)
    u16 m_Short2D0F600[0x4000];  // +0x2D0F600 (0x8000 bytes)
    u16 m_Short2D17600[0x4000];  // +0x2D17600 (0x8000 bytes)
    u8  m_Byte2D1F600[0x4000];   // +0x2D1F600 (0x4000 bytes)
    u64 m_Qword2D23600[0x4000];  // +0x2D23600 (0x20000 bytes)
    u64 m_Qword2D43600[0x4000];  // +0x2D43600
};

struct RateLimiter_U1
{
    double       m_flInterval00;
    volatile s64 m_nLastTick08;
};

extern "C" {
extern __declspec(dllimport) s32 __stdcall QueryPerformanceCounter(s64* lpPerformanceCount);
extern __declspec(dllimport) s32 __stdcall QueryPerformanceFrequency(s64* lpFrequency);

extern KeyValPL_U1*         g_pPlaylistsRoot_U1;
extern KeyValPL_U1*         g_pGamemodesRoot_U1;
extern KeyValPL_U1*         g_pCurPlaylist_U1;
extern KeyValPL_U1*         g_pDefaultsKV_U1;
extern u8                   g_KVNameSysMem_U1[16];
extern u8                   g_bPlaylistsLoaded_U1;
extern char                 g_szCurPlaylist_U1[0x20];
extern char                 g_szSavedPlaylist_U1[0x20];
extern char                 g_szPendingMap_U1[0x200];
extern char                 g_szPendingPlaylist_U1[0x20];
extern s32                  g_nPlaylistState_U1;
extern s32                  g_nPlaylistFlag_U1;
extern u8                   g_CmdCS_U1[40];
extern u8                   g_CmdBuf_U1[16];
extern IServerGamemode_U1*  g_pServerGamemode_U1;
extern void*                g_pDedicatedFlag_U1;
extern u8                   g_bPlaylistLaunchFlag_U1;
extern NetSlotTables_U1     g_NetSlotTables_U1;
extern INetSlotReset_U1*    g_pNetSlotReset_U1;
extern void*                (*g_pfnStrDupAlloc_U1)(u32 nBytes, s32 nAlign);

extern const char*          KV_GetString_U1(KeyValPL_U1* pKV, const char* pszKey, const char* pszDef);
extern const char*          KV_GetNameCall_U1(KeyValPL_U1* pKV);
extern PlaylistOverride_U1* Playlists_FindOverride_U1(const char* pszVar);
extern s32                  V_stricmp_U1(const char* a, const char* b);
extern s32                  CRT_atoi_U1(const char* s);
extern char*                CRT_strncpy_U1(char* dst, const char* src, size_t n);
extern void*                CRT_memcpy_U1(void* dst, const void* src, size_t n);
extern s32                  V_snprintf_U1(char* dst, s32 maxLen, const char* fmt, ...);
extern void                 Playlists_OnChangedA_U1();
extern void                 Playlists_OnChangedB_U1(s64 nMaxTeams);
extern void                 CmdBuf_InsertText_U1(void* pBuf, const char* pszText, s32 nZero, s32 nNeg1);
extern void                 Playlists_OnGamemodeSelected_U1(const char* pszGamemode);
extern bool                 Playlists_SetCurrent_Call_U1(const char* pszName);
extern KeyValPL_U1*         Playlists_GetGamemodeKV_Call_U1(KeyValPL_U1* pPlaylist, u8 nIdx);
extern u8                   Playlists_GetGamemodeCount_Call_U1(KeyValPL_U1* pPlaylist);
extern KeyValPL_U1*         Playlists_GetMapsKV_Call_U1(KeyValPL_U1* pPlaylist, u8 nIdx);
extern KeyValPL_U1*         Playlists_GetMapKV_Call_U1(KeyValPL_U1* pPlaylist, u8 nGMIdx, u8 nMapIdx);
extern const char*          Playlists_GetVarValue_Call_U1(KeyValPL_U1* pPL, KeyValPL_U1* pGM, const char* pszVar, bool bOverride);
extern const char*          Playlists_GetPlaylistGMVar_Call_U1(const char* pszPL, u8 nIdx, const char* pszVar);
extern void                 Playlists_Launch_Call_U1(const char* pszPlaylist);
}

static __forceinline KeyValPL_U1* KV_GetFirstTrueSubKey_U1(KeyValPL_U1* p)
{
    if (!p)
        return nullptr;
    KeyValPL_U1* pSub = p->m_pSub38;
    while (pSub && pSub->m_nType28 != 0)
        pSub = pSub->m_pPeer30;
    return pSub;
}

static __forceinline KeyValPL_U1* KV_GetNextTrueSubKey_U1(KeyValPL_U1* p)
{
    if (!p)
        return nullptr;
    KeyValPL_U1* pPeer = p->m_pPeer30;
    while (pPeer && pPeer->m_nType28 != 0)
        pPeer = pPeer->m_pPeer30;
    return pPeer;
}

static __forceinline KeyValPL_U1* KV_GetFirstValue_U1(KeyValPL_U1* p)
{
    if (!p)
        return nullptr;
    KeyValPL_U1* pSub = p->m_pSub38;
    while (pSub && pSub->m_nType28 == 0)
        pSub = pSub->m_pPeer30;
    return pSub;
}

static __forceinline KeyValPL_U1* KV_GetNextValue_U1(KeyValPL_U1* p)
{
    if (!p)
        return nullptr;
    KeyValPL_U1* pPeer = p->m_pPeer30;
    while (pPeer && pPeer->m_nType28 == 0)
        pPeer = pPeer->m_pPeer30;
    return pPeer;
}

static __forceinline const char* KV_GetName_U1(KeyValPL_U1* p)
{
    if (p)
        return reinterpret_cast<IKVNameSys_U1*>(g_KVNameSysMem_U1)->GetStringForSymbol(
            ((u32)p->m_wCaseHi2A << 8) | p->m_nCaseLo03);
    return "";
}

static __forceinline size_t InlineStrlen_U1(const char* s)
{
    size_t n = (size_t)-1;
    do
    {
        ++n;
    } while (reinterpret_cast<const char*>(
        _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(s))))[n] != 0);
    return n;
}

static __forceinline s64 Playlists_GetMaxTeamsFromKV_U1(KeyValPL_U1* pKV)
{
    if (!pKV)
        return 2;
    KeyValPL_U1* pDef = g_pDefaultsKV_U1;
    KeyValPL_U1* pVars = KeyValueTree::FindKey<KeyValPL_U1>(pKV, "vars", false);
    KeyValPL_U1* pKey = pVars ? KeyValueTree::FindKey<KeyValPL_U1>(pVars, "max_teams", false) : nullptr;
    if (!pKey)
    {
        if (pDef)
        {
            KeyValPL_U1* pDefVars = KeyValueTree::FindKey<KeyValPL_U1>(pDef, "vars", false);
            if (!pDefVars)
                return 2;
            pKey = KeyValueTree::FindKey<KeyValPL_U1>(pDefVars, "max_teams", false);
        }
        if (!pKey)
            return 2;
    }
    const char* pszVal = KV_GetString_U1(pKey, nullptr, "");
    if (!pszVal)
        return 2;
    return (s64)CRT_atoi_U1(pszVal);
}














// @decomp va=0x140279a20 symbol=Playlists_GetMinMaxPlayers status=cleaned name=sub_140279a20 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 Playlists_GetMinMaxPlayers(const char* pszPlaylist)
{
    KeyValPL_U1* pPL = KeyValueTree::FindKey<KeyValPL_U1>(g_pPlaylistsRoot_U1, pszPlaylist, false);
    if (!pPL)
        return 2;
    s32 nMin = 0x80;
    u32 nCount = Playlists_GetGamemodeCount_Call_U1(pPL);
    for (u32 i = 0; i < (u32)nCount; ++i)
    {
        const char* pszVal = Playlists_GetPlaylistGMVar_Call_U1(pszPlaylist, (u8)i, "max_players");
        if (pszVal)
        {
            s32 nVal = CRT_atoi_U1(pszVal);
            if (nVal < nMin)
                nMin = nVal;
        }
    }
    return (u8)nMin;
}

// @decomp va=0x140279ac0 symbol=Playlists_GetMinMaxTeams status=cleaned name=sub_140279ac0 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 Playlists_GetMinMaxTeams(const char* pszPlaylist)
{
    KeyValPL_U1* pPL = KeyValueTree::FindKey<KeyValPL_U1>(g_pPlaylistsRoot_U1, pszPlaylist, false);
    if (!pPL)
        return 2;
    s32 nMin = 0x80;
    u32 nCount = Playlists_GetGamemodeCount_Call_U1(pPL);
    for (u32 i = 0; i < (u32)nCount; ++i)
    {
        const char* pszVal = Playlists_GetPlaylistGMVar_Call_U1(pszPlaylist, (u8)i, "max_teams");
        if (pszVal)
        {
            s32 nVal = CRT_atoi_U1(pszVal);
            if (nVal < nMin)
                nMin = nVal;
        }
    }
    return (u8)nMin;
}





// @decomp va=0x14027aaf0 symbol=Engine_StrDupAlloc status=cleaned name=sub_14027aaf0 subsys=engine_core
extern "C" DECOMP_NOINLINE char* Engine_StrDupAlloc(const char* pszStr)
{
    if (!pszStr)
        return nullptr;
    u32 nLen = (u32)InlineStrlen_U1(pszStr) + 1;
    char* pDst = (char*)g_pfnStrDupAlloc_U1(nLen, 1);
    CRT_memcpy_U1(pDst, pszStr, nLen);
    return pDst;
}

