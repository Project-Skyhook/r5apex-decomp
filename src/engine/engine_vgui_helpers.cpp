// @decomp-flags /d2SSAOptimizer-
// Source Engine: EngineVGui, Host, Net, RuiUtil, VGui Panels,
// MixerControls, VoiceRecord & RenderState Helpers

#include "tier1/strformat.h"
#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include <cstdarg>
#include <cstring>

// ============================================================================
// Data Structures
// ============================================================================

struct ConVarRef_t
{
    u8          m_pad00[0x58];
    const char* m_pszString; // +0x58
};

struct DisconnectCmd_t
{
    s32         m_nArg0;       // +0x00
    s32         m_nArgc;       // +0x04
    u8          m_pad08[0x410];
    const char* m_pszReason;   // +0x418
};

struct NetPacketJob_t
{
    u8    m_pad00[0x4B0];
    s32   m_nLength;       // +0x4B0
    u32   m_pad4B4;        // +0x4B4
    void* m_pChan;         // +0x4B8
    u8    m_Adr[0x18];     // +0x4C0
    u8    m_bFlag;         // +0x4D8
};

struct TextSizePair_t
{
    float w;
    float h;
};

struct JpegDestMgr_t
{
    u8*   m_pNextOutputByte; // +0x00
    u64   m_nFreeInBuffer;   // +0x08
    u8    m_pad10[0x18];     // +0x10
    void* m_pUtlBuffer;      // +0x28
    u8*   m_pWorkBuffer;     // +0x30
};

struct JpegCompress_t
{
    u8             m_pad00[0x28];
    JpegDestMgr_t* m_pDest; // +0x28
};

struct RuiInterfaceTable_t
{
    void* m_pfn[27]; // 0x00..0xD0
};

struct PlayerChatRecord_t
{
    u8 m_data[0xD8]; // 216 bytes
};

struct RenderPoolObj_t;

struct Vec4Copy_t
{
    u32 v[4];
};

struct RenderStateCopy_t
{
    Vec4Copy_t b[25];      // +0x000..+0x18F (25 * 16 = 0x190)
    u32 f190, f194, f198, f19C;
    Vec4Copy_t b1A0;       // +0x1A0..+0x1AF
    u32 f1B0, f1B4, f1B8, f1BC;
    u8  c1C0;
    u8  c1C1;
    u8  m_pad1C2[6];
    u64 p1C8;
    u32 f1D0, f1D4, f1D8, f1DC;
    u32 f1E0, f1E4, f1E8, f1EC;
    u32 f1F0, f1F4, f1F8, f1FC;
};

struct NoiseState_t
{
    u64 m_pad00;
    u64 m_v08;
    u64 m_v10;
    u64 m_v18;
    u64 m_v20;
    u16 m_v28;
    u16 m_pad2A;
    u32 m_pad2C;
    u64 m_v30;
    u32 m_v38;
    u32 m_v3C;
    u64 m_v40;
    u64 m_v48;
    u64 m_v50;
    u32 m_v58;
};

struct ClientSlotRef_t
{
    u64 m_pad00;
    s32 m_nHandle; // +0x08
};

struct ModEntry_t
{
    char m_szName[0xB4]; // stride 0xB4
};

struct ClientChanEntryEG_t
{
    u8  m_pad00[0x08];
    s32 m_nVal08;      // +0x08 (offset +0x228 from slot)
    u16 m_pad0C;
    u8  m_bFlag0E;     // +0x0E (offset +0x22E from slot)
    u8  m_pad0F;       // stride 0x10
};

struct ClientChanSlotEG_t
{
    u8                  m_pad00[0x220];
    ClientChanEntryEG_t m_Entries[128]; // +0x220..+0xA1F
    u8                  m_padA20[0x228]; // stride 0xC48
};

struct HostJobParam_t
{
    u64 m_nVal00;
    u8  m_bVal08;
    u8  m_bVal09;
};

struct EfxJobSlot_t
{
    void* m_pArg;      // +0x00
    void* m_pfnJob;    // +0x08
    u8    m_nType;     // +0x10
    u8    m_bFlag11;   // +0x11
    u16   m_wPad12;    // +0x12
    u64   m_nRef14;    // +0x14 (unaligned? wait: 4+4)
    u32   m_nVal1C;    // +0x1C
    u64   m_nGen20;    // +0x20
    u64   m_nVal28;    // +0x28
    u8    m_pad30[0x10]; // stride 0x40
};

struct RenderPoolSlot_t
{
    RenderPoolObj_t* m_pPool;
    u64              m_pad08;
    u64              m_pad10; // stride 0x18
};

struct RenderPoolHolder_t
{
    u8               m_pad00[0x10060];
    RenderPoolSlot_t m_Slots[16];
};

struct EngineObj_t
{
    void** m_vtable;
    void*  m_pInstance; // +0x08
};

struct RenderCmdBuf_t
{
    u64 m_pad00;
    u8* m_pBase;     // +0x08
    u32 m_nOffset;   // +0x10
};

struct RenderCmd16_t
{
    void* m_pfn;
    void* m_pArg;
};

struct AviMaterial_t
{
    u8  m_pad00[0x40];
    s32 m_nWidth;  // +0x40
    s32 m_nHeight; // +0x44
};

struct AviSlot_t
{
    AviMaterial_t* m_pMat;
    u64            m_pad08; // stride 0x10
};

