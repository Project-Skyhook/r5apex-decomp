// Source Engine: CClientState, CEngineClient, CEngineVGui, CVRenderView,
// CIVDebugOverlay, CBik, NetAdr & VoiceRecord Helpers

#include "tier0/platform.h"
#include <cstdarg>

// ============================================================================
// Data Structures
// ============================================================================

struct ClientTimingState_t
{
    u64   m_nVal00;        // +0x00
    u64   m_nVal08;        // +0x08
    u32   m_nVal10;        // +0x10
    float m_flScales[24];  // +0x14..+0x73 (24 * 4 = 0x60)
    u32   m_nVal74;        // +0x74
    u32   m_nVal78;        // +0x78
    u32   m_nVal7C;        // +0x7C
    u32   m_nVal80;        // +0x80
    u32   m_nStartMs;      // +0x84
    u32   m_nVal88;        // +0x88
    u64   m_nVal8C;        // +0x8C
};

struct NetAdrParsed_t
{
    s32 m_nType;           // +0x00
    u8  m_Addr[16];        // +0x04..+0x13
    u16 m_nPort;           // +0x14
    u8  m_bPad16;          // +0x16
    u8  m_bFlag17;         // +0x17
};

struct NetAdrOut_t
{
    s32 m_nType;           // +0x00
    u8  m_Addr[16];        // +0x04..+0x13
    u16 m_nPort;           // +0x14
};

struct AddrBlock16_t
{
    u8 data[16];
};

struct ClientMsgBase_t
{
    u8   m_pad00[0x20];
    s32  m_nTick;          // +0x20
    s32  m_nFlags;         // +0x24
};

struct ClientStateObj_t
{
    u8  m_pad00[0x1833C];
    s32 m_nLastTick;       // +0x1833C
    s32 m_nTickCount;      // +0x18340
};

struct ServerInfoMsg_t
{
    u8   m_pad00[0x20];
    u64  m_nCrc;           // +0x20
    char m_szName[256];    // +0x28
};

struct TableLookupRec_t
{
    u8  m_pad00[0x18];
    u64 m_nCrc;            // +0x18
};

struct VoiceRecordObj_t
{
    u8    m_pad00[0x1C];
    u8    m_Buf[0x200];    // +0x1C..+0x21B
    u32   m_pad21C;        // +0x21C
    void* m_pFnA;          // +0x220
    u64   m_a228;          // +0x228
    u64   m_a230;          // +0x230
    u64   m_a238;          // +0x238
    u32   m_a240;          // +0x240
    s32   m_a244;          // +0x244
    u64   m_a248;          // +0x248
    void* m_pFnB;          // +0x250
    u64   m_b258;          // +0x258
    u64   m_b260;          // +0x260
    u64   m_b268;          // +0x268
    u32   m_b270;          // +0x270
    s32   m_b274;          // +0x274
    u64   m_b278;          // +0x278
    u8    m_pad280[0x10];
    u8    m_CS[0x28];      // +0x290
};

struct EngineSlot192_t
{
    u8 m_data[0xC0];
};

struct EngineVGuiFlags_t
{
    u8 m_pad00[0xE8];
    u8 m_nFlags;           // +0xE8
};

struct RenderDispatchObj_t
{
    u8    m_pad00[0x10060];
    void* m_pPoolA;        // +0x10060
    u32   m_pad10068;
    s32   m_nValA;         // +0x1006C
    u8    m_pad10070[0x20];
    void* m_pPoolB;        // +0x10090
    u64   m_pad10098;
    s32   m_nValB;         // +0x100A0
};

struct BikChannel_t
{
    u8  m_pad00[0x1C0];
    s32 m_nState;          // +0x1C0
    u8  m_pad1C4[0x5EC];   // stride 0x7B0
};

