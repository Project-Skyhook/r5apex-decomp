#include "tier0/platform.h"

#include <cstdarg>

// ============================================================================
// Source Engine Network Message Dispatch, BitBuffer, & Server Helpers
// ============================================================================

extern "C" uint64* crt_local_stdio_printf_options();
extern "C" int crt_stdio_common_vsprintf(uint64 options, char* buf, size_t count, const char* fmt, void* locale, va_list args);
extern "C" void CClient_OnVoiceData(void* clientBase, int32 a, int32 b);
extern "C" void Net_Forward176(int32 a, void* b, int32 c);
extern "C" void Net_Forward195(int32 a, void* b, int32 c);
extern "C" void Net_Forward194(int32 a, void* b, uint8 c);
extern "C" void Net_WriteBytes(void* dst, const void* src, uint32 size);
extern "C" void Net_Forward170(void* a, int32 b, int32 c, float d);
extern "C" void CClient_TriggerUpdate(void* client);
extern "C" void CClient_Disconnect(void* client, int32 reason, const char* msg);
extern "C" bool BitVec_AnyBitsSet(const void* bits, uint32 numBits);
extern "C" bool Net_WriteString(void* buf, const char* str);
extern "C" int32 Net_Stricmp(const char* a, const char* b);

extern "C" void (__fastcall* g_pfnEnterCriticalSection)(void* cs);
extern "C" void (__fastcall* g_pfnLeaveCriticalSection)(void* cs);

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class INetMessageHandler
{
public:
    VPAD16(0)
    virtual bool Process80(void* msg) = 0;  // slot 16 = +0x80
    virtual bool Process88(void* msg) = 0;  // slot 17 = +0x88
    virtual void vp_18() = 0;
    virtual void vp_19() = 0;
    virtual bool ProcessA0(void* msg) = 0;  // slot 20 = +0xA0
    virtual bool ProcessA8(void* msg) = 0;  // slot 21 = +0xA8
    virtual bool ProcessB0(void* msg) = 0;  // slot 22 = +0xB0
    virtual bool ProcessB8(void* msg) = 0;  // slot 23 = +0xB8
    virtual bool ProcessC0(void* msg) = 0;  // slot 24 = +0xC0
    virtual bool ProcessC8(void* msg) = 0;  // slot 25 = +0xC8
    virtual bool ProcessD0(void* msg) = 0;  // slot 26 = +0xD0
    virtual bool ProcessD8(void* msg) = 0;  // slot 27 = +0xD8
    virtual bool ProcessE0(void* msg) = 0;  // slot 28 = +0xE0
    virtual void vp_29() = 0;
    virtual bool ProcessF0(void* msg) = 0;  // slot 30 = +0xF0
    virtual bool ProcessF8(void* msg) = 0;  // slot 31 = +0xF8
    virtual bool Process100(void* msg) = 0; // slot 32 = +0x100
    virtual bool Process108(void* msg) = 0; // slot 33 = +0x108
    virtual bool Process110(void* msg) = 0; // slot 34 = +0x110
    virtual bool Process118(void* msg) = 0; // slot 35 = +0x118
    virtual void vp_36() = 0;
    virtual bool Process128(void* msg) = 0; // slot 37 = +0x128
    virtual bool Process130(void* msg) = 0; // slot 38 = +0x130
    virtual bool Process138(void* msg) = 0; // slot 39 = +0x138
};

class IBuildModeService
{
public:
    VPAD16(0) VPAD4(1a) VPAD4(1b) VPAD4(1c)
    virtual void vp_28() = 0;
    virtual void vp_29() = 0;
    virtual void DispatchF0() = 0; // slot 30 = +0xF0
};

class ITileListTarget
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD16(8) VPAD16(9) VPAD16(10) VPAD16(11)
    VPAD16(12) VPAD16(13) VPAD16(14) VPAD4(15a)
    VPAD4(15b) VPAD4(15c)
    virtual void vp_252() = 0;
    virtual void vp_253() = 0;
    virtual void vp_254() = 0;
    virtual void vp_255() = 0;
    virtual void vp_256() = 0;
    virtual void vp_257() = 0;
    virtual int32 GetItemCount() = 0; // slot 258 = +0x810
};

