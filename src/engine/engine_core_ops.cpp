// Source Engine Core: Leaf Accessors, Thunks, Trace, ModelRender, SendTable, DebugOverlay & Network Helpers

#include "tier0/platform.h"
#include <cstdarg>
#include <cstring>
#include <cmath>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// ============================================================================
// Data Structures
// ============================================================================

struct DataMgrObj_EC
{
    u64 m_pad00;
    s32 m_nVal08;
};

struct DataMgrPtrObj_EC
{
    u64   m_pad00;
    void* m_pVal08;
};

struct NetStrTableObj_EC
{
    u8    m_pad00[0x18];
    s32   m_nVal18;
    s32   m_nVal1C;
    s32   m_nVal20;
    s32   m_nVal24;
    u8    m_pad28[0x10];
    void* m_pVal38;
};

struct SingleUserFilter_EC
{
    u64   m_vtable;
    s32   m_nRecipientIdx; // +0x08
    bool  m_bReliable;     // +0x0C
    u8    m_pad0D[3];
    void* m_pVal10;        // +0x10
};

struct RecipientFilter_EC
{
    u64  m_vtable;
    bool m_bInitMessage;    // +0x08
    bool m_bReliable;       // +0x09
    u8   m_pad0A[0x1E];
    s32  m_nRecipientCount; // +0x28
};

struct ClientStateQuery_EC
{
    u8   m_pad00[0x10];
    bool m_bFlag10; // +0x10
    u8   m_pad11[3];
    s32  m_nVal14;  // +0x14
    s32  m_nVal18;  // +0x18
};

struct NetStrTableContainer_EC
{
    u8  m_pad00[0x30];
    s32 m_nNumTables; // +0x30
};

struct HudElement_EC
{
    u8  m_pad00[0x0C];
    s32 m_nHiddenBits; // +0x0C
};

struct MDLCacheObj_EC
{
    u8  m_pad00[0x60];
    u64 m_Val60;    // +0x60
    u8  m_bFlags68; // +0x68
};

struct DataCacheSec_EC
{
    u8    m_pad00[0x68];
    void* m_pVal68; // +0x68
    u64   m_Val70;  // +0x70
};

struct DebugOverlayItem_EC
{
    u8    m_pad00[0x68];
    void* m_pVal68; // +0x68
};

struct TraceObj_EC
{
    u8    m_pad00[0x10];
    void* m_pVal10; // +0x10
};

struct ModelLoaderHdr_EC
{
    u8  m_pad00[0x2A];
    u16 m_wCount2A; // +0x2A
};

struct NetStrDict_EC
{
    u8  m_pad00[0x32];
    u16 m_wCount32; // +0x32
};

struct EngineVGuiObj_EC
{
    u8    m_pad00[0x40];
    void* m_pVal40; // +0x40
};

struct AviObj_EC
{
    u64   m_vtable;
    void* m_hMainWnd; // +0x08
};

struct BikMatData_EC
{
    u8   m_pad00[0xF9];
    bool m_bValF9; // +0xF9
};

struct BikSlotEntry_EC
{
    BikMatData_EC* m_pMat;
    u64            m_pad08; // stride 0x10
};

struct BikObj_EC
{
    u64              m_vtable;
    BikSlotEntry_EC* m_pSlots; // +0x08
    u8               m_pad10[0x16];
    u16              m_wVal26; // +0x26
};

struct ResMgrRef_EC
{
    u64          m_vtable;
    volatile s32 m_nRefCount; // +0x08
};

struct SendProxyFn_EC
{
    u8 m_pad00[0x48];
    void (*m_pfnProxy)(void*, void*, void*); // +0x48
};

struct SendDecodeCtx_EC
{
    float           m_flVal00;  // +0x00
    float           m_flVal04;  // +0x04
    float           m_flVal08;  // +0x08
    float           m_flVal0C;  // +0x0C
    u8              m_pad10[0x10];
    float           m_Out20[3]; // +0x20..+0x28
    u8              m_pad2C[0x0C];
    SendProxyFn_EC* m_pProxy;   // +0x38
    u8              m_pad40[0x10];
    void*           m_pArg50;   // +0x50
    void*           m_pOut58;   // +0x58
    u8*             m_pProp60;  // +0x60
    void*           m_pBuf68;   // +0x68
};

struct Vec2_EC { float x, y; };
struct Vec3_EC { float x, y, z; };

#pragma pack(push, 4)
struct FrameTimerState_EC
{
    u64   m_nVal00;        // +0x00
    u64   m_nVal08;        // +0x08
    s32   m_nVal10;        // +0x10
    float m_flWeights[24]; // +0x14..+0x73
    u32   m_nVal74;        // +0x74
    u32   m_pad78;
    s32   m_nVal7C;        // +0x7C
    u32   m_pad80;
    s32   m_nTimestamp84;  // +0x84
    s32   m_nVal88;        // +0x88
    u64   m_nVal8C;        // +0x8C
};
#pragma pack(pop)

struct StudioBoneB8_EC
{
    u8  m_pad00[0xB4];
    s32 m_nCollIdx; // +0xB4 (stride 0xB8)
};

struct StudioHdrTrace_EC
{
    u8  m_pad00[0xA4];
    s32 m_nBoneOffset; // +0xA4
    u8  m_padA8[0x16C];
    s32 m_nCollOffset; // +0x214
};

struct BoneCollHdr_EC
{
    s32 m_nOff00;
    s32 m_nOff04;
    s32 m_nOff08;
};

struct BoneCollEntry20_EC
{
    u32    m_nVal00; // +0x10 from hdr
    u32    m_nOff04; // +0x14
    u32    m_nOff08; // +0x18
    u32    m_nOff0C; // +0x1C
    double m_v10;    // +0x20..+0x27
    u32    m_nVal18; // +0x28
    float  m_fl1C;   // +0x2C
};

struct BrushQueryCtx_EC
{
    u8*    m_p00;
    u8*    m_p08;
    u8*    m_p10;
    u8*    m_p18;
    u8*    m_p20;
    u8*    m_p28;
    u32    m_n30;
    u32    m_n34;
    double m_v38;
    u32    m_n40;
    float  m_fl44;
};

struct Vec4f_EC { float v[4]; };

struct TraceResult180_EC
{
    u8       m_pad00[0x30];
    float    m_flFraction; // +0x30
    u8       m_pad34[0x0C];
    Vec4f_EC m_v40;        // +0x40
    u32      m_nVal50;     // +0x50
    u8       m_pad54[0x12C];
};

struct CCommandBuf_EC
{
    s32  m_nArgc;
    s32  m_nArgv0Size;
    u64  m_nVal08;
    u8   m_bFlag10;
    u8   m_pad11[0x5FF];
};

struct ModelLoaderSlot160_EC
{
    u8    m_pad00[0x118];
    Vec3_EC m_Mins; // +0x118
    Vec3_EC m_Maxs; // +0x124
    u8    m_pad130[0x30]; // total 0x160
};

struct ModelLoaderObj_EC
{
    u8                    m_pad00[0x68];
    ModelLoaderSlot160_EC* m_pSlots; // +0x68
};

struct RayShort_EC
{
    Vec3_EC m_Start;       // +0x00
    u32     m_pad0C;       // +0x0C
    Vec3_EC m_Delta;       // +0x10
    u32     m_pad1C;       // +0x1C
    Vec3_EC m_StartOffset; // +0x20
    u32     m_pad2C;       // +0x2C
    Vec3_EC m_Extents;     // +0x30
    u32     m_pad3C;       // +0x3C
    u64     m_pad40;       // +0x40
    float   m_flScale48;   // +0x48
    u32     m_pad4C;       // +0x4C
    u64     m_pMatrix50;   // +0x50
    u32     m_nFlags58;    // +0x58
    u8      m_bIsRay5C;    // +0x5C
    bool    m_bIsSwept5D;  // +0x5D
    u16     m_pad5E;
    u64     m_nVal60;      // +0x60
};

struct Matrix3x4_EC
{
    float m[3][4];
};

struct BitBufRead_EC
{
    u8   m_pad00[0x10];
    s64  m_nDataBits10; // +0x10
    u32  m_nBytes18;    // +0x18
    u8   m_pad1C[8];
    s32  m_nBitsLeft24; // +0x24
    u8*  m_pCur28;      // +0x28
    u8   m_pad30[8];
    u8*  m_pBase38;     // +0x38
};

struct BfWrite_EC
{
    u32* m_pData;     // +0x00
    u32  m_pad08;
    s32  m_nDataBits; // +0x0C
    s32  m_nCurBit;   // +0x10
    u8   m_bOverflow; // +0x14
};

struct DatatableMsg_EC
{
    u8   m_pad00[0x20];
    u64  m_nChecksum20; // +0x20
    char m_szName28[1]; // +0x28
};

struct DatatableEntry_EC
{
    u8  m_pad00[0x18];
    u64 m_nChecksum18; // +0x18
};

struct NetU64Entry_EC
{
    u64 m_nVal;
    s32 m_nTick;
    u32 m_pad0C; // stride 0x10
};

struct NetU64Table_EC
{
    u8              m_pad00[0x1C];
    s32             m_nTick1C;    // +0x1C
    s32             m_nLastTick20;// +0x20
    u32             m_pad24;
    s32             m_nCount28;   // +0x28
    u32             m_pad2C;
    NetU64Entry_EC* m_pEntries30; // +0x30
    s32             m_nHashCount38; // +0x38
    u32             m_pad3C;
    u64*            m_pHashBase40; // +0x40
    s32*            m_pBuckets48;  // +0x48
    u64             m_pad50;
    s32             m_nVal58;      // +0x58
    u32             m_nBucket5C;   // +0x5C
};

struct NetAdrParsed_EC
{
    s32 m_nType;     // +0x00
    u8  m_IP[16];    // +0x04..+0x13
    u16 m_wPort;     // +0x14
    u8  m_pad16;
    u8  m_bFlag17;   // +0x17
};