struct BikMatProps_t
{
    u8  m_pad00[0x3C];
    s32 m_nProp3C;         // +0x3C
    s32 m_nProp40;         // +0x40
    s32 m_nProp44;         // +0x44
    s32 m_nProp48;         // +0x48
};

struct BikSlotEntry_t
{
    BikMatProps_t* m_pMat;
    u64            m_pad08;
};

struct CBikTable_t
{
    u64             m_pad00;
    BikSlotEntry_t* m_pSlots; // +0x08
};

struct PlayerRecordInfo_t
{
    u8  m_pad00[0x6C];
    u8  m_nPlatform;      // +0x6C
    u8  m_pad6D[0x24];
    u8  m_bFlag91;        // +0x91
    u8  m_bFlag92;        // +0x92
    u8  m_pad93[0x15];
    s64 m_nTimestampA8;   // +0xA8
    u8  m_padB0[0x30];    // total 0xE0
};

struct BitReaderObj_t
{
    const char* m_pszName; // +0x00
    u8          m_bOverflow; // +0x08
};

struct ClientMsg4_t
{
    u8             m_pad00[0x28];
    BitReaderObj_t m_Reader; // +0x28
};

struct BikMatSyncCS_t
{
    u8    m_pad00[0x30];
    void* m_pBink;    // +0x30
    u8    m_pad38[0xAC];
    s32   m_nFrameE4; // +0xE4
    u8    m_padE8[0x80];
    u8    m_CS1[0x28]; // +0x168
    u8    m_CS2[0x28]; // +0x190
};

struct BikMatSlotCS_t
{
    BikMatSyncCS_t* m_pMat;
    u64             m_pad08;
};