class ITileViewPanelEx
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD16(8) VPAD16(9) VPAD16(10) VPAD16(11)
    VPAD16(12) VPAD16(13) VPAD16(14)
    virtual void vp_240() = 0; virtual void vp_241() = 0;
    virtual void vp_242() = 0; virtual void vp_243() = 0;
    virtual void vp_244() = 0; virtual void vp_245() = 0;
    virtual void vp_246() = 0;
    virtual bool IsWithinBounds(int32 x, int32 y) = 0; // slot 247 = +0x7B8

    uint8 m_pad08[0x284];
    int32 m_nTileW;       // +0x28C
    int32 m_nTileH;       // +0x290
    int32 m_nCols;        // +0x294
    int32 m_nMaxRow;      // +0x298
    int32 m_pad29C;
    int32 m_nScrollStart; // +0x2A0
    int32 m_nTotalItems;  // +0x2A4
};

class INetTexture
{
public:
    VPAD4(0a) VPAD4(0b) VPAD4(0c)
    virtual void vp_12() = 0; virtual void vp_13() = 0; virtual void vp_14() = 0;
    virtual void SetFlag78(int32 val) = 0; // slot 15 = +0x78
    VPAD4(1a) VPAD4(1b) VPAD4(1c)
    virtual void vp_28() = 0; virtual void vp_29() = 0;
    virtual void ReleaseF0() = 0; // slot 30 = +0xF0
};

class INetMaterialSystem
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD16(6)
    virtual void vp_112() = 0;
    virtual INetTexture* CreateRenderTarget(const char* name, int32 w, int32 h, int32 a, int32 b, int32 c) = 0; // slot 113 = +0x388
};

#undef VPAD16
#undef VPAD4

struct CNetMessageRaw
{
    uint8               m_pad00[0x18];
    INetMessageHandler* m_pHandler; // +0x18
};

struct CNetMessageKeyValuesRaw
{
    uint8               m_pad00[0x20];
    INetMessageHandler* m_pHandler; // +0x20
};

struct CNetMessageChallengeRaw
{
    uint8 m_pad00[0x20];
    uint8 m_Data[0x400]; // +0x20
};

struct CNetMessageStringCmdRaw
{
    uint8       m_pad00[0x20];
    const char* m_pszCommand; // +0x20
};

struct CClientVoiceMsg
{
    uint8 m_pad00[0x20];
    int32 m_nField20; // +0x20
    int32 m_nField24; // +0x24
};

struct NetServerClient
{
    uint8  m_pad00[0x16];
    char   m_szName[0x312];   // +0x16
    float  m_flRate;          // +0x328
    uint8  m_pad32C[0x4C];
    float  m_flField378;      // +0x378
    uint8  m_bField37C;       // +0x37C
    uint8  m_bField37D;       // +0x37D
    uint8  m_pad37E[0x0B];
    uint8  m_bField389;       // +0x389
    uint8  m_pad38A[0x16];
    void*  m_pNetChan;        // +0x3A0
    uint8  m_pad3A8[0x08];
    int32  m_nSignonState;    // +0x3B0
    uint8  m_pad3B4[0x1EC];
    uint8  m_bFakeClient;     // +0x5A0
    uint8  m_bNeedsUpdate;    // +0x5A1
    uint8  m_pad5A2[0x12];
    float  m_flField5B4;      // +0x5B4
    uint8  m_pad5B8[0x04];
    int32  m_nField5BC;       // +0x5BC
    uint8  m_pad5C0[0x56];
    uint8  m_PlayerData[0x49DFE]; // +0x616
    int32  m_nLastUpdateTick; // +0x4A414
    uint8  m_pad4A418[0xA8];
};
static_assert(sizeof(NetServerClient) == 0x4A4C0, "NetServerClient size");

struct NetServerRaw
{
    uint8           m_pad00[0x3BC];
    int32           m_nClientCount; // +0x3BC
    uint8           m_pad3C0[0x40];
    NetServerClient m_Clients[128]; // +0x400
};