struct SockAddrIn6_EC
{
    u16 m_wFamily;   // +0x00
    u16 m_wPort;     // +0x02
    u32 m_nFlowInfo; // +0x04
    u8  m_Addr[16];  // +0x08..+0x17
    u32 m_nScopeId;  // +0x18
};

struct NetAdrOut_EC
{
    s32 m_nType;     // +0x00
    u8  m_Addr[16];  // +0x04..+0x13
    u16 m_wPort;     // +0x14
};

struct CmdArgs_EC
{
    s32         m_pad00;
    s32         m_nArgc;     // +0x04
    u8          m_pad08[0x410];
    const char* m_ppArgv[4]; // +0x418 (argv[1] at +0x418, argv[2] at +0x420)
};

struct JobSlot2221A0_EC
{
    u32   m_nVal00;
    u32   m_pad04;
    void* m_pArg08; // stride 0x10
};

struct JobBatchCtx_EC
{
    JobSlot2221A0_EC m_Items[16]; // +0x00..+0xFF
    s32              m_nCount100; // +0x100
    u8               m_pad104[0x28];
    u32              m_hParent12C;// +0x12C
};

struct JTJob_EC
{
    void*        m_pArg;
    void*        m_pfnJob;
    u8           m_nJobType;
    u8           m_bFlags;
    u16          m_nPad12;
    volatile s32 m_nRefCount;
    u32          m_hParent;
    u32          m_nState1C;
    u64          m_nGenPacked;
    u64          m_nReserved28;
    u8           m_pad30[0x10]; // total 0x40
};

struct Utf8Writer_EC
{
    u64 m_pad00;
    u8* m_pCur; // +0x08
};

struct ResListPair_EC
{
    char m_szA[0x104];
    char m_szB[0x104];
};

struct ResListObj_EC
{
    void** m_vtable;    // +0x00
    s32    m_nType;     // +0x08
    u8     m_bFlag;     // +0x0C
    u8     m_pad0D[3];
    u64    m_nVal10;    // +0x10
    u64    m_nVal18;    // +0x18
    u64    m_nVal20;    // +0x20
    u64    m_nVal28;    // +0x28
    u64    m_nVal30;    // +0x30
    u32    m_nVal38;    // +0x38
};

struct ConVarRef_EC
{
    u8          m_pad00[0x58];
    const char* m_pszVal58; // +0x58
};

struct RenderQueueBuf_EC
{
    u8  m_pad00[8];
    u8* m_pData;     // +0x08
    u32 m_nOffset10; // +0x10
};

struct RenderQueueObj_EC
{
    u8  m_pad00[0x16];
    u16 m_wVal16; // +0x16
};

struct RenderCmd10_EC
{
    void* m_pfn;
    u16   m_wVal08;
    u16   m_pad0A;
    u32   m_pad0C;
};

struct ModelRenderInst43_EC
{
    u8  m_pad00[0x4C];
    s32 m_nVal4C; // +0x4C
    u16 m_wVal50; // +0x50
};

struct ModelRenderSlot20_EC
{
    u64                  m_pad00;
    u64                  m_pad08;
    ModelRenderInst43_EC* m_pInst; // +0x10
    u64                  m_pad18; // stride 0x20
};

struct ModelRenderObj_EC
{
    u64                  m_pad00;
    ModelRenderSlot20_EC* m_pSlots; // +0x08
};

struct ModelRenderGlobals_EC
{
    u8    m_pad00[0x178];
    void* m_pVal178; // +0x178
};

struct RenderBatchItem_EC
{
    u8                    m_pad00[0x0E];
    u16                   m_wVal0E; // +0x0E (rax - 0x42)
    u8                    m_pad10[0x40];
    ModelRenderInst43_EC* m_pInst50; // +0x50
    void*                 m_pPtr58;  // +0x58
};

// ============================================================================
// External APIs & Globals
// ============================================================================

extern "C" {
extern void  Engine_Tail_1401e12a0();
extern void  Engine_Tail_141158fcc();
extern void  Engine_Tail_140249d40();
extern void  Engine_Tail_140278f60();
extern void  Engine_Tail_1402430f0();
extern void  Engine_Tail_14031cbd0();
extern void  Engine_Tail_14031d510();
extern void  Engine_Tail_140327540();
extern void  Engine_Tail_14022ffe0();
extern void  Engine_Tail_140210c60();
extern void  DebugOverlay_ClearAllOverlays();
extern void  GetMaterialAtCrossHair();
extern void  Cmd_Exec_f_EC();
extern void  Engine_Tail_140241f30();
extern void  Engine_Tail_14027ac00();
extern void  Engine_Tail_14027ae80();
extern void  Engine_Tail_140287fd0();
extern void  Engine_Tail_1402911d0();
extern void  CRT_Memset_EC(void* dst, int val, size_t n);
extern void  CRT_Strncpy_EC(char* dst, const char* src, size_t n);
extern void  Brush_TraceRay_EC(void* pRay, void* pArg2, const BrushQueryCtx_EC* pCtx, TraceResult180_EC* pTr);
extern void  Trace_Finalize_EC(void* pRay, TraceResult180_EC* pTr);
extern u64*  COM_GetPrintMessageBuffer_EC();
extern s32   CRT_vsnprintf_EC(u64 opts, char* dst, size_t count, const char* fmt, void* loc, va_list ap);
extern s32   V_snprintf_EC(char* dst, s32 maxLen, const char* fmt, ...);
extern void  CCommand_Tokenize_EC(CCommandBuf_EC* pCmd, const char* pszStr);
extern void  Cmd_ForwardToServer_EC(CCommandBuf_EC* pCmd);
extern float SendTable_DecodeFloat_EC(SendDecodeCtx_EC* self, void* pProp, void* pBuf);
extern void  SendTable_DecodeVec3Raw_EC(void* pBuf, float* pOut);
extern void  SendTable_SkipFloat_EC(void* pProp, BitBufRead_EC* pBuf);
extern void  BitBuf_SeekRelative_EC(BitBufRead_EC* pBuf, s64 nBits);
extern void  DebugOverlay_AddBoxRaw_EC(const Matrix3x4_EC* pMat, const Vec3_EC* pMins, const Vec3_EC* pMaxs, s32 r, s32 g, s32 b, s32 a, bool bNoDepth, float flDuration);
extern u32   JT_AllocateJob_EC();
extern void  JT_EnqueueJob_EC(u8 nType, u32 nSlot);
extern void  JT_WakeWorkers_EC(u8 nType, s32 nCount);
extern u32   JTGuts_AddJob_Internal_EC(u8 nType, u32 hParent, void* pfnJob, void* pArg, u32 nSlot, JTJob_EC* pJob);
extern DatatableEntry_EC* Datatable_FindByName_EC(const char* pszName);
extern void  Localize_FormatDisconnect_EC(const char* pszKey, const char** ppArgs, s32 nArgs, char* pOut, s32 nOutSize, void* pUnused);
extern void  COM_ExplainDisconnection_EC(s32 nType, const char* pszMsg);
extern void  CClientState_Disconnect_EC(void* self, bool bShowMainMenu);
extern void  CClientState_BadDatatable_EC(void* self, const DatatableMsg_EC* pMsg, const char* pszKey);
extern void  Con_PrintLine_EC(const char* pszText);
extern void  Con_LogToFile_EC(void* pFile, const char* pszText);
extern void  Console_LogFmt_EC(void* pCtx, s32 nLevel, const char* pszFmt, const char* pszMsg);
extern void  Engine_Error_EC(const char* pszFmt, s32 nVal);
extern bool  NetAdr_ParseString_EC(NetAdrParsed_EC* pOut, const char* pszStr, bool bResolve);
extern u64*  NetU64_InsertHash_EC(void* pHash, u64 nVal, bool* pInserted);
extern void  BfWrite_WriteUBitLong_EC(BfWrite_EC* pBuf, u32 nVal, s32 nBits);
extern void  CmdBuf_InsertText_EC(void* pBuf, const char* pszText, s32 nZero, s32 nNeg1);
extern bool  Sort_CompareItems_EC(void* pCtx, const u64* pA, const u64* pB);
extern void  ResList_PushPair_EC(void* pVec, const ResListPair_EC* pPair);
extern void  CMetricManagerNet_ClassifyUrl_EC(void* pMgr, void* pArg1, const char* pszUrl, void* pArg3, const char* pszMethod, u64 a5, void* pOut, s32 a7, u64 a8, u64 a9, s32 a10, s32 a11, void* pCb, u64 a13, u64 a14, s32 a15, u32 a16, s32 a17);
extern u32   RenderQueue_Flush_EC(RenderQueueObj_EC* pObj, s32 a, s32 b);

extern __declspec(dllimport) s32  __stdcall QueryPerformanceFrequency(s64* lpFreq);
extern __declspec(dllimport) s32  __stdcall QueryPerformanceCounter(s64* lpCount);
extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCS);