struct CAviObj_t
{
    u8         m_pad00[0x40];
    AviSlot_t* m_pSlots; // +0x40
};

struct BikMaterial_t
{
    u8  m_pad00[0xDC];
    s32 m_nWidth;     // +0xDC
    s32 m_nHeight;    // +0xE0
    u8  m_padE4[0x15];
    u8  m_bFinished;  // +0xF9
};

struct BikSlot_t
{
    BikMaterial_t* m_pMat;
    u64            m_pad08; // stride 0x10
};

struct CBikObj_t
{
    u64        m_pad00;
    BikSlot_t* m_pSlots; // +0x08
};

struct BenchmarkEntry_t
{
    u8 m_data[0x40]; // stride 64
};

struct AliasCmd_t
{
    s32         m_nArg0;
    s32         m_nArgc;     // +0x04
    u8          m_pad08[0x410];
    const char* m_pszArg1;   // +0x418
    const char* m_pszArg2;   // +0x420
};

struct NetStatsInfo_t
{
    const char* m_pszName;
    s32         m_nCount;
};

struct HostStateObj_t
{
    u8    m_bActive;        // +0x00
    u8    m_bFlag01;        // +0x01
    u8    m_pad02[0x0A];
    u8    m_bFlag0C;        // +0x0C
    u8    m_pad0D[3];
    float m_flStartTime;    // +0x10
    u32   m_pad14;
    u8    m_bFlag18;        // +0x18
    u8    m_pad19[0xEC97];
    u8    m_bFlagECB0;      // +0xECB0
    u8    m_padECB1[0xB87];
    u8    m_bFlagF838;      // +0xF838
};

struct EngineLoadObj_t
{
    void** m_vtable;
    s32    m_nState08; // +0x08
    s32    m_nState0C; // +0x0C
};

struct NetChanResetObj_t
{
    u8  m_pad00[0x88];
    u16 m_w88;            // +0x88
    u16 m_pad8A;
    u32 m_n8C;            // +0x8C
    u32 m_n90;            // +0x90
    u32 m_n94;            // +0x94
    u32 m_n98;            // +0x98
    s32 m_n9C;            // +0x9C
    u32 m_nA0;            // +0xA0
    u32 m_nA4;            // +0xA4
    u64 m_padA8;          // +0xA8
    u64 m_nB0;            // +0xB0
    u64 m_nB8;            // +0xB8
    u64 m_nC0;            // +0xC0
    u8  m_BufC8[0x1800];  // +0xC8..+0x18C7
    u8  m_bFlag18C8;      // +0x18C8
    u8  m_pad18C9[0x3F];
    u8  m_Buf1908[0x300]; // +0x1908..+0x1C07
    u8  m_pad1C08[0x08];
    u8  m_bFlag1C10;      // +0x1C10
};

struct BikInnerHandle_t
{
    u8  m_pad00[0x0C];
    s32 m_nFrame; // +0x0C
};

struct BikMaterialSync_t
{
    u8                m_pad00[0x30];
    BikInnerHandle_t* m_pBink;    // +0x30
    u8                m_pad38[0xAC];
    s32               m_nFrameE4; // +0xE4
    u8                m_padE8[0x80];
    u8                m_CS1[0x28]; // +0x168
    u8                m_CS2[0x28]; // +0x190
};

struct VMatrix4x4_t
{
    float m[4][4];
};

struct Matrix3x4EG_t
{
    float m[3][4];
};

struct Vec3EG_t
{
    float x, y, z;
};