#pragma pack(push, 4)
struct NetAdrBlock
{
    int32  m_nType;     // +0x00
    uint64 m_nAddrLo;   // +0x04
    uint64 m_nAddrHi;   // +0x0C
    uint16 m_nPort;     // +0x14
    uint8  m_pad16;     // +0x16
    uint8  m_nChannel;  // +0x17
};
#pragma pack(pop)
static_assert(sizeof(NetAdrBlock) == 0x18, "NetAdrBlock size");

struct NetChanAdrView
{
    uint8       m_pad00[0x1AB0];
    NetAdrBlock m_Adr; // +0x1AB0
};

struct NetAdrInitObj
{
    uint32 m_pad00;
    int32  m_nType;   // +0x04
    uint64 m_nLo;     // +0x08
    uint64 m_nHi;     // +0x10
    uint16 m_nPort;   // +0x18
    uint8  m_pad1A;   // +0x1A
    uint8  m_nFlag1B; // +0x1B
};

struct NetFieldDesc
{
    uint8 m_pad00[8];
    int32 m_nType; // +0x08
};

struct NetFieldEntry32
{
    NetFieldDesc* m_pDesc;   // +0x00
    size_t        m_nOffset; // +0x08
    uint64        m_pad10;
    uint64        m_pad18;
};
static_assert(sizeof(NetFieldEntry32) == 0x20, "NetFieldEntry32 size");

struct RenderTexturesPanelRaw
{
    uint8            m_pad00[0x2C0];
    ITileListTarget* m_pList; // +0x2C0
};

struct SplitScreenSlotRaw
{
    bool  m_bActive; // +0x00
    uint8 m_pad01[0x34A27];
};
static_assert(sizeof(SplitScreenSlotRaw) == 0x34A28, "SplitScreenSlotRaw size");

struct CSplitScreenRaw
{
    uint8              m_pad00[8];
    SplitScreenSlotRaw m_Slots[4]; // +0x08
};

struct NetConVarRaw
{
    uint8 m_pad00[0x6C];
    int32 m_nValue; // +0x6C
};

struct NetPairKey
{
    uint64 m_nHigh;
    int16  m_nLow;
};

struct NetPropContainer
{
    uint8 m_pad00[8];
    struct InnerA { uint8 pad[0x134]; int32 val; }* m_pFallback; // +0x08
    struct InnerB { uint8 pad[0x60]; int32 val; }*  m_pPrimary;  // +0x10
};

struct BitVecRow16
{
    uint8 m_Bits[16];
};
static_assert(sizeof(BitVecRow16) == 16, "BitVecRow16 size");

struct bf_write_raw
{
    uint32* m_pData;   // +0x00
    uint64  m_pad08;   // +0x08
    int32   m_iCurBit; // +0x10
};

struct NetPropHeader
{
    uint8  m_nMaskIdx; // +0x00
    uint8  m_nFnIdx;   // +0x01
    uint16 m_nDwords;  // +0x02
};
static_assert(sizeof(NetPropHeader) == 4, "NetPropHeader size");

struct NetPropStream
{
    uint32        m_nCount;     // +0x00
    NetPropHeader m_Entries[1]; // +0x04
};

struct NetPropCtxA
{
    uint8   m_pad00[0x20];
    uint32* m_pMaskTable; // +0x20
};

struct NetPropTargetA
{
    uint8  m_pad00[0x54];
    uint32 m_nActiveMask; // +0x54
};

struct NetPropCtxB
{
    NetPropCtxA* m_pMeta;       // +0x00
    uint8        m_pad08[0x18];
    uint32       m_nActiveMask; // +0x20
    uint8        m_pad24[0x22C];
    void (**m_ppHandlers)(NetPropCtxB*, const uint8*); // +0x250
};

struct NetSortItem
{
    uint8  m_pad00[8];
    int32  m_nGroup;   // +0x08
    char   m_szName[0x85]; // +0x0C
    uint8  m_bFlag91;  // +0x91
    uint8  m_bFlag92;  // +0x92
    uint8  m_pad93[5];
    int32  m_nPriority; // +0x98
    uint8  m_pad9C[0x0C];
    int64  m_nWeight;   // +0xA8
};

struct NetVec3
{
    float x, y, z;
};

// ============================================================================
// External Globals
// ============================================================================