extern u8                    g_bQpcInit_EC;
extern s64                   g_nQpcFreq_EC;
extern s64                   g_nQpcFreqDiv1000_EC;
extern s64                   g_nQpcStart_EC;
extern u8                    g_bSimTimeMode_EC;
extern double                g_flSimTime_EC;
extern Vec4f_EC              g_DefaultTraceSurface_EC;
extern u8                    g_bCmdBreakSetInit_EC;
extern u8                    g_CmdBreakSet_EC[256];
extern s32                   g_nRingStrIdx_EC;
extern char                  g_szRingStrBuf_EC[8][512];
extern s32                   g_nDecalAsyncPending_EC;
extern u8                    g_nDecalJobType_EC;
extern JTJob_EC              g_JTJobs_EC[4096];
extern u8                    g_DecalJobFn_EC[1];
extern u32                   g_hDecalAsyncJob_EC;
extern u8                    g_bConPrint1_EC;
extern u8                    g_bConPrint2_EC;
extern void*                 g_pConLogFile_EC;
extern void*                 g_pConsoleCtx_EC;
extern u8                    g_nBatchJobType_EC;
extern u8                    g_BatchJobFn_EC[1];
extern u32                   g_BitWriteMasks_EC[32][33];
extern u8                    g_LoopbackIPv6_EC[16];
extern u8                    g_CmdBufLock_EC[40];
extern u8                    g_CmdBufObj_EC[64];
extern void*                 g_ResListVTable_EC;
extern u32                   g_MetricCvarFlags_EC;
extern ConVarRef_EC*         g_pMetricCvar_EC;
extern u8                    g_MetricMgrObj_EC[8];
extern u8                    g_MetricOutObj_EC[8];
extern u8                    g_MetricCallbackFn_EC[1];
extern u8                    g_bRenderQueueActive_EC;
extern RenderQueueObj_EC*    g_pRenderQueueObj_EC;
extern u16                   g_wRenderQueueVal_EC;
extern u32                   g_nRenderQueueRes_EC;
extern u8                    g_nRenderQueueMask_EC;
extern u8                    g_nRenderQueueBits_EC;
extern u8                    g_RenderQueueCmdId_EC[1];
extern u8                    g_RenderQueueCmdFn_EC[1];
extern RenderQueueBuf_EC*  (*g_pfnRenderQueueAlloc_EC)(void* pId, u32 nSize, u32 nAlign);
extern void                (*g_pfnRenderQueueSubmit_EC)(u32 nSize);
extern ModelRenderGlobals_EC* g_pModelRenderGlobals_EC;
}

// ============================================================================
// Preserved Verified Exact Matches
// ============================================================================

// @decomp va=0x140229920 symbol=ButtonCode_GetJoystickForCode status=cleaned name=sub_140229920 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 ButtonCode_GetJoystickForCode(s32 code)
{
    const s32 offset0 = code - 0x73;
    if ((u32)offset0 > 0xC1)
        return 0;
    if ((u32)offset0 <= 0x7F)
        return offset0 / 32;
    const s32 offset1 = code - 0xF3;
    if ((u32)offset1 <= 0x0F)
        return offset1 / 4;
    const s32 offset2 = code - 0x103;
    if ((u32)offset2 <= 0x2F)
        return offset2 / 12;
    return 0;
}

// ============================================================================
// Tiny Verified Leaf Accessors, Setters & Tail-Calls (3B - 38B)
// ============================================================================

// @decomp va=0x1401dfe40 symbol=Engine_IdentityU32 status=cleaned name=sub_1401dfe40 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 Engine_IdentityU32(u32 v) { return v; }

// @decomp va=0x1401d71d0 symbol=CDataManager_vfunc_5_i32 status=cleaned name=CDataManager::vfunc_5 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CDataManager_vfunc_5_i32(void* /*self*/, const DataMgrObj_EC* pObj) { return pObj->m_nVal08; }

// @decomp va=0x1401e9530 symbol=CNetworkStringTable_vfunc_4 status=cleaned name=CNetworkStringTable::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CNetworkStringTable_vfunc_4(const NetStrTableObj_EC* self) { return self->m_nVal18; }

// @decomp va=0x1401fb0e0 symbol=SingleUserFilter_SetReliable status=cleaned name=shared_vfunc_1fb0e0 subsys=engine_core
extern "C" DECOMP_NOINLINE void SingleUserFilter_SetReliable(SingleUserFilter_EC* self, bool bVal) { self->m_bReliable = bVal; }

// @decomp va=0x1401fb100 symbol=CEngineSingleUserFilter_GetRecipientIndex status=cleaned name=CEngineSingleUserFilter::GetRecipientIndex subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineSingleUserFilter_GetRecipientIndex(const SingleUserFilter_EC* self) { return self->m_nRecipientIdx; }

// @decomp va=0x1401ffca0 symbol=CEngineClient_vfunc_359 status=cleaned name=CEngineClient::vfunc_359 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_vfunc_359(void* /*self*/, const ClientStateQuery_EC* pQ) { return pQ->m_nVal18; }

// @decomp va=0x1401ffcc0 symbol=CEngineClient_vfunc_361 status=cleaned name=CEngineClient::vfunc_361 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_vfunc_361(void* /*self*/, const ClientStateQuery_EC* pQ) { return pQ->m_nVal14; }

// @decomp va=0x14021dc30 symbol=CEngineRecipientFilter_GetRecipientCount status=cleaned name=CEngineRecipientFilter::GetRecipientCount subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineRecipientFilter_GetRecipientCount(const RecipientFilter_EC* self) { return self->m_nRecipientCount; }

// @decomp va=0x14025b070 symbol=CNetworkU64Table_vfunc_5 status=cleaned name=CNetworkU64Table::vfunc_5 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CNetworkU64Table_vfunc_5(const NetStrTableObj_EC* self) { return self->m_nVal24; }

// @decomp va=0x14025b500 symbol=CNetworkU64Table_vfunc_6 status=cleaned name=CNetworkU64Table::vfunc_6 subsys=engine_core
extern "C" DECOMP_NOINLINE void CNetworkU64Table_vfunc_6(NetStrTableObj_EC* self, s32 v) { self->m_nVal1C = v; }

// @decomp va=0x14025c570 symbol=NetStrTable_GetVal1C status=cleaned name=shared_vfunc_25c570 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 NetStrTable_GetVal1C(const NetStrTableObj_EC* self) { return self->m_nVal1C; }

// @decomp va=0x14025c580 symbol=NetStrTable_SetVal20 status=cleaned name=shared_vfunc_25c580 subsys=engine_core
extern "C" DECOMP_NOINLINE void NetStrTable_SetVal20(NetStrTableObj_EC* self, s32 v) { self->m_nVal20 = v; }

// @decomp va=0x14025e690 symbol=CNetworkStringTableContainer_GetNumTables status=cleaned name=CNetworkStringTableContainer::GetNumTables subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CNetworkStringTableContainer_GetNumTables(const NetStrTableContainer_EC* self) { return self->m_nNumTables; }

// @decomp va=0x140297960 symbol=CHudElement_SetHiddenBits status=cleaned name=CHudElement::SetHiddenBits subsys=engine_core
extern "C" DECOMP_NOINLINE void CHudElement_SetHiddenBits(HudElement_EC* self, s32 nBits) { self->m_nHiddenBits = nBits; }

// @decomp va=0x1402b3800 symbol=Engine_IdentityFloatArg1 status=cleaned name=shared_vfunc_2b3800 subsys=engine_core
extern "C" DECOMP_NOINLINE float Engine_IdentityFloatArg1(void* /*a*/, float v) { return v; }

// @decomp va=0x1401e11a0 symbol=Engine_TailJump_1e11a0 status=cleaned name=sub_1401e11a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_TailJump_1e11a0() { Engine_Tail_1401e12a0(); }

// @decomp va=0x1401e39a0 symbol=CMDLCache_vfunc_9 status=cleaned name=CMDLCache::vfunc_9 subsys=engine_core
extern "C" DECOMP_NOINLINE void CMDLCache_vfunc_9(MDLCacheObj_EC* self) { self->m_bFlags68 |= 8; }

// @decomp va=0x1401e7e70 symbol=CMDLCache_vfunc_45 status=cleaned name=CMDLCache::vfunc_45 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMDLCache_vfunc_45(MDLCacheObj_EC* self) { return &self->m_Val60; }

// @decomp va=0x1401efb70 symbol=Engine_TailJump_1efb70 status=cleaned name=sub_1401efb70 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_TailJump_1efb70() { Engine_Tail_141158fcc(); }

// @decomp va=0x1401f5f40 symbol=CDataCacheSection_vfunc_2 status=cleaned name=CDataCacheSection::vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CDataCacheSection_vfunc_2(DataCacheSec_EC* self) { return &self->m_Val70; }

// @decomp va=0x1401f5f50 symbol=DataCacheSec_GetVal68 status=cleaned name=shared_vfunc_1f5f50 subsys=engine_core
extern "C" DECOMP_NOINLINE void* DataCacheSec_GetVal68(const DataCacheSec_EC* self) { return self->m_pVal68; }

// @decomp va=0x1401f8520 symbol=CDataManager_vfunc_5_ptr status=cleaned name=CDataManager::vfunc_5 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CDataManager_vfunc_5_ptr(void* /*self*/, const DataMgrPtrObj_EC* pObj) { return pObj->m_pVal08; }

// @decomp va=0x1401fb0d0 symbol=ClientModeShared_GetViewport status=cleaned name=ClientModeShared::GetViewport subsys=engine_core
extern "C" DECOMP_NOINLINE void* ClientModeShared_GetViewport(const SingleUserFilter_EC* self) { return self->m_pVal10; }

// @decomp va=0x1401fb0f0 symbol=CEngineSingleUserFilter_IsReliable status=cleaned name=CEngineSingleUserFilter::IsReliable subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineSingleUserFilter_IsReliable(const SingleUserFilter_EC* self) { return self->m_bReliable; }

// @decomp va=0x1401fb110 symbol=SingleUserFilter_SetPtr10 status=cleaned name=shared_vfunc_1fb110 subsys=engine_core
extern "C" DECOMP_NOINLINE void SingleUserFilter_SetPtr10(SingleUserFilter_EC* self, void* pVal) { self->m_pVal10 = pVal; }

// @decomp va=0x1401fb590 symbol=CEngineRecipientFilter_IsReliable status=cleaned name=CEngineRecipientFilter::IsReliable subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineRecipientFilter_IsReliable(const RecipientFilter_EC* self) { return self->m_bReliable; }