struct ConVarIntEG_t
{
    u8  m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct PacketPayload1024_t
{
    u8 data[0x400];
};

struct NetPacketLogEntry_t
{
    u32                 m_nTimeMs;  // +0x00
    float               m_flVal04;  // +0x04
    float               m_flVal08;  // +0x08
    float               m_flVal0C;  // +0x0C
    u8                  m_pad10[0x10];
    void*               m_pArg20;   // +0x20
    void*               m_pArg28;   // +0x28
    void*               m_pArg30;   // +0x30
    PacketPayload1024_t m_Payload;  // +0x38..+0x437 (total 0x438)
};

struct VoiceResetObj_t
{
    u32 m_nVal00;         // +0x00
    u8  m_bVal04;         // +0x04
    u8  m_pad05[3];
    u32 m_nVal08;         // +0x08
    u32 m_nVal0C;         // +0x0C
    u32 m_nVal10;         // +0x10
    u32 m_nVal14;         // +0x14
    u32 m_nVal18;         // +0x18
    u8  m_Buf[0x200];     // +0x1C..+0x21B
    u32 m_pad21C;         // +0x21C
    u8  m_QueueA[0x30];   // +0x220
    u8  m_QueueB[0x30];   // +0x250
    u64 m_nVal280;        // +0x280
    u16 m_wVal288;        // +0x288
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern u32                g_nHostConVarFlags_141734EA8;
extern ConVarRef_t*       g_pHostConVarRef_141734EB8;
extern u8                 g_NetAddrA_160697B98[32];
extern u8                 g_NetAddrB_14B37CF50[32];
extern bool               g_bNetIsLocal_14B37CA21;
extern s32                g_nDisconnectState_14182E670;
extern s32                g_bNetLockActive_160697C58;
extern u8                 g_NetCriticalSection_160697C60[0x28];
extern void*              g_IMixerControlsVtable_14133C1C8;
extern void*              g_IVoiceRecordVtable_14133C258;
extern u8                 g_CbufLock_15FA75EB8[0x28];
extern u8                 g_CbufQueue_15FA82B10[64];
extern u8                 g_PlayerChatLock_14C063640[8];
extern PlayerChatRecord_t g_PlayerChatRecords_14C11DF60[0x800];
extern char               g_szChatChannelName_1418463C1[0x200];
extern s32                g_nChatChannelCount_1418465C4;
extern u8                 g_bLevelVpkActive_1666ECF20;
extern s32                g_nLevelVpkHandle_141717BB8;
extern const char*        g_pszGameDir;
extern s32                g_ClientSlotTable[65536];
extern s32                g_nModEntryCount;
extern ModEntry_t         g_ModEntries[64];
extern const char*        g_KeyBindingTable[310][5];
extern u8                 g_bVoiceActive;
extern u8                 g_bVoiceMuted;
extern s32                g_nVoiceLevel;
extern ClientChanSlotEG_t* g_pClientChanSlotsEG_14180A0F0;
extern u32                g_hMainHostJob;
extern s32                g_bEfxAsyncEnabled;
extern u8                 g_nEfxJobType;
extern EfxJobSlot_t       g_EfxJobSlots[4096];
extern u32                g_hEfxLastJob;
extern u8                 g_EfxJobFn[1];
extern RenderPoolObj_t*   g_pDefaultRenderPool;
extern void*              g_pGlobalPtrTarget_14D40B300;
extern s32                g_nGlobalPtrInitCount_14D40B2D4;
extern u8                 g_DefaultGlobalObj_141F0EC60[1];
extern u8                 g_RenderQueueCtx[1];
extern RenderCmdBuf_t*  (*g_pfnRenderCmdAlloc)(void* pCtx, u32 nSize, u32 nAlign);
extern void             (*g_pfnRenderCmdCommit)(u32 nSize);
extern u8                 g_RenderCmdFn0[1];
extern u8                 g_RenderCmdFn1[1];
extern u8                 g_RenderCmdFn2[1];
extern char               g_szPlayerNameBuf[256];
extern u8                 g_ClientBitFlagLock[0x28];
extern u32                g_ClientBitFlags[64];
extern s32                g_nNetStatsMode;
extern NetStatsInfo_t     g_NetStatsInfo;
extern s32                g_nNetStatsVal;
extern const char*        g_pszNetStatsLabel;
extern u8                 g_NetStatsObj[16];
extern u8                 g_bBenchmarkActive_16066FAC0;
extern s32                g_nBenchmarkIdx_16066FAC4;
extern s32                g_nBenchmarkCount_16066FAE8;
extern BenchmarkEntry_t*  g_pBenchmarkEntries_16066FAD0;
extern VMatrix4x4_t       g_matWorldToScreen_160697BB0;
extern ConVarIntEG_t*     g_pRuiOverlayConVar;
extern s32                g_nRuiOverlayFrame;
extern u32                g_nNetRecvLogIdx;
extern NetPacketLogEntry_t g_NetRecvLog[4];
extern u32                g_nNetSendLogIdx;
extern NetPacketLogEntry_t g_NetSendLog[4];
extern u32                g_nServerIdFlagsA_141734E08;
extern ConVarRef_t*       g_pServerIdRefA_141734E18;
extern u32                g_nServerIdFlagsB_141738478;
extern ConVarRef_t*       g_pServerIdRefB_141738488;
extern char               g_szServerIdBuf_16073AF30[0x80];
extern ConVarIntEG_t*     g_pToggleCmdConVar_1417463D8;

extern u8 g_RuiFn00_140301840[1]; extern u8 g_RuiFn01_140301960[1]; extern u8 g_RuiFn02_1402FC550[1]; extern u8 g_RuiFn03_1402FD180[1];
extern u8 g_RuiFn04_1402FD710[1]; extern u8 g_RuiFn05_1402FD5D0[1]; extern u8 g_RuiFn06_1402FD950[1]; extern u8 g_RuiFn07_1402FD970[1];
extern u8 g_RuiFn08_1402FD2C0[1]; extern u8 g_RuiFn09_1402FE1C0[1]; extern u8 g_RuiFn10_1402FE280[1]; extern u8 g_RuiFn11_1402FE300[1];
extern u8 g_RuiFn12_1402FE310[1]; extern u8 g_RuiFn13_1402FE5F0[1]; extern u8 g_RuiFn14_1402FE3F0[1]; extern u8 g_RuiFn15_1402FE3A0[1];
extern u8 g_RuiFn16_1402FE3D0[1]; extern u8 g_RuiFn17_1402FD990[1]; extern u8 g_RuiFn18_1402FBE80[1]; extern u8 g_RuiFn19_1402FBF00[1];
extern u8 g_RuiFn20_14C05F400[1]; extern u8 g_RuiFn21_14027AF70[1]; extern u8 g_RuiFn22_14027B2B0[1]; extern u8 g_RuiFn23_1402F5060[1];
extern u8 g_RuiFn24_140720570[1]; extern u8 g_RuiFn25_1402F5100[1]; extern u8 g_RuiFn26_1402F50E0[1];

extern void               Host_SetReasonString_14023D010(const char* psz);
extern bool               NetAdr_Compare_140479BF0(void* pA, void* pB, bool bCheckPort);
extern void               COM_ExplainDisconnection_140210590(s32 bPrint, const char* pszFmt, ...);
extern void               Host_Disconnect_14023CCA0(bool bShowMainMenu);
extern s32                NET_SendDatagram_1402662D0(void* pChan, void* pData, s32 nLen, void* pAdr, u8 bFlag);
extern TextSizePair_t     Rui_MeasureText_1402F5190(void* pFont, const char* pszText, bool bFlag);
extern void               CUtlBuffer_Put_14047EC90(void* pBuf, const void* pSrc, s64 nSize);
extern void               Sys_Error_Internal_140295600(const char* pszFmt, va_list ap);
extern void               Cbuf_InsertCmd_14046EDF0(void* pQueue, const char* pszCmd, s32 nTick, s32 nSource);
extern void               Cbuf_Execute_14020D5C0();
extern s32                CRT_strtol(const char* s, char** endptr, s32 base);
extern void               Community_JoinChannel(void* pArg0, bool bFlag, const char* pszEmpty, s32 nId);
extern void               Client_GetLightForPoint(void* pPoint, void* pArg1, u8 bClamp, float flScale, void* pArg4, void* pArg5, void* pArg6, void* pOut);
extern s32                Key_CodeForBinding(const char* pBinding, s32 nSlot, void* pArg2, s32 nArg3, s32 nArg4, s32 nArg5);
extern void               LevelVpk_ReleaseInternal_14023BDD0();
extern void               Rui_SetBoolProp_1402FE280(s32 nPropId, u8 bVal);
extern void               Rui_SetIntProp_1402FE310(void* pRui, s32 nVal);
extern void*              VGui_GetPanelScheme_140489E10(void* self);
extern void*              VGui_LookupControlClass_140489AF0(void* pScheme, const char* pszClass);
extern double             Plat_FloatTime();
extern void               AssetType_Register_140297BE0(u32 nFourCC, u32 nStructSize, u32 nAlign, void* pArg3, void* pArg4, void* pArg5, void* pArg6);
extern void               Client_SetDisconnectMode_140210590(s32 nMode);
extern void               JT_WaitForJobAndHelp(u32 hJob, s32 nFlags, u64 nMask);
extern void               Host_SubmitJobParam_140465E50(HostJobParam_t* pParam);
extern void               Host_FlushQueuePass_14022FEA0(s32 nPass);
extern u32                JT_AllocJobSlot();
extern void               JT_EnqueueJob(u8 nType, u32 nIdx);
extern void               JT_WakeWorkers(u8 nType, s32 nCount);
extern void               EngineVGui_SetStatusText(void* a, void* b, const char* psz);
extern void               RenderView_DrawInternal_14022D620(void* a, void* b, s32 c, s32 d);
extern void               CEngine_UnloadInternal(EngineObj_t* self);
extern bool               BikMaterial_Update(BikMaterial_t* pMat);
extern void               EG_LoadMapInternal_140341700(const char* pszPath, const char* pszName, u8 bFlag);
extern void*              EG_ResolvePlayerName(void* pArg);
extern char*              CRT_strncpy_EG(char* dst, const char* src, size_t n);
extern s32                EG_QueryNetStats();
extern void               EG_FormatBenchmarkMsg_140222110(void* pBuf, const char* fmt, ...);
extern void               EG_ExecBenchCmd_14020D370(s32 a, const char* pszCmd, s32 c);
extern double             EG_PlatFloatTime();
extern s32                CEngine_LoadInternal(EngineLoadObj_t* self, void* pArg, u8 bFlag);
extern void               EG_PostEngineLoad();
extern s32                EG_vsnprintf_CRT(char* dst, size_t nSize, const char* fmt, va_list ap);
extern u64*               EG_LocalPrintfOptions();
extern s32                EG_stdio_common_vsprintf(u64 opts, char* dst, size_t count, const char* fmt, void* locale, va_list ap);
extern void*              EG_memset_raw(void* dst, s32 val, size_t n);
extern u32                Engine_LookupLightCell(void* pPoint, s32* pOutA, u16* pOutB);
extern void               Engine_SampleLightCell(u32 nCell, float flScale, void* pOut);
extern void               Engine_FinalizeLightSample(void* pPoint, void* pOut);
extern void               DebugOverlay_AddBoxMatrix(const Matrix3x4EG_t* pMat, void* b, void* c, s32 d, s32 e, s32 f, s32 g, u8 h, float flDur);
extern void               Rui_DrawOverlayPass(void* a, s32 b, s32 nPass, void* pArg3, s32 nFrame, float flScale);
extern u32                EG_PlatGetMSTime();
extern s64                CRT_time64_EG_1411BBD44(s64* pOut);
extern void               VoiceQueue_Reset(void* pQueue);

extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
}

// ============================================================================
// EngineClient, Host, Net, VGui & RenderState Helpers
// ============================================================================

// @decomp va=0x1402000a0 symbol=CEngineClient_GetPlayerChatRecord status=cleaned name=CEngineClient::vfunc_382 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_GetPlayerChatRecord(void* /*self*/, s32 nIdx, PlayerChatRecord_t* pOut)
{
    if (nIdx >= 0x800)
    {
        pOut->m_data[0] = 0;
        return false;
    }
    AcquireSRWLockExclusive(g_PlayerChatLock_14C063640);
    *pOut = g_PlayerChatRecords_14C11DF60[nIdx];
    ReleaseSRWLockExclusive(g_PlayerChatLock_14C063640);
    return pOut->m_data[0] != 0;
}

// @decomp va=0x140200b10 symbol=CEngineClient_GetChatChannelInfo status=cleaned name=CEngineClient::vfunc_399 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_GetChatChannelInfo(void* /*self*/, const char** ppOutName)
{
    AcquireSRWLockExclusive(g_PlayerChatLock_14C063640);
    *ppOutName = g_szChatChannelName_1418463C1;
    s32 nCount = g_nChatChannelCount_1418465C4;
    ReleaseSRWLockExclusive(g_PlayerChatLock_14C063640);
    return nCount;
}

// @decomp va=0x140202010 symbol=CEngineClient_ExecuteClientCmd status=cleaned name=CEngineClient::vfunc_270 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_ExecuteClientCmd(void* /*self*/, const char* pszCmd)
{
    EnterCriticalSection(g_CbufLock_15FA75EB8);
    Cbuf_InsertCmd_14046EDF0(g_CbufQueue_15FA82B10, pszCmd, 0, -1);
    LeaveCriticalSection(g_CbufLock_15FA75EB8);
    EnterCriticalSection(g_CbufLock_15FA75EB8);
    Cbuf_InsertCmd_14046EDF0(g_CbufQueue_15FA82B10, "\n", 0, -1);
    LeaveCriticalSection(g_CbufLock_15FA75EB8);
    Cbuf_Execute_14020D5C0();
}

// @decomp va=0x140204ff0 symbol=CEngineClient_GetRuiInterfaceTable status=cleaned name=CEngineClient::vfunc_261 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_GetRuiInterfaceTable(void* /*self*/, RuiInterfaceTable_t* pOut)
{
    pOut->m_pfn[20] = g_RuiFn20_14C05F400;
    pOut->m_pfn[0]  = g_RuiFn00_140301840;
    pOut->m_pfn[1]  = g_RuiFn01_140301960;
    pOut->m_pfn[2]  = g_RuiFn02_1402FC550;
    pOut->m_pfn[3]  = g_RuiFn03_1402FD180;
    pOut->m_pfn[4]  = g_RuiFn04_1402FD710;
    pOut->m_pfn[5]  = g_RuiFn05_1402FD5D0;
    pOut->m_pfn[6]  = g_RuiFn06_1402FD950;
    pOut->m_pfn[7]  = g_RuiFn07_1402FD970;
    pOut->m_pfn[8]  = g_RuiFn08_1402FD2C0;
    pOut->m_pfn[9]  = g_RuiFn09_1402FE1C0;
    pOut->m_pfn[10] = g_RuiFn10_1402FE280;
    pOut->m_pfn[11] = g_RuiFn11_1402FE300;
    pOut->m_pfn[12] = g_RuiFn12_1402FE310;
    pOut->m_pfn[13] = g_RuiFn13_1402FE5F0;
    pOut->m_pfn[14] = g_RuiFn14_1402FE3F0;
    pOut->m_pfn[15] = g_RuiFn15_1402FE3A0;
    pOut->m_pfn[16] = g_RuiFn16_1402FE3D0;
    pOut->m_pfn[17] = g_RuiFn17_1402FD990;
    pOut->m_pfn[18] = g_RuiFn18_1402FBE80;
    pOut->m_pfn[19] = g_RuiFn19_1402FBF00;
    pOut->m_pfn[21] = g_RuiFn21_14027AF70;
    pOut->m_pfn[22] = g_RuiFn22_14027B2B0;
    pOut->m_pfn[23] = g_RuiFn23_1402F5060;
    pOut->m_pfn[24] = g_RuiFn24_140720570;
    pOut->m_pfn[25] = g_RuiFn25_1402F5100;
    pOut->m_pfn[26] = g_RuiFn26_1402F50E0;
}

// @decomp va=0x14022f6b0 symbol=Host_DispatchConVarString status=cleaned name=Host_DispatchConVarString subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_DispatchConVarString()
{
    const char* psz;
    if (g_nHostConVarFlags_141734EA8 & 0x1000)
    {
        psz = "FCVAR_NEVER_AS_STRING";
    }
    else
    {
        psz = g_pHostConVarRef_141734EB8->m_pszString;
        if (!psz)
            psz = "";
    }
    Host_SetReasonString_14023D010(psz);
}

// @decomp va=0x1402345c0 symbol=Host_CheckLocalAddress status=cleaned name=Host_CheckLocalAddress subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_CheckLocalAddress()
{
    g_bNetIsLocal_14B37CA21 = NetAdr_Compare_140479BF0(g_NetAddrA_160697B98, g_NetAddrB_14B37CF50, true);
}

// @decomp va=0x14023bf20 symbol=LevelVpk_Shutdown status=cleaned name=LevelVpk_Shutdown subsys=engine_core
extern "C" DECOMP_NOINLINE void LevelVpk_Shutdown()
{
    g_bLevelVpkActive_1666ECF20 = 0;
    LevelVpk_ReleaseInternal_14023BDD0();
    g_nLevelVpkHandle_141717BB8 = -1;
}

// @decomp va=0x14023ce60 symbol=Host_DisconnectCmd status=cleaned name=Host_DisconnectCmd subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_DisconnectCmd(const DisconnectCmd_t* pCmd)
{
    g_nDisconnectState_14182E670 = -1;
    if (pCmd->m_nArgc > 1)
    {
        COM_ExplainDisconnection_140210590(1, pCmd->m_pszReason);
    }
    Host_Disconnect_14023CCA0(true);
}

// @decomp va=0x140266480 symbol=NET_SendPacketJob status=cleaned name=NET_SendPacketJob subsys=engine_core
extern "C" DECOMP_NOINLINE s32 NET_SendPacketJob(NetPacketJob_t* pJob)
{
    return NET_SendDatagram_1402662D0(pJob->m_pChan, pJob, pJob->m_nLength, pJob->m_Adr, pJob->m_bFlag);
}

// @decomp va=0x1402681a0 symbol=NET_SyncLockIfActive status=cleaned name=NET_SyncLockIfActive subsys=engine_core
extern "C" DECOMP_NOINLINE void NET_SyncLockIfActive()
{
    if (g_bNetLockActive_160697C58 != 0)
    {
        EnterCriticalSection(g_NetCriticalSection_160697C60);
        LeaveCriticalSection(g_NetCriticalSection_160697C60);
    }
}

// @decomp va=0x1402681f0 symbol=NET_SyncLock status=cleaned name=NET_SyncLock subsys=engine_core
extern "C" DECOMP_NOINLINE void NET_SyncLock()
{
    EnterCriticalSection(g_NetCriticalSection_160697C60);
    LeaveCriticalSection(g_NetCriticalSection_160697C60);
}

// @decomp va=0x14027af30 symbol=RuiUtil_UpdatePropPair status=cleaned name=RuiUtil_UpdatePropPair subsys=engine_core
extern "C" DECOMP_NOINLINE void RuiUtil_UpdatePropPair(u8 bVal, void* pRui, s32 nVal)
{
    Rui_SetBoolProp_1402FE280(12, bVal);
    Rui_SetIntProp_1402FE310(pRui, nVal);
}

// @decomp va=0x14027b2b0 symbol=RuiUtil_GetTextSize status=cleaned name=RuiUtil_GetTextSize subsys=engine_core
extern "C" DECOMP_NOINLINE void RuiUtil_GetTextSize(
    void* pFont,
    const char* pszText,
    float flScale,
    bool bFlag,
    float* pOutW,
    float* pOutH)
{
    TextSizePair_t sz = Rui_MeasureText_1402F5190(pFont, pszText, bFlag);
    *pOutW = sz.w * flScale;
    *pOutH = sz.h * flScale;
}

// @decomp va=0x14027fe40 symbol=DevNetJPEG_EmptyOutputBuffer status=cleaned name=DevNet::DevNetJPEGImageCompressor::_EmptyOutputBufferCallback subsys=engine_core
extern "C" DECOMP_NOINLINE bool DevNetJPEG_EmptyOutputBuffer(JpegCompress_t* pCinfo)
{
    JpegDestMgr_t* pDest = pCinfo->m_pDest;
    CUtlBuffer_Put_14047EC90(pDest->m_pUtlBuffer, pDest->m_pWorkBuffer, 0x1000);
    pDest->m_pNextOutputByte = pDest->m_pWorkBuffer;
    pDest->m_nFreeInBuffer = 0x1000;
    return true;
}

// @decomp va=0x140281960 symbol=VGui_GetPanelControlClass status=cleaned name=shared_vfunc_281960 subsys=engine_core
extern "C" DECOMP_NOINLINE void* VGui_GetPanelControlClass(void* self)
{
    return VGui_LookupControlClass_140489AF0(VGui_GetPanelScheme_140489E10(self), "Panel");
}

// @decomp va=0x140281b10 symbol=VGui_GetCheckButtonClass status=cleaned name=CConVarCheckButton::vfunc_35 subsys=engine_core
extern "C" DECOMP_NOINLINE void* VGui_GetCheckButtonClass(void* self)
{
    return VGui_LookupControlClass_140489AF0(VGui_GetPanelScheme_140489E10(self), "CheckButton");
}

// @decomp va=0x140281c30 symbol=VGui_GetEditablePanelClass status=cleaned name=shared_vfunc_281c30 subsys=engine_core
extern "C" DECOMP_NOINLINE void* VGui_GetEditablePanelClass(void* self)
{
    return VGui_LookupControlClass_140489AF0(VGui_GetPanelScheme_140489E10(self), "EditablePanel");
}

// @decomp va=0x140281d40 symbol=VGui_GetTreeViewClass status=cleaned name=CVGuiTree::vfunc_35 subsys=engine_core
extern "C" DECOMP_NOINLINE void* VGui_GetTreeViewClass(void* self)
{
    return VGui_LookupControlClass_140489AF0(VGui_GetPanelScheme_140489E10(self), "TreeView");
}

// @decomp va=0x140286c60 symbol=VGui_GetDrawTreeFrameClass status=cleaned name=CDrawTreeFrame::vfunc_35 subsys=engine_core
extern "C" DECOMP_NOINLINE void* VGui_GetDrawTreeFrameClass(void* self)
{
    return VGui_LookupControlClass_140489AF0(VGui_GetPanelScheme_140489E10(self), "CDrawTreeFrame");
}

// @decomp va=0x140295820 symbol=Sys_Error status=cleaned name=Sys_Error subsys=engine_core
extern "C" DECOMP_NOINLINE void Sys_Error(const char* pszFmt, ...)
{
    va_list ap;
    va_start(ap, pszFmt);
    Sys_Error_Internal_140295600(pszFmt, ap);
    va_end(ap);
}

// @decomp va=0x1402970c0 symbol=Timer_HasElapsed status=cleaned name=Timer_HasElapsed subsys=engine_core
extern "C" DECOMP_NOINLINE bool Timer_HasElapsed(const double* pTargetTime)
{
    return Plat_FloatTime() >= *pTargetTime;
}

// @decomp va=0x14029f110 symbol=AssetType_RegisterANIR status=cleaned name=AssetType_RegisterANIR subsys=engine_core
extern "C" DECOMP_NOINLINE void AssetType_RegisterANIR(void* a, void* b, void* c, void* d)
{
    AssetType_Register_140297BE0(0x616E6972u, 0x330, 0x1C, a, b, c, d);
}

// @decomp va=0x14029f1e0 symbol=RenderState_CopyAssign status=cleaned name=RenderState_CopyAssign subsys=engine_core
extern "C" DECOMP_NOINLINE RenderStateCopy_t* RenderState_CopyAssign(RenderStateCopy_t* dst, const RenderStateCopy_t* src)
{
    dst->b[0]  = src->b[0];  dst->b[1]  = src->b[1];  dst->b[2]  = src->b[2];  dst->b[3]  = src->b[3];
    dst->b[4]  = src->b[4];  dst->b[5]  = src->b[5];  dst->b[6]  = src->b[6];  dst->b[7]  = src->b[7];
    dst->b[8]  = src->b[8];  dst->b[9]  = src->b[9];  dst->b[10] = src->b[10]; dst->b[11] = src->b[11];
    dst->b[12] = src->b[12]; dst->b[13] = src->b[13]; dst->b[14] = src->b[14]; dst->b[15] = src->b[15];
    dst->b[16] = src->b[16]; dst->b[17] = src->b[17]; dst->b[18] = src->b[18]; dst->b[19] = src->b[19];
    dst->b[20] = src->b[20]; dst->b[21] = src->b[21]; dst->b[22] = src->b[22]; dst->b[23] = src->b[23];
    dst->b[24] = src->b[24];
    dst->f190 = src->f190; dst->f194 = src->f194; dst->f198 = src->f198; dst->f19C = src->f19C;
    dst->b1A0 = src->b1A0;
    dst->f1B0 = src->f1B0; dst->f1B4 = src->f1B4; dst->f1B8 = src->f1B8; dst->f1BC = src->f1BC;
    dst->c1C0 = src->c1C0;
    dst->c1C1 = src->c1C1;
    dst->p1C8 = src->p1C8;
    dst->f1D0 = src->f1D0; dst->f1D4 = src->f1D4; dst->f1D8 = src->f1D8; dst->f1DC = src->f1DC;
    dst->f1E0 = src->f1E0; dst->f1E4 = src->f1E4; dst->f1E8 = src->f1E8; dst->f1EC = src->f1EC;
    dst->f1F0 = src->f1F0; dst->f1F4 = src->f1F4; dst->f1F8 = src->f1F8; dst->f1FC = src->f1FC;
    return dst;
}

// @decomp va=0x1402a3770 symbol=IMixerControls_VectorDtor status=cleaned name=IMixerControls::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* IMixerControls_VectorDtor(void** self, u32 flags)
{
    *self = &g_IMixerControlsVtable_14133C1C8;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x1402a44a0 symbol=IVoiceRecord_VectorDtor status=cleaned name=IVoiceRecord::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* IVoiceRecord_VectorDtor(void** self, u32 flags)
{
    *self = &g_IVoiceRecordVtable_14133C258;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x140202940 symbol=CEngineClient_DisconnectMenu status=cleaned name=CEngineClient::vfunc_18 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_DisconnectMenu()
{
    Client_SetDisconnectMode_140210590(1);
    Host_Disconnect_14023CCA0(true);
}

// @decomp va=0x140204d10 symbol=CEngineClient_GetChanEntryByte status=cleaned name=CEngineClient::vfunc_234 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 CEngineClient_GetChanEntryByte(void* /*self*/, s32 nSlot, s32 nIdx)
{
    ClientChanSlotEG_t* pSlots = g_pClientChanSlotsEG_14180A0F0;
    if (pSlots)
    {
        return pSlots[nSlot].m_Entries[nIdx & 0x7F].m_bFlag0E;
    }
    return 0;
}

// @decomp va=0x140204d70 symbol=CEngineClient_GetChanEntryInt status=cleaned name=CEngineClient::vfunc_236 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_GetChanEntryInt(void* /*self*/, s32 nSlot, s32 nIdx)
{
    ClientChanSlotEG_t* pSlots = g_pClientChanSlotsEG_14180A0F0;
    if (pSlots)
    {
        return pSlots[nSlot].m_Entries[nIdx & 0x7F].m_nVal08;
    }
    return 0;
}

// @decomp va=0x14022f6f0 symbol=Host_ResetJobParam status=cleaned name=Host_ResetJobParam subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_ResetJobParam()
{
    HostJobParam_t param;
    param.m_nVal00 = 0;
    param.m_bVal08 = 1;
    param.m_bVal09 = 1;
    Host_SubmitJobParam_140465E50(&param);
}

// @decomp va=0x14022ffc0 symbol=Host_FlushQueues status=cleaned name=Host_FlushQueues subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_FlushQueues()
{
    Host_FlushQueuePass_14022FEA0(0);
    Host_FlushQueuePass_14022FEA0(1);
}

// @decomp va=0x14027fe80 symbol=DevNetJPEG_TermDestination status=cleaned name=DevNet::DevNetJPEGImageCompressor::_TermDestinationCallback subsys=engine_core
extern "C" DECOMP_NOINLINE void DevNetJPEG_TermDestination(JpegCompress_t* pCinfo)
{
    JpegDestMgr_t* pDest = pCinfo->m_pDest;
    u64 nBytes = 0x1000 - pDest->m_nFreeInBuffer;
    if (nBytes != 0)
    {
        CUtlBuffer_Put_14047EC90(pDest->m_pUtlBuffer, pDest->m_pWorkBuffer, (s64)nBytes);
    }
}

// @decomp va=0x1402863c0 symbol=CVRenderView_DrawForward status=cleaned name=CVRenderView::vfunc_11 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_DrawForward(void* /*self*/, void* a, void* b, s32 c, s32 d)
{
    RenderView_DrawInternal_14022D620(a, b, c, d);
}

// @decomp va=0x1402a19b0 symbol=Engine_InitGlobalPtr status=cleaned name=shared_vfunc_2a19b0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Engine_InitGlobalPtr()
{
    void* p = g_pGlobalPtrTarget_14D40B300;
    if (!p)
        p = g_DefaultGlobalObj_141F0EC60;
    ++g_nGlobalPtrInitCount_14D40B2D4;
    g_pGlobalPtrTarget_14D40B300 = p;
    return true;
}

// @decomp va=0x1402014c0 symbol=Engine_FormatAndLoadMap status=cleaned name=Engine_FormatAndLoadMap subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_FormatAndLoadMap(const char* pszName, u8 bFlag)
{
    char szPath[260];
    Format_14047CBE0(szPath, sizeof(szPath), "vpk/client_%s.bsp", pszName);
    EG_LoadMapInternal_140341700(szPath, pszName, bFlag);
}

// @decomp va=0x140201930 symbol=CEngineClient_SetWorldToScreenMatrix status=cleaned name=CEngineClient::vfunc_6 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_SetWorldToScreenMatrix(void* /*self*/, const VMatrix4x4_t* pMat)
{
    if (pMat)
    {
        g_matWorldToScreen_160697BB0 = *pMat;
    }
    else
    {
        static const VMatrix4x4_t s_Identity = {
            {
                { 1.0f, 0.0f, 0.0f, 0.0f },
                { 0.0f, 1.0f, 0.0f, 0.0f },
                { 0.0f, 0.0f, 1.0f, 0.0f },
                { 0.0f, 0.0f, 0.0f, 1.0f },
            }
        };
        g_matWorldToScreen_160697BB0 = s_Identity;
    }
}

// @decomp va=0x14020ab10 symbol=Host_StepBenchmark status=cleaned name=Host_StepBenchmark subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_StepBenchmark()
{
    if (!g_bBenchmarkActive_16066FAC0)
        return;
    s32 nIdx = g_nBenchmarkIdx_16066FAC4;
    if (nIdx >= 0 && nIdx < g_nBenchmarkCount_16066FAE8)
    {
        u8 msgBuf[0x120];
        EG_FormatBenchmarkMsg_140222110(msgBuf, "map %s\n", &g_pBenchmarkEntries_16066FAD0[nIdx]);
        EG_ExecBenchCmd_14020D370(0, (const char*)(msgBuf + 9), 0);
        ++g_nBenchmarkIdx_16066FAC4;
        return;
    }
    EnterCriticalSection(g_CbufLock_15FA75EB8);
    Cbuf_InsertCmd_14046EDF0(g_CbufQueue_15FA82B10, "quit\n", 0, -1);
    LeaveCriticalSection(g_CbufLock_15FA75EB8);
}

// @decomp va=0x140238340 symbol=Host_FormatServerId status=cleaned name=Host_FormatServerId subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_FormatServerId()
{
    s64 nTime;
    CRT_time64_EG_1411BBD44(&nTime);
    const char* pszA;
    if (g_nServerIdFlagsA_141734E08 & 0x1000)
    {
        pszA = "FCVAR_NEVER_AS_STRING";
    }
    else
    {
        pszA = g_pServerIdRefA_141734E18->m_pszString;
        if (!pszA)
            pszA = "";
    }
    const char* pszB;
    if (g_nServerIdFlagsB_141738478 & 0x1000)
    {
        pszB = "FCVAR_NEVER_AS_STRING";
    }
    else
    {
        pszB = g_pServerIdRefB_141738488->m_pszString;
        if (!pszB)
            pszB = "";
    }
    Format_14047CBE0(g_szServerIdBuf_16073AF30, sizeof(g_szServerIdBuf_16073AF30), "%s:%s:%I64u", pszB, pszA, nTime);
}

// @decomp va=0x1402a1f90 symbol=Host_ToggleConVarCmd status=cleaned name=Host_ToggleConVarCmd subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_ToggleConVarCmd()
{
    if (g_pToggleCmdConVar_1417463D8->m_nValue != 0)
    {
        EnterCriticalSection(g_CbufLock_15FA75EB8);
        Cbuf_InsertCmd_14046EDF0(g_CbufQueue_15FA82B10, "voicerecord_toggle on\n", 0, -1);
    }
    else
    {
        EnterCriticalSection(g_CbufLock_15FA75EB8);
        Cbuf_InsertCmd_14046EDF0(g_CbufQueue_15FA82B10, "voicerecord_toggle off\n", 0, -1);
    }
    LeaveCriticalSection(g_CbufLock_15FA75EB8);
}