extern "C" IBuildModeService* g_pBuildModeService;
extern "C" NetFieldEntry32 g_NetFieldTable[64];
extern "C" int32 g_nServerMaxClients;
extern "C" NetServerClient g_ServerClients[128];
extern "C" BitVecRow16 g_ServerPvsRows[128];
extern "C" uint8 g_bNetStateFlag;
extern "C" int32 g_nServerTickCount;
extern "C" void* g_pActiveUpdateClient;
extern "C" void* g_pPendingNetObj;
extern "C" uint8 g_bPendingNetDirty;
extern "C" int32 g_nMaxSplitScreenSlots;
extern "C" NetConVarRaw* g_pCvarTexListAll;
extern "C" int32 g_nTexListMode;
extern "C" void** g_NetSlotTable[65536];

class IServerStringTable
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0;
    virtual int32 AddString(bool bIsServer, const char* value, int32 length, const void* userdata) = 0; // +0x40
};

class IServerModelLoader
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0;
    virtual void* GetModelForName(const char* name) = 0; // +0x40
    virtual void OnPrecacheModel(const char* name) = 0;  // +0x48
};

class IServerStudioNotify
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0;
    virtual void OnModelLoaded(int32 idx, int32 flags) = 0; // +0x58
};

struct PrecacheModelEntry
{
    uint32 m_nFlags;  // +0x00
    uint32 m_pad04;   // +0x04
    void*  m_pModel;  // +0x08
};
static_assert(sizeof(PrecacheModelEntry) == 0x10, "PrecacheModelEntry size");

struct ServerPrecacheState
{
    uint8               m_pad00[0x2DA65D8];
    PrecacheModelEntry  m_Models[4096];     // +0x2DA65D8
    IServerStringTable* m_pModelTable;      // +0x2DB65D8
};

struct GlobalModelLoaderHolder
{
    IServerModelLoader* AsInterface() { return reinterpret_cast<IServerModelLoader*>(this); }
    void* vtable;
};

struct GlobalStudioNotifyHolder
{
    IServerStudioNotify* AsInterface() { return reinterpret_cast<IServerStudioNotify*>(this); }
    void* vtable;
};

extern "C" GlobalModelLoaderHolder g_ServerModelLoader;
extern "C" GlobalStudioNotifyHolder g_ServerStudioNotify;
extern "C" NetConVarRaw* g_pCvarTeamCheck;
extern "C" uint8 g_bTeamVisibilityDirty;

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x14034f550 symbol=Net_vsprintf status=cleaned name=vsprintf subsys=network
extern "C" DECOMP_NOINLINE int Net_vsprintf(char* buf, const char* fmt, va_list args)
{
    int res = crt_stdio_common_vsprintf(*crt_local_stdio_printf_options() | 1, buf, (size_t)-1, fmt, NULL, args);
    return res < 0 ? -1 : res;
}

// @decomp va=0x140306440 symbol=CClient_vfunc_17 status=cleaned name=CClient::vfunc_17 subsys=network
extern "C" DECOMP_NOINLINE void CClient_vfunc_17(uint8* self, const CClientVoiceMsg* msg)
{
    CClient_OnVoiceData(self - 8, msg->m_nField20, msg->m_nField24);
}

// @decomp va=0x140315cb0 symbol=CVEngineServer_vfunc_176 status=cleaned name=CVEngineServer::vfunc_176 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_176(void* self, int32 a, void* b, int32 c)
{
    Net_Forward176(a, b, c);
}

// @decomp va=0x140316030 symbol=CVEngineServer_vfunc_195 status=cleaned name=CVEngineServer::vfunc_195 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_195(void* self, int32 a, void* b, int32 c)
{
    Net_Forward195(a, b, c);
}

// @decomp va=0x1402bab50 symbol=CLC_AntiCheat_vfunc_3 status=cleaned name=CLC_AntiCheat::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool CLC_AntiCheat_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->ProcessA0(self);
}

// @decomp va=0x1402babf0 symbol=CLC_AntiCheatChallenge_vfunc_3 status=cleaned name=CLC_AntiCheatChallenge::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool CLC_AntiCheatChallenge_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->ProcessA8(self);
}

// @decomp va=0x1402baf80 symbol=CLC_ClientTick_vfunc_3 status=cleaned name=CLC_ClientTick::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool CLC_ClientTick_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->Process88(self);
}