// @decomp va=0x1401fb5a0 symbol=CEngineRecipientFilter_IsInitMessage status=cleaned name=CEngineRecipientFilter::IsInitMessage subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineRecipientFilter_IsInitMessage(const RecipientFilter_EC* self) { return self->m_bInitMessage; }

// @decomp va=0x1401fe290 symbol=CEngineClient_vfunc_63 status=cleaned name=CEngineClient::vfunc_63 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_63() { Engine_Tail_140249d40(); }

// @decomp va=0x1401fe430 symbol=CEngineClient_vfunc_81 status=cleaned name=CEngineClient::vfunc_81 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_81() { Engine_Tail_140278f60(); }

// @decomp va=0x1401ff520 symbol=CEngineClient_vfunc_330 status=cleaned name=CEngineClient::vfunc_330 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_330() { Engine_Tail_1402430f0(); }

// @decomp va=0x1401ffc80 symbol=CEngineClient_vfunc_357 status=cleaned name=CEngineClient::vfunc_357 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_357(void* /*self*/, const ClientStateQuery_EC* pQ) { return pQ->m_bFlag10; }

// @decomp va=0x140200960 symbol=CEngineClient_vfunc_412 status=cleaned name=CEngineClient::vfunc_412 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_412() { Engine_Tail_14031cbd0(); }

// @decomp va=0x140201040 symbol=CEngineClient_vfunc_443 status=cleaned name=CEngineClient::vfunc_443 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_443() { Engine_Tail_14031d510(); }

// @decomp va=0x140201470 symbol=CEngineClient_vfunc_461 status=cleaned name=CEngineClient::vfunc_461 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_461() { Engine_Tail_140327540(); }

// @decomp va=0x1402042c0 symbol=CEngineClient_vfunc_275 status=cleaned name=CEngineClient::vfunc_275 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_275() { Engine_Tail_14022ffe0(); }

// @decomp va=0x140204540 symbol=CEngineClient_vfunc_317 status=cleaned name=CEngineClient::vfunc_317 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_317() { Engine_Tail_140210c60(); }

// @decomp va=0x140209220 symbol=CIVDebugOverlay_vfunc_16 status=cleaned name=CIVDebugOverlay::vfunc_16 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CIVDebugOverlay_vfunc_16(void* /*self*/, const DebugOverlayItem_EC* pItem) { return pItem->m_pVal68; }

// @decomp va=0x1402093d0 symbol=CIVDebugOverlay_vfunc_19 status=cleaned name=CIVDebugOverlay::vfunc_19 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_vfunc_19() { DebugOverlay_ClearAllOverlays(); }

// @decomp va=0x14020b1b0 symbol=Engine_GetMaterialAtCrossHairThunk status=cleaned name=sub_14020b1b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_GetMaterialAtCrossHairThunk() { GetMaterialAtCrossHair(); }

// @decomp va=0x14020e5b0 symbol=Engine_CmdExecThunk status=cleaned name=sub_14020e5b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_CmdExecThunk() { Cmd_Exec_f_EC(); }

// @decomp va=0x14021dc20 symbol=CEngineRecipientFilter_MakeReliable status=cleaned name=CEngineRecipientFilter::MakeReliable subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineRecipientFilter_MakeReliable(RecipientFilter_EC* self) { self->m_bReliable = true; }

// @decomp va=0x14021deb0 symbol=CEngineTraceServer_vfunc_10 status=cleaned name=CEngineTraceServer::vfunc_10 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineTraceServer_vfunc_10(void* /*self*/, const TraceObj_EC* pObj) { return pObj->m_pVal10; }

// @decomp va=0x140222100 symbol=CRecipientFilter_MakeReliable status=cleaned name=C_RecipientFilter::MakeReliable subsys=engine_core
extern "C" DECOMP_NOINLINE void CRecipientFilter_MakeReliable(RecipientFilter_EC* self) { self->m_bInitMessage = true; }

// @decomp va=0x1402409a0 symbol=Engine_TailJump_2409a0 status=cleaned name=sub_1402409a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_TailJump_2409a0() { Engine_Tail_140241f30(); }

// @decomp va=0x1402534f0 symbol=CModelLoader_vfunc_2 status=cleaned name=CModelLoader::vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 CModelLoader_vfunc_2(const ModelLoaderHdr_EC* self) { return self->m_wCount2A; }

// @decomp va=0x14025bbe0 symbol=CNetworkStringDict_Count status=cleaned name=CNetworkStringDict::Count subsys=engine_core
extern "C" DECOMP_NOINLINE u16 CNetworkStringDict_Count(const NetStrDict_EC* self) { return self->m_wCount32; }

// @decomp va=0x14025c5a0 symbol=NetStrTable_GetPtr38 status=cleaned name=shared_vfunc_25c5a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* NetStrTable_GetPtr38(const NetStrTableObj_EC* self) { return self->m_pVal38; }

// @decomp va=0x140281f90 symbol=CEngineVGui_vfunc_19 status=cleaned name=CEngineVGui::vfunc_19 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineVGui_vfunc_19(const EngineVGuiObj_EC* self) { return self->m_pVal40; }

// @decomp va=0x1402866f0 symbol=CVRenderView_vfunc_22 status=cleaned name=CVRenderView::vfunc_22 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_vfunc_22() { Engine_Tail_14027ac00(); }

// @decomp va=0x140286700 symbol=CVRenderView_vfunc_23 status=cleaned name=CVRenderView::vfunc_23 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_vfunc_23() { Engine_Tail_14027ae80(); }

// @decomp va=0x140287fc0 symbol=CDrawTreeFrame_vfunc_307 status=cleaned name=CDrawTreeFrame::vfunc_307 subsys=engine_core
extern "C" DECOMP_NOINLINE void CDrawTreeFrame_vfunc_307() { Engine_Tail_140287fd0(); }

// @decomp va=0x140291370 symbol=CStaticPropMgr_vfunc_3 status=cleaned name=CStaticPropMgr::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStaticPropMgr_vfunc_3() { Engine_Tail_1402911d0(); }

// @decomp va=0x1402abda0 symbol=CAvi_SetMainWindow status=cleaned name=CAvi::SetMainWindow subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_SetMainWindow(AviObj_EC* self, void* hWnd) { self->m_hMainWnd = hWnd; }

// @decomp va=0x1402b2aa0 symbol=CBik_vfunc_73 status=cleaned name=CBik::vfunc_73 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 CBik_vfunc_73(const BikObj_EC* self) { return self->m_wVal26; }

// @decomp va=0x140220cf0 symbol=CEngineTraceServer_vfunc_18 status=cleaned name=CEngineTraceServer::vfunc_18 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineTraceServer_vfunc_18(void* /*self*/, const TraceObj_EC* pObj)
{
    if (pObj)
        return pObj->m_pVal10;
    return nullptr;
}

// @decomp va=0x1402a44d0 symbol=ResourceManager_AddRef status=cleaned name=Concurrency::details::ResourceManager::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 ResourceManager_AddRef(ResMgrRef_EC* self)
{
    return _InterlockedIncrement((volatile long*)&self->m_nRefCount);
}


// ============================================================================
// Straight-Line Engine Core Functions (140B - 388B)
// ============================================================================

























// @decomp va=0x140243f60 symbol=CModelRender_vfunc_18 status=cleaned name=CModelRender::vfunc_18 subsys=engine_core
extern "C" DECOMP_NOINLINE void CModelRender_vfunc_18(
    const ModelRenderObj_EC* self,
    u64 nCount,
    u8* pDst,
    u64 nStride,
    u64 nIdxOffset)
{
    if (!nCount)
        return;
    ModelRenderGlobals_EC* pGlob = g_pModelRenderGlobals_EC;
    ModelRenderSlot20_EC* pSlots = self->m_pSlots;
    for (u64 i = 0; i < nCount; ++i)
    {
        RenderBatchItem_EC* pItem = (RenderBatchItem_EC*)(pDst + i * nStride);
        u32 nIdx = *(u32*)((u8*)pItem + nIdxOffset);
        ModelRenderInst43_EC* pInst = pSlots[nIdx].m_pInst;
        void* pPtr = nullptr;
        pItem->m_pInst50 = pInst;
        u16 wVal = pInst->m_wVal50;
        pInst->m_nVal4C = 0;
        if (wVal != 0xFFFF)
            pPtr = pGlob->m_pVal178;
        pItem->m_pPtr58 = pPtr;
        pItem->m_wVal0E = wVal;
    }
}

// ============================================================================
// Batch E1: Small Leaf, Queued-Call & Interface Dispatchers (9B - 65B)
// ============================================================================

#include <cstring>
#include <intrin.h>

struct SendProxy_E1
{
    u8 m_pad00[0x48];
    void (*m_pfnProxy)(void* self, void* arg50, void* out58); // +0x48
};

struct SendDecode_E1
{
    u8            m_pad00[0x20];
    u8            m_Out20[0x18]; // +0x20
    SendProxy_E1* m_pProxy;      // +0x38
    u8            m_pad40[0x10];
    void*         m_pArg50;      // +0x50
    void*         m_pOut58;      // +0x58
    void*         m_pProp60;     // +0x60
    void*         m_pBuf68;      // +0x68
};

struct S356_E1
{
    u8  m_pad00[0x10];
    u8  m_b10;  // +0x10
    u8  m_pad11[3];
    s32 m_n14;  // +0x14
    s32 m_n18;  // +0x18
};

struct ModelSlot160_E1
{
    u8  m_pad00[0x152];
    u16 m_w152; // +0x152
    u8  m_pad154[0x0C]; // total 0x160
};

struct ModelLdr21_E1
{
    u8               m_pad00[0x68];
    ModelSlot160_E1* m_pArr68; // +0x68
};

struct Vec3_E1 { float x, y, z; };
struct Vec4_E1 { float x, y, z, w; };