struct CBikSyncTable_t
{
    u64             m_pad00;
    BikMatSlotCS_t* m_pSlots; // +0x08
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern EngineSlot192_t g_EngineClientSlots[64];
extern s32             g_nScreenWidth_14B37D964;
extern s32             g_nScreenHeight_14B37D960;
extern u32             g_nFlushCounter;
extern u8              g_Msg8Payload[64];
extern u8              g_bClientFlagA_14C18A005;
extern u8              g_bClientFlagB;
extern void*           g_pClientChanTable;
extern s32             g_nHostTickA;
extern s32             g_nHostTickB;
extern AddrBlock16_t   g_NetLoopbackAddr;
extern float           g_flViewFov;
extern u32             g_nViewFlags;
extern s32             g_nCurFrameId;
extern s32             g_nPrevFrameId;
extern u8              g_VoiceDefaultFn[1];
extern u8              g_bTimingQpcInited;
extern s64             g_nQpcFreq;
extern s64             g_nQpcTicksPerMs;
extern s64             g_nQpcStart;
extern u8              g_bTimingUseSimClock;
extern double          g_flSimClockTime;
extern u8              g_PropLookupTable[64];
extern const char*     g_pszPlatformNames[16];
extern const char*     g_pszUnknownPlatform;
extern void*           g_pBikGlobalTarget;
extern s32             g_nBikInitCount;
extern u8              g_BikDefaultObj[1];
extern void*           g_pBikSubSysA;
extern void*           g_pBikSubSysB;
extern u8              g_bClientConnectFlag;
extern u8              g_bClientSessionReady;
extern s32             g_nClientSessionState;
extern void*           g_pClientSessionCtx;
extern u8              g_ClientConnectCb[1];
extern u8              g_ChatChannelLockCS[8];
extern s32             g_nChatChannelIdCS;
extern char            g_szChatChannelBufCS[512];
extern u8              g_BikParamA[1];
extern u8              g_BikParamB[1];
extern u8              g_BikParamC[1];
extern void          (*g_pfnBinkSetParam)(void* pBink, s32 nParam, void* pVal);

extern bool            Input_IsKeyDownA(void* pArg);
extern bool            Input_IsKeyDownB(void* pArg);
extern bool            Input_IsKeyDownC(void* pArg);
extern void            Input_Forward97(void* a, u8 b, void* c);
extern void            Input_Forward98(u8 a, void* b, u8 c);
extern void            Client_Forward113(void* a, void* b, void* c);
extern void            Client_FlushPending();
extern void            Client_SendMsg8(s32 nType, void* pPayload, s32 a, s32 b);
extern void            Client_Forward417(void* a, void* b, void* c);
extern void            Client_FormatVersion(char* dst, s64 nSize, const char* pszFmt);
extern void            Client_Forward239(void* a, void* b, void* c);
extern void            DebugOverlay_AddLine(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, u8 h, float flDur);
extern void            DebugOverlay_AddBox(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, u8 h, float flDur);
extern char*           CRT_strncpy_eg(char* dst, const char* src, size_t n);
extern bool            NetAdr_ParseInternal(NetAdrParsed_t* pOut, const char* psz, bool bAllowPort);
extern void            Rui_UpdateStep1();
extern void            Rui_UpdateStep2();
extern void            RenderView_Forward7(void* a, s32 b, void* c);
extern void            RenderView_Forward8(void* a, void* b, s32 c);
extern void            ClientState_ForwardMsgInternal(u8* pBase, s32 nTick, s32 nFlags, const ClientMsgBase_t* pMsg);
extern TableLookupRec_t* ServerTable_Find(const char* pszName);
extern void            Client_FormatDisconnect(const char* pszFmt, const char** pArgs, s32 nArgs, char* pBuf, s32 nBufLen, void* pExtra);
extern void            Client_SetDisconnectMsg(s32 nMode, const char* pszMsg);
extern void            ClientState_Disconnect(u8* pBase, bool bFlag);
extern void            ClientState_WarnMismatch(u8* pBase, const ServerInfoMsg_t* pMsg, const char* pszFmt);
extern void            ClientState_HandleMsg32(void* pMsg);
extern void            ClientState_HandleMsg33(void* pMsg);
extern void            ClientState_HandleMsg15(void* pMsg);
extern void            RenderPool_ExecA(RenderDispatchObj_t* self, s32 nVal, void* pPool);
extern void            RenderPool_ExecB(RenderDispatchObj_t* self, s32 nVal, void* pPool);
extern void*           CRT_memset_eg(void* dst, s32 val, size_t n);
extern void            VoiceRecord_InitInternal(VoiceRecordObj_t* self);
extern bool            PropTable_LookupU64(void* pTable, void* pKey, u64* pOut);
extern bool            PlayerInfo_Query(s32 nPlayerIdx, PlayerRecordInfo_t* pOut);
extern u32             Plat_GetMSTime();
extern void            BitReader_ReadBits(BitReaderObj_t* pReader, void* pOut, s32 nBits);
extern void            ClientMsg4_HandleType0(BitReaderObj_t* pReader);
extern void            ClientMsg4_HandleType4(BitReaderObj_t* pReader);
extern void            ClientMsg4_HandleType5(u32 a, u8 b, u8 c);
extern void*           Client_GetSessionTicket();
extern void            Client_BeginConnect(void* pCtx, void* pTicket, s32 nArg, s32 nOne, const char* pszFmt, s32 nTimeout, void* pCb, void* pNull);
extern void*           PropTable_FindNode(void* pKey, void* pTable);
extern u8              PropTable_ReadBool(void* pTable, void* pNode, void* pSubKey, u64* pTmp);

extern __declspec(dllimport) void __stdcall InitializeCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern __declspec(dllimport) void __stdcall QueryPerformanceFrequency(s64* lpFreq);
extern __declspec(dllimport) void __stdcall QueryPerformanceCounter(s64* lpCount);
extern __declspec(dllimport) void __stdcall GlobalMemoryStatus(void* status);
}

// ============================================================================
// EngineClient, ClientState, DebugOverlay, RenderView, Bik & Voice Helpers
// ============================================================================