// @decomp va=0x1402d06d0 symbol=SVC_ServerTick_vfunc_3 status=cleaned name=SVC_ServerTick::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_ServerTick_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->ProcessC0(self);
}

// @decomp va=0x1402d09d0 symbol=SVC_DatatableChecksum_vfunc_3 status=cleaned name=SVC_DatatableChecksum::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_DatatableChecksum_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->Process138(self);
}

// @decomp va=0x1402d0a80 symbol=SVC_AntiCheat_vfunc_3 status=cleaned name=SVC_AntiCheat::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_AntiCheat_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->Process128(self);
}

// @decomp va=0x1402d0ac0 symbol=SVC_AntiCheatChallenge_vfunc_3 status=cleaned name=SVC_AntiCheatChallenge::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_AntiCheatChallenge_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->Process130(self);
}

// @decomp va=0x1402d0b30 symbol=SVC_PersistenceDefFile_vfunc_3 status=cleaned name=SVC_PersistenceDefFile::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_PersistenceDefFile_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->ProcessD0(self);
}

// @decomp va=0x1402d0be0 symbol=SVC_UseCachedPersistenceDefFile_vfunc_3 status=cleaned name=SVC_UseCachedPersistenceDefFile::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_UseCachedPersistenceDefFile_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->ProcessC8(self);
}

// @decomp va=0x1402d0c20 symbol=SVC_PersistenceBaseline_vfunc_3 status=cleaned name=SVC_PersistenceBaseline::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_PersistenceBaseline_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->ProcessD8(self);
}

// @decomp va=0x1402d0cd0 symbol=SVC_PersistenceUpdateVar_vfunc_3 status=cleaned name=SVC_PersistenceUpdateVar::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_PersistenceUpdateVar_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->ProcessE0(self);
}

// @decomp va=0x1402d0dc0 symbol=SVC_DLCNotifyOwnership_vfunc_3 status=cleaned name=SVC_DLCNotifyOwnership::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_DLCNotifyOwnership_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->ProcessF0(self);
}

// @decomp va=0x1402d0e90 symbol=SVC_MatchmakingETAs_vfunc_3 status=cleaned name=SVC_MatchmakingETAs::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_MatchmakingETAs_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->ProcessF8(self);
}

// @decomp va=0x1402d0ed0 symbol=SVC_MatchmakingStatus_vfunc_3 status=cleaned name=SVC_MatchmakingStatus::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_MatchmakingStatus_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->Process100(self);
}

// @decomp va=0x1402d0f10 symbol=SVC_MTXUserInfo_vfunc_3 status=cleaned name=SVC_MTXUserInfo::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_MTXUserInfo_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->Process108(self);
}

// @decomp va=0x1402d10d0 symbol=SVC_FixAngle_vfunc_3 status=cleaned name=SVC_FixAngle::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_FixAngle_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->Process80(self);
}

// @decomp va=0x1402d1320 symbol=SVC_Menu_vfunc_3 status=cleaned name=SVC_Menu::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_Menu_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->ProcessB0(self);
}

// @decomp va=0x1402d1570 symbol=BuildModeDialog_vfunc_322 status=cleaned name=vgui::BuildModeDialog::vfunc_322 subsys=network
extern "C" DECOMP_NOINLINE void BuildModeDialog_vfunc_322(void* self)
{
    g_pBuildModeService->DispatchF0();
}

// @decomp va=0x140316010 symbol=CVEngineServer_vfunc_194 status=cleaned name=CVEngineServer::vfunc_194 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_194(void* self, int32 a, void* b, uint8 c)
{
    Net_Forward194(a, b, c);
}

// @decomp va=0x140350df0 symbol=CLC_CmdKeyValues_vfunc_3 status=cleaned name=CLC_CmdKeyValues::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool CLC_CmdKeyValues_vfunc_3(CNetMessageKeyValuesRaw* self)
{
    return self->m_pHandler->Process80(self);
}

// @decomp va=0x140350e30 symbol=SVC_CmdKeyValues_vfunc_3 status=cleaned name=SVC_CmdKeyValues::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_CmdKeyValues_vfunc_3(CNetMessageKeyValuesRaw* self)
{
    return self->m_pHandler->ProcessB8(self);
}