struct IClient310_E1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void S06() = 0;
    virtual void S07() = 0;
    virtual void S08() = 0;
    virtual void S09() = 0;
    virtual void S0A() = 0;
    virtual void VFunc58(s32 a, s32 b) = 0; // +0x58
};

struct ISub1FD_E1
{
    virtual void S00() = 0;
    virtual void VFunc08() = 0; // +0x08
};

struct IV1FD_E1
{
    u8 m_pad[8];
};

struct QCmdBuf_E1
{
    u64 m_pad00;
    u8* m_pData;    // +0x08
    u32 m_pad10;
    u32 m_nReadPos; // +0x14
};

struct ModelRenderArr_E1
{
    u8  m_pad00[0x140];
    u8* m_pItems;   // +0x140
    u32 m_pad148;
    u32 m_nBaseIdx; // +0x14C
};

struct VGuiWrap88_E1
{
    u8     m_pad00[0x3B8];
    void** m_pInner; // +0x3B8
};

struct BikNode10_E1
{
    u8* m_pObj; // +0x00
    u64 m_pad08; // total 0x10
};

struct CBikList_E1
{
    u8            m_pad00[8];
    BikNode10_E1* m_pNodes08; // +0x08
    u8            m_pad10[0x30];
    BikNode10_E1* m_pNodes40; // +0x40
};

struct DataCache13_E1
{
    u64 m_pad00;
    u8  m_Sub08[8]; // +0x08
    u64 m_nVal10;   // +0x10
    u64 m_nVal18;   // +0x18
};

struct ModelInfoSlot10_E1
{
    u32   m_nRef; // +0x00
    u32   m_pad04;
    void* m_pModel; // +0x08
};

struct IModelTbl48_E1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void S06() = 0;
    virtual void S07() = 0;
    virtual void S08() = 0;
    virtual s32  GetIndex48(const char* name) = 0; // +0x48
};

struct ModelRdr10Arg_E1
{
    u8  m_pad00[0x0C];
    u32 m_nVal0C; // +0x0C
    u16 m_wVal10; // +0x10
};

struct ITrace30_E1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void SetupBox30(void* pBox) = 0; // +0x30
};

struct IBSPPackSub_E1
{
    virtual void VFunc00() = 0;            // +0x00
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void VFunc28(void* p) = 0;     // +0x28
};

struct ICollideable10_E1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void* GetCollideable10() = 0; // +0x10
};

struct IEntList_E1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual ICollideable10_E1* GetByHandle18(const u32* pHandle) = 0; // +0x18
    virtual ICollideable10_E1* GetByIdx20(s32 idx) = 0;               // +0x20
};

struct HandleWrap_E1
{
    u64 m_pad00;
    u32 m_nHandle; // +0x08
};

struct NetMsg34_E1
{
    u8   m_pad00[0x20];
    char m_szStr20[1]; // +0x20
};

struct IEmptyConVar80_E1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void S06() = 0;
    virtual void S07() = 0;
    virtual void S08() = 0;
    virtual void S09() = 0;
    virtual void S0A() = 0;
    virtual void S0B() = 0;
    virtual void S0C() = 0;
    virtual void S0D() = 0;
    virtual void S0E() = 0;
    virtual void S0F() = 0;
    virtual void SetColor80(u32 c) = 0; // +0x80
};

struct IMonDev40_E1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void S06() = 0;
    virtual void S07() = 0;
    virtual void Destroy40(s32 flags) = 0; // +0x40
    volatile long m_nRefCnt;               // +0x08
};

struct ConVarFloat_E1
{
    void** m_vtable;  // +0x00
    u8     m_pad08[0x50];
    const char* m_pszVal58; // +0x58
    u8     m_pad60[8];
    float  m_flVal68; // +0x68
};

struct PairKey_E1
{
    s64 m_nKey00; // +0x00
    u64 m_nKey08; // +0x08
};

struct AllocWrap27F_E1
{
    u64 m_pad00;
    void* (**m_ppfnAlloc)(void* self, s32 a, s32 b); // +0x08
    u8  m_pad10[0x18];
    struct { void* p0; u64 sz; u8 pad[0x20]; void* p30; }* m_pDst28; // +0x28
};

struct NetStrDict_E1
{
    u8  m_pad00[0x10];
    u8  m_Sub10[0x10]; // +0x10
    u16 m_nAlloc20;    // +0x20 (at Sub10+0x10)
    u8  m_pad22[0x14];
    u16 m_nMax36;      // +0x36 (at Sub10+0x26)
};

struct BitBuf1F9_E1
{
    u8* m_pData;   // +0x00
    u64 m_pad08;
    s32 m_nCurBit; // +0x10
};

struct IModelInfo08_E1
{
    virtual void S00() = 0;
    virtual void* GetModel08(s32 idx) = 0; // +0x08
};

struct IModelCache20_E1
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual const char* GetModelName20(void* pModel) = 0; // +0x20
};

struct IMatCtx16_E1
{
    virtual void S00() = 0;
    virtual void Release() = 0; // +0x08
    u8 m_pad[8];
};

struct CEngineObj_E1
{
    u64 m_pad00;
    s32 m_nState08; // +0x08
    s32 m_nState0C; // +0x0C
};

struct NetAddr_E1
{
    s32 m_nType; // +0x00
    u64 m_nLo;   // +0x04 (unaligned packed!)
    u64 m_nHi;   // +0x0C
};
#pragma pack(push, 4)
struct NetAddrPacked_E1
{
    s32 m_nType; // +0x00
    u64 m_nLo;   // +0x04
    u64 m_nHi;   // +0x0C
};
#pragma pack(pop)

struct StaticPropEntry_E1
{
    u16 m_hHandle; // +0x00
    u8  m_pad02[0x1E]; // total 0x20
};

struct EngineListItem_E1
{
    u8  m_bValid; // +0x00
    u8  m_pad01[3];
    s32 m_nId;    // +0x04
};

#define VP1_E1(p, i) virtual void p##_##i() = 0
#define VP4_E1(p, b) VP1_E1(p, b##_0); VP1_E1(p, b##_1); VP1_E1(p, b##_2); VP1_E1(p, b##_3)
#define VP8_E1(p, b) VP4_E1(p, b##_a); VP4_E1(p, b##_b)
#define VP16_E1(p, b) VP8_E1(p, b##_a); VP8_E1(p, b##_b)

struct IMatCtxE1
{
    virtual void S00() = 0;
    virtual void Release08() = 0; // +0x08 (slot 1)
    VP16_E1(mc, 0); VP8_E1(mc, 1); VP1_E1(mc, 26); VP1_E1(mc, 27); VP1_E1(mc, 28);
    virtual void FlushE8() = 0;   // +0xE8 (slot 29)
    VP16_E1(mc, 2); VP16_E1(mc, 3); VP16_E1(mc, 4); VP16_E1(mc, 5); VP16_E1(mc, 6);
    VP16_E1(mc, 7); VP8_E1(mc, 8); VP1_E1(mc, 134); VP1_E1(mc, 135);
    virtual s32 Query440() = 0;   // +0x440 (slot 136)
};

struct IMatSysE1
{
    VP16_E1(ms, 0); VP16_E1(ms, 1); VP16_E1(ms, 2); VP16_E1(ms, 3); VP16_E1(ms, 4);
    VP16_E1(ms, 5); VP16_E1(ms, 6); VP8_E1(ms, 7); VP4_E1(ms, 8); VP1_E1(ms, 124); VP1_E1(ms, 125);
    virtual IMatCtxE1* GetRenderCtx3F0() = 0; // +0x3F0 (slot 126)
};

struct IMDLCache68_E1
{
    VP8_E1(md, 0); VP4_E1(md, 1); VP1_E1(md, 12);
    virtual u8* GetStudio68(u16 h, s32 flag) = 0; // +0x68 (slot 13)
};

struct IDataCacheSec98_E1
{
    VP16_E1(dc, 0); VP1_E1(dc, 16); VP1_E1(dc, 17); VP1_E1(dc, 18);
    virtual void VFunc98(void* a, void* b, void* c, s32 zero, void* d) = 0; // +0x98 (slot 19)
};

extern IMatSysE1*      g_pStudioMatSys_E1;
extern IMDLCache68_E1* g_pMDLCache_E1;
extern IMatSysE1*      g_pMatSys17_E1;