// @decomp va=0x1401fd8a0 symbol=Con_NPrintf status=cleaned name=Con_NPrintf subsys=engine_core
extern "C" DECOMP_NOINLINE void Con_NPrintf(...)
{
}

// @decomp va=0x1401fe340 symbol=CEngineClient_IsKeyDown70 status=cleaned name=CEngineClient::vfunc_70 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_IsKeyDown70(void* /*self*/, void* pArg)
{
    return (s32)Input_IsKeyDownA(pArg);
}

// @decomp va=0x1401fe360 symbol=CEngineClient_IsKeyDown71 status=cleaned name=CEngineClient::vfunc_71 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_IsKeyDown71(void* /*self*/, void* pArg)
{
    return (s32)Input_IsKeyDownB(pArg);
}

// @decomp va=0x1401fe390 symbol=CEngineClient_IsKeyDown73 status=cleaned name=CEngineClient::vfunc_73 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_IsKeyDown73(void* /*self*/, void* pArg)
{
    return (s32)Input_IsKeyDownC(pArg);
}

// @decomp va=0x1401fe3f0 symbol=CEngineClient_GetSlotEntry status=cleaned name=CEngineClient::vfunc_78 subsys=engine_core
extern "C" DECOMP_NOINLINE EngineSlot192_t* CEngineClient_GetSlotEntry(void* /*self*/, u64 nIdx)
{
    return &g_EngineClientSlots[nIdx];
}

// @decomp va=0x1401fe700 symbol=CEngineClient_Forward97 status=cleaned name=CEngineClient::vfunc_97 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_Forward97(void* /*self*/, void* a, u8 b, void* c)
{
    Input_Forward97(a, b, c);
}

// @decomp va=0x1401fe720 symbol=CEngineClient_Forward98 status=cleaned name=CEngineClient::vfunc_98 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_Forward98(void* /*self*/, u8 a, void* b, u8 c)
{
    Input_Forward98(a, b, c);
}

// @decomp va=0x1401fe9f0 symbol=CEngineClient_Forward113 status=cleaned name=CEngineClient::vfunc_113 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_Forward113(void* /*self*/, void* a, void* b, void* c)
{
    Client_Forward113(a, b, c);
}

// @decomp va=0x1401ff250 symbol=CEngineClient_GetScreenSize status=cleaned name=CEngineClient::vfunc_186 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_GetScreenSize(void* /*self*/, s32* pOutW, s32* pOutH)
{
    *pOutW = g_nScreenWidth_14B37D964;
    *pOutH = g_nScreenHeight_14B37D960;
}

// @decomp va=0x1401ff2f0 symbol=CEngineClient_FlushAndCount status=cleaned name=CEngineClient::vfunc_324 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_FlushAndCount()
{
    Client_FlushPending();
    ++g_nFlushCounter;
}

// @decomp va=0x1401ff6f0 symbol=CEngineClient_GetBoolProp status=cleaned name=CEngineClient::vfunc_342 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_GetBoolProp(void* /*self*/, void* pKey, void* pSubKey, u8* pOut)
{
    void* pNode = PropTable_FindNode(pKey, g_PropLookupTable);
    if (!pNode)
        return false;
    u64 nTmp;
    *pOut = PropTable_ReadBool(g_PropLookupTable, pNode, pSubKey, &nTmp);
    return true;
}

// @decomp va=0x1401ff7c0 symbol=CEngineClient_LookupU64Prop status=cleaned name=CEngineClient::vfunc_346 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_LookupU64Prop(void* /*self*/, void* /*a*/, void* pKey, u64* pOut)
{
    u64 nVal;
    if (!PropTable_LookupU64(g_PropLookupTable, pKey, &nVal))
        return false;
    *pOut = nVal;
    return true;
}