// @decomp va=0x140350e60 symbol=SVC_PlaylistChange_vfunc_3 status=cleaned name=SVC_PlaylistChange::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_PlaylistChange_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->Process110(self);
}

// @decomp va=0x140350eb0 symbol=SVC_SetTeam_vfunc_3 status=cleaned name=SVC_SetTeam::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE bool SVC_SetTeam_vfunc_3(CNetMessageRaw* self)
{
    return self->m_pHandler->Process118(self);
}

// @decomp va=0x140315d30 symbol=CVEngineServer_vfunc_186 status=cleaned name=CVEngineServer::vfunc_186 subsys=network
extern "C" DECOMP_NOINLINE int32 CVEngineServer_vfunc_186(void* self, int32 unused, size_t fieldIdx)
{
    return g_NetFieldTable[fieldIdx].m_pDesc->m_nType;
}

// @decomp va=0x140353d90 symbol=CLC_AntiCheatChallenge_vfunc_5 status=cleaned name=CLC_AntiCheatChallenge::vfunc_5 subsys=network
extern "C" DECOMP_NOINLINE void CLC_AntiCheatChallenge_vfunc_5(const CNetMessageChallengeRaw* self, void* buf)
{
    Net_WriteBytes(buf, self->m_Data, 0x400);
}

// @decomp va=0x140315980 symbol=CVEngineServer_vfunc_170 status=cleaned name=CVEngineServer::vfunc_170 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_170(void* self, void* a, int32 b, int32 c, float d)
{
    Net_Forward170(a, b, c, d);
}

// @decomp va=0x1403162c0 symbol=CVEngineServer_vfunc_199 status=cleaned name=CVEngineServer::vfunc_199 subsys=network
extern "C" DECOMP_NOINLINE float CVEngineServer_vfunc_199(void* self, int32 idx)
{
    return g_ServerClients[idx].m_flRate;
}

// @decomp va=0x1403183d0 symbol=Net_DotProduct2D status=cleaned name=sub_1403183d0 subsys=network
extern "C" DECOMP_NOINLINE float Net_DotProduct2D(const float* a, const float* b)
{
    return a[0] * b[0] + a[1] * b[1];
}

// @decomp va=0x140314e60 symbol=CVEngineServer_vfunc_49 status=cleaned name=CVEngineServer::vfunc_49 subsys=network
extern "C" DECOMP_NOINLINE const char* CVEngineServer_vfunc_49(void* self, int32 edict)
{
    return g_ServerClients[edict - 1].m_szName;
}

// @decomp va=0x1402c94d0 symbol=CRenderTexturesListViewPanel_vfunc_243 status=cleaned name=CRenderTexturesListViewPanel::vfunc_243 subsys=network
extern "C" DECOMP_NOINLINE int32 CRenderTexturesListViewPanel_vfunc_243(const RenderTexturesPanelRaw* self)
{
    if (self->m_pList)
        return self->m_pList->GetItemCount();
    return 0;
}

// @decomp va=0x140315c90 symbol=CVEngineServer_vfunc_212 status=cleaned name=CVEngineServer::vfunc_212 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_212(void* self, int32 idx)
{
    CClient_TriggerUpdate(&g_ServerClients[idx]);
}

// @decomp va=0x140308800 symbol=CClient_vfunc_2 status=cleaned name=CClient::vfunc_2 subsys=network
extern "C" DECOMP_NOINLINE void CClient_vfunc_2(void* self, const char* reason, bool bSilent)
{
    CClient_Disconnect(self, (int32)bSilent + 1, reason ? reason : "Connection closing");
}

// @decomp va=0x140314f80 symbol=CVEngineServer_vfunc_67 status=cleaned name=CVEngineServer::vfunc_67 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_67(void* self, int32 edict, uint8 val)
{
    g_ServerClients[edict - 1].m_bField389 = val;
}

// @decomp va=0x140315000 symbol=CVEngineServer_vfunc_56 status=cleaned name=CVEngineServer::vfunc_56 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_56(void* self, int32 edict, uint8 val)
{
    g_ServerClients[edict - 1].m_bField37D = val;
}