extern "C" {
extern void TriggerMoved_E1(void* a, void* b, void* c);
extern u8   g_bFlag1FF2C0_E1;
extern s32  g_nTSQueueCount_E1;
extern void SendTable_DecodeRaw_E1(void* self, void* prop, void* buf, void* out);
extern void OriginShowBrowserUI_E1(s32 flags, const char* url, void* a, void* b);
extern char g_szBrowserUrl_E1[1];
extern u8   g_Obj310_E1[64];
extern float g_fl217A_E1;
extern float g_fl217B_E1;
extern ModelRenderArr_E1* g_pModelRenderArr_E1;
extern s32  g_nEntTableCount_E1;
extern s32* g_pEntTableData_E1;
extern u8   g_bFlag204750_E1;
extern s32  g_nVal204750_E1;
extern VGuiWrap88_E1* g_pVGuiWrap88_E1;
extern bool BikItem_Check_E1(void* pItem);
extern u32  g_nJobHandle_E1;
extern void JT_WaitForJobAndOnlyHelpWithJobTypes_E1(u32 h, s32 a, s64 b);
extern void DataCache_FlushBytes_E1(void* pSub, u64 bytes);
extern s32  g_nDatacenterCount_E1;
extern u8   g_DatacenterNames_E1[1];
extern ModelInfoSlot10_E1 g_ServerModels_E1[1];
extern ModelInfoSlot10_E1 g_ClientModels_E1[1];
extern void*** g_ppClientVtbl278_E1;
extern u8   g_bDedicated_E1;
extern void* KeyValues_FindKey_E1(void* kv, const char* key, bool bCreate);
extern s32  g_nClientState210_E1;
extern char g_szServerName210_E1[1];
extern char g_szMapName211_E1[1];
extern s32  StrICmp_E1(const char* a, const char* b);
extern void ModelRender_Compute10_E1(u32 a, float b, void* c);
extern void Trace_BuildBoxFromRay_E1(void* pRay, void* pBoxOut);
extern void UtlStr_AssignLen_E1(void* self, const char* s, u64 len);
extern IBSPPackSub_E1* g_pBSPPackSub_E1;
extern IBSPPackSub_E1* CreateBSPPackSub_E1(void* self, s32 flag);
extern IEntList_E1* g_pClientEntList_E1;
extern void ClientState_HandleStr34_E1(const char* s);
extern const char* g_KeyBindings_E1[1];
extern ConVarFloat_E1* g_pCvarFov_E1;
extern s32  g_nFovState_E1;
extern float g_flSavedFov_E1;
extern void (*g_pfnTickPreWait_E1)();
extern u32  g_nSyncJobHandle_E1;
extern u32  StrToUL_E1(const char* s, char** end, s32 base);
extern void Party_Connect414_E1(void* a, bool b, const char* c, u32 d);
extern IModelTbl48_E1* g_pServerModelTbl_E1;
extern IModelTbl48_E1* g_pClientModelTbl_E1;
extern u8   g_bTrapFlagA_E1;
extern u8   g_bTrapFlagB_E1;
extern s32  g_nTrapCode_E1;
extern u16* NetStrDict_GetNode_E1(void* pSub, u16 idx);
extern void ConVar_RegisterFlag_E1(s32 flag, s32 b);
extern void* g_pCVarGlobal_E1;
extern void (*g_pfnAVIFileInit_E1)();
extern u8   g_ModelCacheObj_E1[64];
extern void*** g_ppStudioMatSys_E1;
extern u32  g_nCvarVGuiFlags_E1;
extern ConVarFloat_E1* g_pCvarVGuiStr_E1;
extern void VGui_SetTitle22_E1(void* self, void* a, const char* str);
extern s32  Sys_InitGame_E1(CEngineObj_E1* self, void* a, bool b);
extern void UpdateMaterialSystemConfig_E1();
extern u64  g_ListC_Count_E1;
extern EngineListItem_E1* g_ListC_Items_E1[1];
extern u64  g_LocalAddrA_Lo_E1;
extern u64  g_LocalAddrA_Hi_E1;
extern u64  g_LocalAddrB_Lo_E1;
extern u64  g_LocalAddrB_Hi_E1;
extern void*** g_ppMDLCache_E1;
extern StaticPropEntry_E1* g_pStaticProps_E1;
extern void*** g_ppMatSys17_E1;
}























































































// ============================================================================
// Batch G2: Mathlib StudioHdr, Pose/Bone Lists, Vec3, Allocator & Hashing
// ============================================================================

#define VP1_G2(p, i) virtual void p##_##i() = 0
#define VP4_G2(p, b) VP1_G2(p, b##_0); VP1_G2(p, b##_1); VP1_G2(p, b##_2); VP1_G2(p, b##_3)
#define VP8_G2(p, b) VP4_G2(p, b##_a); VP4_G2(p, b##_b)

struct IMDLCache68_G2
{
    VP8_G2(md, 0); VP4_G2(md, 8); VP1_G2(md, 12);
    virtual u8* GetStudio68(u16 h, s32 zero) = 0; // +0x68 (13)
};

struct VirtualGroupF0_G2
{
    u16  m_hMdl00;    // +0x00
    u8   m_pad02[0x2E];
    s32* m_pBoneMap30;// +0x30
    u8   m_pad38[0xB8]; // total 0xF0
};
static_assert(sizeof(VirtualGroupF0_G2) == 0xF0, "VirtualGroupF0_G2");

struct VirtualModel_G2
{
    u8                m_pad00[0x68];
    VirtualGroupF0_G2* m_pGroups68;  // +0x68
    u8                m_pad70[0x38];
    s32*              m_pChainMapA8; // +0xA8 (pairs of 2 ints: groupIdx, localIdx)
};

struct StudioHdrWrap_G2
{
    u64              m_pad00;
    u8*              m_pStudio08;   // +0x08
    VirtualModel_G2* m_pVModel10;   // +0x10
};

struct MipSelObj_G2
{
    u8    m_pad00[0x30];
    u32   m_nW30;        // +0x30
    u32   m_nH34;        // +0x34
    u8    m_pad38[0x18];
    s32   m_nMip50;      // +0x50
    u8    m_pad54[0x14];
    void* m_pFnA68[2];   // +0x68, +0x70
    s32   m_nFlag78[2];  // +0x78, +0x7C
    void* m_pFnB80[2];   // +0x80, +0x88
};

struct PoolItem30_G2
{
    u8    m_pad00[0x18];
    void* m_pA18; // +0x18
    void* m_pB20; // +0x20
    void* m_pC28; // +0x28 (stride 0x30)
};

struct PoolList_G2
{
    PoolItem30_G2 m_Items[32]; // +0x00..+0x5FF
    u8            m_pad600[0x10];
    s32           m_nCount610; // +0x610
};

struct Matrix3x4_G2
{
    float m[3][4];
};

struct BoneCopyHdr_G2
{
    float m_flTime00; // +0x00
    u8    m_pad04[8];
    u16   m_wCount0C; // +0x0C
    u16   m_wDstOff0E;// +0x0E
    u16   m_wMapOff10;// +0x10
    u16   m_pad12;
    u8    m_Base14[1];// +0x14
};

struct Vec3_G2 { float x, y, z; };

struct BoneList_G2
{
    u8  m_Bones[0x100]; // +0x00..+0xFF
    u32 m_nCount100;    // +0x100
    u32 m_Mask104[8];   // +0x104..+0x123
};

struct BoneFlagsHdr_G2
{
    u8  m_pad00[0x48];
    u32 m_Flags48[1]; // +0x48
};

struct BoneParentHdr_G2
{
    u8  m_pad00[0x448];
    s32 m_Parents448[1]; // +0x448
};

struct BoneSetupCtx_G2
{
    u8               m_pad00[0x1508];
    BoneParentHdr_G2* m_pHdr1508;    // +0x1508
    u8               m_pad1510[0x40];
    u8               m_Data1550[8];  // +0x1550
};

extern IMDLCache68_G2* g_pMDLCache68_G2;

extern "C" {
extern s32  MipSel_Compute_G2(MipSelObj_G2* self, s32 axis, u32 dim, s32 curMip);
extern u8   g_MipFnA_G2[8];
extern u8   g_MipFnB_G2[8];

extern void (*g_pfnPoolFree_G2)(void* pPool, void* pItem);
extern u8   g_PoolA_G2[16];
extern u8   g_PoolB_G2[16];

extern void Bone_BuildSingle_G2(BoneParentHdr_G2* pHdr, void* pData, void* pPos, void* pQ, void* pScale, s32 bone, void* pMats, u32* pComputed, s32 stopBone);
}











// ============================================================================
// Batch K1: Small Low-Branch Engine Core Functions (9B..58B)
// ============================================================================

#define VP1_K1(p, i) virtual void p##_##i() = 0
#define VP4_K1(p, b) VP1_K1(p, b##_0); VP1_K1(p, b##_1); VP1_K1(p, b##_2); VP1_K1(p, b##_3)
#define VP8_K1(p, b) VP4_K1(p, b##_a); VP4_K1(p, b##_b)
#define VP16_K1(p, b) VP8_K1(p, b##_a); VP8_K1(p, b##_b)

struct IMemAllocAll_K1
{
    VP1_K1(ma, 0);
    virtual void* Alloc08(u64 sz) = 0; // +0x08 (1)
    VP1_K1(ma, 2); VP1_K1(ma, 3); VP1_K1(ma, 4);
    virtual void  Free28(void* p) = 0; // +0x28 (5)
    VP8_K1(ma, 6); VP4_K1(ma, 14); VP1_K1(ma, 18); VP1_K1(ma, 19); VP1_K1(ma, 20);
    virtual void  FlushA8() = 0;       // +0xA8 (21)
    VP4_K1(ma, 22); VP1_K1(ma, 26); VP1_K1(ma, 27);
    virtual void  VFuncE0() = 0;       // +0xE0 (28)
    VP1_K1(ma, 29); VP1_K1(ma, 30); VP1_K1(ma, 31);
    virtual void  VFunc100() = 0;      // +0x100 (32)
};

struct IVGui7B0_K1
{
    VP16_K1(v, 0); VP16_K1(v, 16); VP16_K1(v, 32); VP16_K1(v, 48);
    VP16_K1(v, 64); VP16_K1(v, 80); VP16_K1(v, 96); VP16_K1(v, 112);
    VP16_K1(v, 128); VP16_K1(v, 144); VP16_K1(v, 160); VP16_K1(v, 176);
    VP16_K1(v, 192); VP16_K1(v, 208); VP16_K1(v, 224); VP4_K1(v, 240); VP1_K1(v, 244); VP1_K1(v, 245);
    virtual void VFunc7B0() = 0; // +0x7B0 (246)
};

struct IVGuiWrap_K1
{
    u8           m_pad00[0x3B8];
    IVGui7B0_K1* m_pInner3B8; // +0x3B8
};

struct ISub08_K1
{
    VP1_K1(s, 0);
    virtual void VFunc08() = 0; // +0x08 (1)
};