// @decomp va=0x140200200 symbol=CEngineClient_GetPlayerPlatformName status=cleaned name=CEngineClient::vfunc_377 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CEngineClient_GetPlayerPlatformName(void* /*self*/, s32 nIdx)
{
    PlayerRecordInfo_t info;
    if (PlayerInfo_Query(nIdx, &info))
    {
        return g_pszPlatformNames[info.m_nPlatform];
    }
    return g_pszUnknownPlatform;
}

// @decomp va=0x140200250 symbol=CEngineClient_IsPlayerActiveRecent status=cleaned name=CEngineClient::vfunc_378 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_IsPlayerActiveRecent(void* /*self*/, s32 nIdx)
{
    PlayerRecordInfo_t info;
    if (PlayerInfo_Query(nIdx, &info))
    {
        return ((s64)(u64)Plat_GetMSTime() - info.m_nTimestampA8) < 200;
    }
    return 0;
}

// @decomp va=0x140200530 symbol=CEngineClient_ToggleFlag status=cleaned name=CEngineClient::vfunc_384 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_ToggleFlag()
{
    g_bClientFlagB = 1;
    g_bClientFlagA_14C18A005 = (g_bClientFlagA_14C18A005 == 0);
}

// @decomp va=0x140200b50 symbol=CEngineClient_ClearChatChannel status=cleaned name=CEngineClient::vfunc_400 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_ClearChatChannel(void* /*self*/, s32 nId)
{
    AcquireSRWLockExclusive(g_ChatChannelLockCS);
    if (g_nChatChannelIdCS == nId)
    {
        CRT_strncpy_eg(g_szChatChannelBufCS, "", sizeof(g_szChatChannelBufCS));
        g_szChatChannelBufCS[511] = '\0';
    }
    ReleaseSRWLockExclusive(g_ChatChannelLockCS);
}

// @decomp va=0x140200ba0 symbol=CEngineClient_Forward417 status=cleaned name=CEngineClient::vfunc_417 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_Forward417(void* /*self*/, void* a, void* b, void* c)
{
    Client_Forward417(a, b, c);
}

// @decomp va=0x140204820 symbol=CEngineClient_FormatVersion status=cleaned name=CEngineClient::vfunc_312 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_FormatVersion(void* /*self*/, char* dst, s32 nLen)
{
    Client_FormatVersion(dst, (s64)nLen, "console/R1_product_1_widescreen");
}

// @decomp va=0x1402049d0 symbol=CEngineClient_Forward239 status=cleaned name=CEngineClient::vfunc_239 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_Forward239(void* /*self*/, void* a, void* b, void* c)
{
    Client_Forward239(a, b, c);
}

// @decomp va=0x140204e20 symbol=CEngineClient_GetChanCount status=cleaned name=CEngineClient::vfunc_238 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_GetChanCount()
{
    return g_pClientChanTable ? 0x80 : 0;
}

// @decomp va=0x140208770 symbol=CIVDebugOverlay_AddBoxOverlay status=cleaned name=CIVDebugOverlay::vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_AddBoxOverlay(
    void* /*self*/,
    void* a,
    void* b,
    void* c,
    s32 d,
    s32 e,
    s32 f,
    s32 g,
    u8 h,
    float flDur)
{
    DebugOverlay_AddBox(a, b, c, d, e, f, g, h, flDur);
}

// @decomp va=0x1402087e0 symbol=CIVDebugOverlay_AddLineOverlay status=cleaned name=CIVDebugOverlay::vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_AddLineOverlay(
    void* /*self*/,
    void* a,
    void* b,
    void* c,
    s32 d,
    s32 e,
    s32 f,
    s32 g,
    u8 h,
    float flDur)
{
    DebugOverlay_AddLine(a, b, c, d, e, f, g, h, flDur);
}

// @decomp va=0x14022d0a0 symbol=Host_IsTickMismatch status=cleaned name=Host_IsTickMismatch subsys=engine_core
extern "C" DECOMP_NOINLINE bool Host_IsTickMismatch()
{
    return g_nHostTickB != g_nHostTickA;
}