// @decomp va=0x140314eb0 symbol=CVEngineServer_vfunc_51 status=cleaned name=CVEngineServer::vfunc_51 subsys=network
extern "C" DECOMP_NOINLINE float CVEngineServer_vfunc_51(void* self, int32 edict)
{
    return g_ServerClients[edict - 1].m_flField5B4;
}

// @decomp va=0x140314fc0 symbol=CVEngineServer_vfunc_54 status=cleaned name=CVEngineServer::vfunc_54 subsys=network
extern "C" DECOMP_NOINLINE float CVEngineServer_vfunc_54(void* self, int32 edict)
{
    return g_ServerClients[edict - 1].m_flField378;
}

// @decomp va=0x140315230 symbol=CVEngineServer_vfunc_119 status=cleaned name=CVEngineServer::vfunc_119 subsys=network
extern "C" DECOMP_NOINLINE bool CVEngineServer_vfunc_119(void* self, int16 rowIdx)
{
    return BitVec_AnyBitsSet(&g_ServerPvsRows[rowIdx], 0x80);
}

// @decomp va=0x14032e3a0 symbol=Net_SetStateFlag status=cleaned name=sub_14032e3a0 subsys=network
extern "C" DECOMP_NOINLINE int32 Net_SetStateFlag(void* a, const uint8* data, void* c, int32 mode)
{
    if (mode == 0)
        g_bNetStateFlag = data[1];
    else
        g_bNetStateFlag = 0;
    return 0;
}

// @decomp va=0x140315800 symbol=CVEngineServer_vfunc_86 status=cleaned name=CVEngineServer::vfunc_86 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_86(void* self)
{
    if (g_pPendingNetObj)
    {
        g_pPendingNetObj = NULL;
        g_bPendingNetDirty = 1;
    }
}

// @decomp va=0x140353de0 symbol=NET_StringCmd_vfunc_5 status=cleaned name=NET_StringCmd::vfunc_5 subsys=network
extern "C" DECOMP_NOINLINE bool NET_StringCmd_vfunc_5(const CNetMessageStringCmdRaw* self, void* buf)
{
    return Net_WriteString(buf, self->m_pszCommand ? self->m_pszCommand : " NET_StringCmd NULL");
}

// @decomp va=0x14033dd60 symbol=Net_GetObjectProp status=cleaned name=sub_14033dd60 subsys=network
extern "C" DECOMP_NOINLINE int32 Net_GetObjectProp(const NetPropContainer* self)
{
    if (!self->m_pPrimary)
    {
        if (self->m_pFallback)
            return self->m_pFallback->val;
        return 0;
    }
    return self->m_pPrimary->val;
}

// @decomp va=0x1402cb510 symbol=CTextureListPanel_vfunc_307 status=cleaned name=CTextureListPanel::vfunc_307 subsys=network
extern "C" DECOMP_NOINLINE bool CTextureListPanel_vfunc_307(void* self)
{
    if (g_pCvarTexListAll->m_nValue)
        return true;
    return (uint32)(g_nTexListMode - 1) <= 1u;
}

// @decomp va=0x1402f50e0 symbol=NetTable_LookupSlot status=cleaned name=sub_1402f50e0 subsys=network
extern "C" DECOMP_NOINLINE void* NetTable_LookupSlot(uint16 idx)
{
    if (idx >= 0x20)
    {
        void** entry = g_NetSlotTable[idx];
        if (!entry)
            return NULL;
        return *entry;
    }
    return NULL;
}

// ============================================================================
// Server Model Precache Helpers
// ============================================================================

// @decomp va=0x140313840 symbol=CBaseServer_SetPrecacheModel status=cleaned name=sub_140313840 subsys=network
extern "C" DECOMP_NOINLINE void CBaseServer_SetPrecacheModel(ServerPrecacheState* self, const char* name, void* model)
{
    int32 idx = self->m_pModelTable->AddString(true, name, -1, NULL);
    PrecacheModelEntry* entry = &self->m_Models[idx];
    entry->m_pModel = model;
    entry->m_nFlags = (entry->m_nFlags & ~6u) | 1u;
    if (model)
        entry->m_nFlags &= 7u;
    g_ServerModelLoader.AsInterface()->OnPrecacheModel(name);
}