struct IRoot818_K1
{
    VP16_K1(r, 0); VP16_K1(r, 16); VP16_K1(r, 32); VP16_K1(r, 48);
    VP16_K1(r, 64); VP16_K1(r, 80); VP16_K1(r, 96); VP16_K1(r, 112);
    VP16_K1(r, 128); VP16_K1(r, 144); VP16_K1(r, 160); VP16_K1(r, 176);
    VP16_K1(r, 192); VP16_K1(r, 208); VP16_K1(r, 224); VP16_K1(r, 240);
    VP1_K1(r, 256); VP1_K1(r, 257); VP1_K1(r, 258);
    virtual ISub08_K1* Get818() = 0; // +0x818 (259)
};

struct IRoot858_K1
{
    VP16_K1(r, 0); VP16_K1(r, 16); VP16_K1(r, 32); VP16_K1(r, 48);
    VP16_K1(r, 64); VP16_K1(r, 80); VP16_K1(r, 96); VP16_K1(r, 112);
    VP16_K1(r, 128); VP16_K1(r, 144); VP16_K1(r, 160); VP16_K1(r, 176);
    VP16_K1(r, 192); VP16_K1(r, 208); VP16_K1(r, 224); VP16_K1(r, 240);
    VP8_K1(r, 256); VP1_K1(r, 264); VP1_K1(r, 265); VP1_K1(r, 266);
    virtual void VFunc858() = 0; // +0x858 (267)
};

struct BikChannel_K1
{
    u8  m_pad00[0x1C0];
    s32 m_nVal1C0;
    u8  m_pad1C4[0x5EC]; // total 0x7B0
};
static_assert(sizeof(BikChannel_K1) == 0x7B0, "BikChannel_K1");

struct BikItem_K1
{
    u8  m_pad00[0x3C];
    s32 m_n3C; // +0x3C
    s32 m_n40; // +0x40
    s32 m_n44; // +0x44
    s32 m_n48; // +0x48
    u8  m_pad4C[0x90];
    s32 m_nDC; // +0xDC
    s32 m_nE0; // +0xE0
    u8  m_padE4[0x15];
    u8  m_bF9; // +0xF9
};

struct BikSlot16_K1
{
    BikItem_K1* m_pItem;
    u64         m_pad08;
};

struct BikOwner_K1
{
    u64           m_pad00;
    BikSlot16_K1* m_pSlots08; // +0x08
    u8            m_pad10[0x30];
    BikSlot16_K1* m_pSlots40; // +0x40
};

struct EntTableItem36_K1
{
    s32 m_nVal00;
    u8  m_pad04[0x20]; // total 0x24
};
static_assert(sizeof(EntTableItem36_K1) == 0x24, "EntTableItem36_K1");

struct DatacenterName_K1
{
    char m_szName[0xB4];
};
static_assert(sizeof(DatacenterName_K1) == 0xB4, "DatacenterName_K1");

struct BindRow5_K1
{
    const char* m_pszCols[5];
};

struct ClientState426_K1
{
    s32 m_nVal00;
    u8  m_pad04[0x174];
};

extern IMemAllocAll_K1* g_pMemAlloc_K1;
extern IVGuiWrap_K1*    g_pVGuiWrap_K1;

extern "C" {
extern IMemAllocAll_K1* CreateGlobalMemAlloc_K1();
extern BindRow5_K1      g_KeyBindTable_K1[0x136];
extern DatacenterName_K1 g_DCNames_K1[64];
extern EntTableItem36_K1* g_pEntTableItems_K1;
extern s32              g_nState426A_Flag_K1;
extern ClientState426_K1 g_State426A_Obj_K1;
extern s32              g_nState426B_Flag_K1;
extern ClientState426_K1 g_State426B_Obj_K1;
extern u8               g_bCmdLineActive_K1;
extern u8               g_CmdLineSingleton_K1[64];
extern void*            g_pKVIntVal_K1;
}

// ============================================================================
// Batch T1: Leaf Accessors, Adjuster Thunks & Queued Call Dispatchers
// ============================================================================

struct BikSlot7B0_T1
{
    u8  m_pad00[0x1C0];
    s32 m_nVal1C0;
    u8  m_pad1C4[0x7B0 - 0x1C4];
};
static_assert(sizeof(BikSlot7B0_T1) == 0x7B0, "BikSlot7B0_T1");

struct ModelSlot160_T1
{
    u8  m_pad00[0x152];
    u16 m_wFlags152;
    u8  m_pad154[0x0C];
};
static_assert(sizeof(ModelSlot160_T1) == 0x160, "ModelSlot160_T1");

struct ModelLoader68_T1
{
    u8               m_pad00[0x68];
    ModelSlot160_T1* m_pSlots68;
};

struct QCallStream_T1
{
    u64 m_pad00;
    u8* m_pBase08;
    u32 m_pad10;
    u32 m_nOffset14;
};

struct ModelRenderGlob_T1
{
    u8  m_pad00[0x140];
    u8* m_pEntries140;
    u32 m_pad148;
    s32 m_nBaseIdx14C;
};

struct ClientEnt11_T1
{
    s32 m_n00;
    u8  m_pad04[0x20]; // stride 0x24 = 9*4
};
static_assert(sizeof(ClientEnt11_T1) == 0x24, "ClientEnt11_T1");

struct IDataCacheSec98_T1
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0;
    virtual void* FindItem98(void* a, void* b, void* c, s32 zero, void* d) = 0; // +0x98 (19)
};

struct ModelInfoEntry10_T1
{
    s32   m_nRef00;
    u32   m_pad04;
    void* m_pModel08;
};

struct SendProxyCtx_T1
{
    u8    m_pad00[0x38];
    u8*   m_pDesc38;
    u8    m_pad40[0x10];
    void* m_pStruct50;
    void* m_pOut58;
};

struct ClientStatus10_T1
{
    u8  m_pad00[0x10];
    u8  m_bActive10;
    u8  m_pad11[3];
    s32 m_nCur14;
    s32 m_nMax18;
};

struct DataCacheBudget_T1
{
    u64 m_pad00;
    u64 m_nSub08;
    u64 m_nVal10;
    u64 m_nLimit18;
};

extern "C" {
extern void  CIVDebugOverlay_Target9_T1(u8* p);
extern void  CIVDebugOverlay_Target5_T1(u8* p);
extern void  CIVDebugOverlay_Target2_T1(u8* p);
extern void  CIVDebugOverlay_Target0_T1(u8* p);
extern void  CIVDebugOverlay_Target4_T1(u8* p);
extern void  CEngineClient_301_Target_T1(void* a, void* b, void* c);
extern u8    g_bClient190_T1;
extern s32   g_nQueueOps3_T1;
extern void  MemCopyDoubled_T1(void* a, void* b, u64 nDouble, u64 nCount);
extern void  OriginShowBrowserUI_T1(s32 a, void* pParam, s32 c, s32 d);
extern u8    g_OriginBrowserParam_T1[16];
extern u8    g_Obj310_T1[64];
extern float g_flDist217A_T1;
extern float g_flDist217B_T1;
extern ModelRenderGlob_T1* g_pModelRenderGlob_T1;
extern s32   g_nClient11Flag_T1;
extern ClientEnt11_T1* g_pClient11Items_T1;
extern u8    g_bClient215Flag_T1;
extern s32   g_nClient215Val_T1;
extern u8*   g_pSub288ed0_T1;
extern u32   g_hJob22ca70_T1;
extern void  JT_WaitForJob_T1(u32 hJob, s32 zero, s64 negOne);
extern void  DataCache_BudgetApply_T1(void* pSub, u64 nVal);
extern s32   g_nClient108Count_T1;
extern const char g_szClient108Empty_T1[];
extern u8    g_Client108Entries_T1[64][0xB4];
extern ModelInfoEntry10_T1 g_ModelInfoSrv_T1[4096];
extern u8*   KeyValues_FindKey_T1(void* pKV, const char* pszName, bool bCreate);
}


// @decomp va=0x1404573d0 symbol=CStudioRenderContext_vfunc_20 status=cleaned name=CStudioRenderContext::vfunc_20 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CStudioRenderContext_vfunc_20(void* self, const s32* pArg)
{
    (void)self;
    return pArg[1];
}










































































































// ============================================================================
// Batch U2A: Clean Small Engine Core, Model, VGui, Bik, Avi & ConVar Ops
// ============================================================================

struct Color4_U2A { u8 r, g, b, a; };

struct IConVarColor_U2A
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void SetColor80(Color4_U2A c) = 0; // +0x80
};

struct IEngineTraceRay_U2A
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0;
    virtual void TraceRay30(void* pRayBuf) = 0; // +0x30
};

struct IDataCacheSec98_U2A
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0;
    virtual void* FindOrAdd98(void* a1, void* a2, void* a3, s32 nZero, void* a4) = 0; // +0x98
};

struct IClientSys58_U2A
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0;
    virtual void Dispatch58(s32 a, s32 b) = 0; // +0x58
};

struct IModelSys_U2A
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual const char* GetName20(void* p) = 0; // +0x20
    virtual void S05()=0;
    virtual void* GetData30(void* p) = 0; // +0x30
    virtual void S07()=0;
    virtual void* Resolve40(void* p) = 0; // +0x40
};

struct IModelSelf08_U2A
{
    virtual void S00()=0;
    virtual void* GetHandle08(void* pArg) = 0; // +0x08
};

struct IMDLCache68_U2A
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0;
    virtual u8* GetStudio68(u16 h, s32 nZero) = 0; // +0x68
};

struct IModelServer48_U2A
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0;
    virtual s32 FindIndex48(void* pArg) = 0; // +0x48
};

struct InitStruct5C_U2A
{
    u64 m_pad00;
    u64 m_n08;
    u64 m_n10;
    u64 m_n18;
    u64 m_n20;
    u16 m_w28;
    u16 m_pad2A;
    u32 m_pad2C;
    u64 m_n30;
    u32 m_n38;
    u32 m_n3C;
    u64 m_n40;
    u64 m_n48;
    u64 m_n50;
    u32 m_n58;
};

struct AllocTarget_U2A
{
    void* m_p00;
    u64   m_n08;
    u8    m_pad10[0x20];
    void* m_p30;
};