// @decomp va=0x14023b9f0 symbol=NET_PrintFunc status=cleaned name=NET_PrintFunc subsys=engine_core
extern "C" DECOMP_NOINLINE void NET_PrintFunc(void* /*a*/, ...)
{
}

// @decomp va=0x14027abe0 symbol=Rui_ChainUpdate status=cleaned name=Rui_ChainUpdate subsys=engine_core
extern "C" DECOMP_NOINLINE void Rui_ChainUpdate()
{
    Rui_UpdateStep1();
    Rui_UpdateStep2();
}

// @decomp va=0x140281fb0 symbol=CEngineVGui_SetFlagBit3 status=cleaned name=CEngineVGui::vfunc_49 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_SetFlagBit3(EngineVGuiFlags_t* self, bool bVal)
{
    self->m_nFlags = (self->m_nFlags & 0xF7u) | ((u8)bVal << 3);
}

// @decomp va=0x140281fe0 symbol=CEngineVGui_SetFlagBit4 status=cleaned name=CEngineVGui::vfunc_50 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_SetFlagBit4(EngineVGuiFlags_t* self, bool bVal)
{
    self->m_nFlags = (self->m_nFlags & 0xEFu) | ((u8)bVal << 4);
}

// @decomp va=0x140285f30 symbol=CVRenderView_SetFovAndFlags status=cleaned name=CVRenderView::vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_SetFovAndFlags(void* /*self*/, float flFov, u32 nFlags)
{
    g_flViewFov = flFov;
    g_nViewFlags = nFlags;
}

// @decomp va=0x1402861d0 symbol=CVRenderView_Forward7 status=cleaned name=CVRenderView::vfunc_7 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_Forward7(void* /*self*/, void* a, s32 b, void* c)
{
    RenderView_Forward7(a, b, c);
}

// @decomp va=0x1402861e0 symbol=CVRenderView_Forward8 status=cleaned name=CVRenderView::vfunc_8 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_Forward8(void* /*self*/, void* a, void* b, s32 c)
{
    RenderView_Forward8(a, b, c);
}

// @decomp va=0x14028c850 symbol=CClientState_ForwardMsg status=cleaned name=CClientState::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void CClientState_ForwardMsg(u8* self, const ClientMsgBase_t* pMsg)
{
    ClientState_ForwardMsgInternal(self - 0x10, pMsg->m_nTick, pMsg->m_nFlags, pMsg);
}

// @decomp va=0x14028c870 symbol=CClientState_DisconnectWithTableMsg status=cleaned name=CClientState_DisconnectWithTableMsg subsys=engine_core
extern "C" DECOMP_NOINLINE void CClientState_DisconnectWithTableMsg(
    u8* self,
    const ServerInfoMsg_t* pMsg,
    const char* pszFmt)
{
    char szBuf[1024];
    const char* pArg = pMsg->m_szName;
    Client_FormatDisconnect(pszFmt, &pArg, 1, szBuf, sizeof(szBuf), nullptr);
    Client_SetDisconnectMsg(1, szBuf);
    ClientState_Disconnect(self, true);
}

// @decomp va=0x14028d2e0 symbol=CClientState_ProcessMsg32 status=cleaned name=CClientState::vfunc_32 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessMsg32(void* /*self*/, void* pMsg)
{
    ClientState_HandleMsg32(pMsg);
    return true;
}

// @decomp va=0x14028d300 symbol=CClientState_ProcessMsg4 status=cleaned name=CClientState::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessMsg4(void* /*self*/, ClientMsg4_t* pMsg)
{
    BitReaderObj_t* pReader = &pMsg->m_Reader;
    pReader->m_pszName = "MTX_ReadUserMsg";
    u8 nType;
    BitReader_ReadBits(pReader, &nType, 8);
    if (nType == 0)
    {
        ClientMsg4_HandleType0(pReader);
        return true;
    }
    if (nType == 4)
    {
        ClientMsg4_HandleType4(pReader);
        return true;
    }
    if (nType == 5)
    {
        u32 nId;
        u8 bVal1;
        pReader->m_pszName = "MTX_ReadUserMsg_QueryCompleted";
        BitReader_ReadBits(pReader, &nId, 32);
        BitReader_ReadBits(pReader, &bVal1, 8);
        BitReader_ReadBits(pReader, &nType, 8);
        if (!pReader->m_bOverflow)
        {
            ClientMsg4_HandleType5(nId, bVal1, nType);
        }
    }
    return true;
}

// @decomp va=0x14028d3c0 symbol=CClientState_ProcessMsg33 status=cleaned name=CClientState::vfunc_33 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessMsg33(void* /*self*/, void* pMsg)
{
    ClientState_HandleMsg33(pMsg);
    return true;
}

// @decomp va=0x14028d580 symbol=CClientState_ProcessTick status=cleaned name=CClientState::vfunc_29 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessTick(ClientStateObj_t* self, const ClientMsgBase_t* pMsg)
{
    s32 nTick = pMsg->m_nTick;
    ++self->m_nTickCount;
    self->m_nLastTick = nTick;
    return true;
}

// @decomp va=0x14028e5e0 symbol=CClientState_ProcessMsg15 status=cleaned name=CClientState::vfunc_15 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessMsg15(void* /*self*/, void* pMsg)
{
    ClientState_HandleMsg15(pMsg);
    return true;
}

// @decomp va=0x1402928a0 symbol=RenderPool_DispatchA status=cleaned name=RenderPool_DispatchA subsys=engine_core
extern "C" DECOMP_NOINLINE void RenderPool_DispatchA(RenderDispatchObj_t* self)
{
    RenderPool_ExecA(self, self->m_nValA, self->m_pPoolA);
}

// @decomp va=0x140293d70 symbol=RenderPool_DispatchB status=cleaned name=RenderPool_DispatchB subsys=engine_core
extern "C" DECOMP_NOINLINE void RenderPool_DispatchB(RenderDispatchObj_t* self)
{
    RenderPool_ExecB(self, self->m_nValB, self->m_pPoolB);
}

// @decomp va=0x140294920 symbol=Render_SwapFrameId status=cleaned name=Render_SwapFrameId subsys=engine_core
extern "C" DECOMP_NOINLINE void Render_SwapFrameId(s32 nNewId)
{
    g_nPrevFrameId = g_nCurFrameId;
    g_nCurFrameId = nNewId;
}

// @decomp va=0x140296b90 symbol=Sys_QueryMemoryStatus status=cleaned name=Sys_QueryMemoryStatus subsys=engine_core
extern "C" DECOMP_NOINLINE void Sys_QueryMemoryStatus()
{
    alignas(8) u8 memoryStatus[0x40];
    GlobalMemoryStatus(memoryStatus);
}

// @decomp va=0x1402aefd0 symbol=BikMaterial_SetParams status=cleaned name=BikMaterial_SetParams subsys=engine_core
extern "C" DECOMP_NOINLINE void BikMaterial_SetParams(BikMatSyncCS_t* self)
{
    if (!self->m_pBink)
        return;
    g_pfnBinkSetParam(self->m_pBink, 0x13, g_BikParamA);
    g_pfnBinkSetParam(self->m_pBink, 0x14, g_BikParamB);
    g_pfnBinkSetParam(self->m_pBink, 0x15, g_BikParamC);
}

// @decomp va=0x1402b08b0 symbol=CBik_Init status=cleaned name=CBik::vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_Init()
{
    void* p = g_pBikGlobalTarget;
    if (!p)
        p = g_BikDefaultObj;
    ++g_nBikInitCount;
    g_pBikGlobalTarget = p;
    return g_pBikSubSysA != nullptr && g_pBikSubSysB != nullptr;
}