struct AllocHost_U2A
{
    u64             m_pad00;
    void*           (**m_ppfnAlloc08)(void* self, s32 a, s32 b);
    u8              m_pad10[0x18];
    AllocTarget_U2A* m_pTarget28;
};

struct DataCache13_U2A
{
    u64 m_pad00;
    u64 m_n08;
    u64 m_nUsed10;
    u64 m_nMax18;
};

struct ModelRenderSlot70_U2A
{
    u8 m_data[0x70];
};

struct ModelRenderGlob_U2A
{
    u8                     m_pad00[0x140];
    ModelRenderSlot70_U2A* m_pSlots140;
    u32                    m_pad148;
    s32                    m_nBase14C;
};

struct ModelSlot160_U2A
{
    u8  m_pad00[0x152];
    u16 m_wFlags152;
    u8  m_pad154[0x0C];
};
static_assert(sizeof(ModelSlot160_U2A) == 0x160, "ModelSlot160_U2A");

struct ModelLoaderObj_U2A
{
    u8                m_pad00[0x68];
    ModelSlot160_U2A* m_pSlots68;
};

struct BikSlot7B0_U2A
{
    u8  m_pad00[0x1C0];
    s32 m_nVal1C0;
    u8  m_pad1C4[0x7B0 - 0x1C4];
};
static_assert(sizeof(BikSlot7B0_U2A) == 0x7B0, "BikSlot7B0_U2A");

struct BikEntryObj_U2A
{
    u8  m_pad00[0x3C];
    s32 m_n3C;
    s32 m_n40;
    s32 m_n44;
    s32 m_n48;
};

struct BikNode10_U2A
{
    BikEntryObj_U2A* m_pObj;
    u64              m_pad08;
};

struct BikMgr_U2A
{
    u64            m_pad00;
    BikNode10_U2A* m_pNodes08;
    u8             m_pad10[0x30];
    BikNode10_U2A* m_pNodes40;
};

struct SendProxy48_U2A
{
    u8 m_pad00[0x48];
    void (*m_pfn48)(void* self, void* a, void* b);
};

struct SendCtx_U2A
{
    u8              m_pad00[0x38];
    SendProxy48_U2A* m_pProxy38;
    u8              m_pad40[0x10];
    void*           m_p50;
    void*           m_p58;
};

struct StaticProp20_U2A
{
    u16 m_wHandle;
    u8  m_pad02[0x1E];
};
static_assert(sizeof(StaticProp20_U2A) == 0x20, "StaticProp20_U2A");

struct MspaceTop_U2A
{
    u8  m_pad00[0x10];
    u64 m_nTopSize10;
    u8  m_pad18[0x10];
    u8* m_pTop28;
    u64 m_nMagic30;
};

struct KeyValClr_U2A
{
    u8  m_pad00[0x18];
    u8  m_r;
    u8  m_g;
    u8  m_b;
    u8  m_a;
    u8  m_pad1C[0x0C];
    u8  m_nType28;
};

struct KeyValBool_U2A
{
    u8  m_pad00[0x18];
    s32 m_nVal18;
    u8  m_pad1C[0x0C];
    u8  m_nType28;
};

struct EngineInitObj_U2A
{
    u64 m_pad00;
    s32 m_n08;
    s32 m_n0C;
};

struct ConVarStr58_U2A
{
    u8          m_pad00[0x58];
    const char* m_psz58;
};

struct BitBufObj_U2A
{
    u8* m_pData00;
    u8  m_pad08[8];
    s32 m_nCurBit10;
};

struct ClientItemB4_U2A
{
    char m_szName[0xB4];
};

extern "C" {
extern __declspec(dllimport) void __stdcall AVIFileInit_U2A();

extern s32              CRT_strtol_U2A(const char* s, char** end, s32 base);
extern void             Client_VFunc414_Tail_U2A(void* pArg1, bool bOne, const char* pszEmpty, s32 nVal);
extern void             Audio_Dispatch97be0_U2A(u32 tag, s32 a, s32 b, void* p0, void* p1, void* p2, void* p3);
extern void             EngineTrace_BuildRay_U2A(void* pRay, void* pOut);
extern s32              V_stricmp_U2A(const char* a, const char* b);
extern void             DataMgr_EnsureCap_U2A(void* pMgr, u64 nSize);
extern void             JT_WaitJob_U2A(u32 hJob, s32 zero, u64 neg1);
extern void             Client_VFunc367_Tail_U2A(s32 eight, void* pGlob, s32 z1, s32 z2);
extern void*            CRT_memcpy_U2A(void* dst, const void* src, size_t n);
extern void             Client_VFunc301_Tail_U2A(void* a, void* b, void* c);
extern KeyValClr_U2A*   KV_FindKeyClr_U2A(void* pKV, const char* pszKey, bool bCreate);
extern KeyValBool_U2A*  KV_FindKeyBool_U2A(void* pKV, const char* pszKey, bool bCreate);
extern s32              Engine_InitImpl_U2A(EngineInitObj_U2A* self, void* pArg, u8 bFlag);
extern void             Engine_PostInit_U2A();
extern void             VGui_VFunc22_Tail_U2A(void* self, void* pArg, const char* pszVal);
extern void             Avi_Setup_U2A(s32 a, s32 b);

extern u32                   g_hJob22ca70_U2A;
extern ModelRenderGlob_U2A*  g_pModelRenderGlob_U2A;
extern u8                    g_ClientSys58Mem_U2A[16];
extern u8                    g_Client367Glob_U2A[16];
extern u8                    g_bClient190_U2A;
extern s32                   g_nQueueOps3_U2A;
extern u8                    g_ModelSysMem_U2A[16];
extern IMDLCache68_U2A*      g_pMDLCache68_U2A;
extern StaticProp20_U2A*     g_pStaticProps_U2A;
extern u64                   g_nMspaceMagic_U2A;
extern const char*           g_BindingsTable_U2A[0x136][5];
extern u32                   g_nConVarFlags22_U2A;
extern ConVarStr58_U2A*      g_pConVarStr22_U2A;
extern void*                 g_pAviFlag_U2A;
extern IModelServer48_U2A*   g_pModelServer48_U2A;
extern void                  (*g_pfnTick236610_U2A)();
extern u32                   g_hJob236610_U2A;
extern s32                   g_nClient108Count_U2A;
extern ClientItemB4_U2A      g_Client108Items_U2A[64];
extern u8                    g_bClient215Flag_U2A;
extern s32                   g_nClient215Val_U2A;
extern u8                    g_bGlob45d320_U2A;
extern u8                    g_Glob45d320Obj_U2A[16];
}














































// ============================================================================
// Batch U3: Tiny Thunks, Getters, Virtual Forwarders & SSE Helpers
// ============================================================================

#include <xmmintrin.h>
#include <emmintrin.h>

#define VP1_U3(p, i) virtual void p##_##i() = 0
#define VP4_U3(p, b) VP1_U3(p, b##_0); VP1_U3(p, b##_1); VP1_U3(p, b##_2); VP1_U3(p, b##_3)
#define VP16_U3(p, b) VP4_U3(p, b##_0); VP4_U3(p, b##_1); VP4_U3(p, b##_2); VP4_U3(p, b##_3)
#define VP64_U3(p, b) VP16_U3(p, b##_0); VP16_U3(p, b##_1); VP16_U3(p, b##_2); VP16_U3(p, b##_3)

struct IVFunc858_U3
{
    VP64_U3(a, 0); VP64_U3(a, 1); VP64_U3(a, 2); VP64_U3(a, 3);
    VP4_U3(b, 0); VP4_U3(b, 1); VP1_U3(c, 0); VP1_U3(c, 1); VP1_U3(c, 2);
    virtual void Call858() = 0; // slot 267 (+0x858)
};

struct ISub08_U3
{
    virtual void S00() = 0;
    virtual void Call08() = 0; // +0x08
};

struct IVFunc818_U3
{
    VP64_U3(a, 0); VP64_U3(a, 1); VP64_U3(a, 2); VP64_U3(a, 3);
    VP1_U3(c, 0); VP1_U3(c, 1); VP1_U3(c, 2);
    virtual ISub08_U3* GetSub818() = 0; // slot 259 (+0x818)
};

struct ClientObj356_U3
{
    u8  m_pad00[0x10];
    u8  m_b10;
    u8  m_pad11[3];
    s32 m_n14;
    s32 m_n18;
};

struct StateObj426_U3
{
    s32 m_nState00;
};

extern "C" {
extern void DebugOverlay_Adj5_U3(u8* p);
extern void DebugOverlay_Adj3_U3(u8* p);
extern void DebugOverlay_Adj1_U3(u8* p);
extern void DebugOverlay_Adj0_U3(u8* p);
extern void DebugOverlay_Adj2_U3(u8* p);

extern __m128         g_vAbsMask_U3;
extern float          g_flClient217A_U3;
extern float          g_flClient217B_U3;
extern s32            g_nClient426Ready_U3;
extern StateObj426_U3 g_Client426Obj_U3;
extern s32            g_nClient427Ready_U3;
extern StateObj426_U3 g_Client427Obj_U3;
}









// @decomp va=0x1401e3990 symbol=Engine_ReturnZero32 status=cleaned name=shared_vfunc_1e3990 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Engine_ReturnZero32()
{
    return 0;
}

// @decomp va=0x1401f9930 symbol=Engine_ReturnFalse status=cleaned name=shared_vfunc_1f9930 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Engine_ReturnFalse()
{
    return false;
}

// @decomp va=0x1401f8f80 symbol=Engine_ReturnSelfPtr status=cleaned name=shared_vfunc_1f8f80 subsys=engine_core
extern "C" DECOMP_NOINLINE void* Engine_ReturnSelfPtr(void* pSelf)
{
    return pSelf;
}



