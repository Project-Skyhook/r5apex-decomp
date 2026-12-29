// Source Engine networksystem: CVEngineServer, CClient, CNetChan, Origin, persistence, and VGUI panel operations.
#include "tier0/platform.h"

#include <cstring>
#include <intrin.h>

// ============================================================================
// Source Network Channel, Server Engine & Persistence Operations
// ============================================================================

struct ServerClientSlot
{
    uint8  m_pad00[0x14];
    int16  m_nEntityIdx14;    // +0x14
    uint8  m_pad16[0x32E];
    int32  m_nSlotIds344[3];  // +0x344
    uint8  m_pad350[0x18];
    void*  m_pServer368;      // +0x368
    uint8  m_pad370[0x21];
    uint8  m_bFlag391;        // +0x391
    uint8  m_pad392[0x16];
    int32  m_nSignon3A8;      // +0x3A8
    uint32 m_pad3AC;
    int32  m_nSignonState3B0; // +0x3B0
    uint8  m_pad3B4[0x1EC];
    uint8  m_bFlag5A0;        // +0x5A0
    uint8  m_pad5A1[0x17];
    int32  m_nState5B8;       // +0x5B8
    uint8  m_pad5BC[0x4A4C0 - 0x5BC];
};
static_assert(sizeof(ServerClientSlot) == 0x4A4C0, "ServerClientSlot size");

struct ServerGlobalState
{
    uint8  m_pad00[0x3B8];
    int32  m_nServerCount3B8; // +0x3B8
    int32  m_nClients3BC;     // +0x3BC
};

struct ConVarRef
{
    uint8       m_pad00[0x58];
    const char* m_pszString58; // +0x58
    uint8       m_pad60[0x0C];
    int32       m_nValue6C;    // +0x6C
};

struct CmdArgsBuf
{
    int32       m_nPad00;
    int32       m_nArgc04;     // +0x04
    uint8       m_pad08[0x410];
    const char* m_pArgv418[4]; // +0x418
};

struct ModelMeshHolder
{
    uint8  m_pad00[0x08];
    uint8* m_pModel08;  // +0x08
    void*  m_pCache10;  // +0x10
};

struct SquirrelVmNet
{
    uint8  m_pad00[0x58];
    uint8* m_pUser58;   // +0x58
    uint8* m_pShared60; // +0x60
};

struct KeyValuesMsgHolder
{
    void* m_pVtable; // +0x00
    uint8 m_pad08[0x10];
    void* m_pKV18;   // +0x18
};

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class IServerGameDLL
{
public:
    VPAD4(0) VPAD4(1) VPAD4(2) VPAD4(3)
    VPAD4(4) VPAD4(5) VPAD4(6)
    virtual void v28() = 0;
    virtual void OnClientStateE8(uint16 entIdx, int32 state) = 0; // slot 29 = +0xE8
};

class IModelCache130
{
public:
    VPAD4(0) VPAD4(1) VPAD4(2) VPAD4(3)
    VPAD4(4) VPAD4(5) VPAD4(6) VPAD4(7)
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0;
    virtual void* LoadModel130(void* mdl, uint16 flags) = 0; // slot 38 = +0x130
};

class IKVMemFree10
{
public:
    virtual void v0() = 0; virtual void v1() = 0;
    virtual void Free10(void* p) = 0; // +0x10
};

class ISchemeFont18
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual int32 GetFont18(const char* name, bool bProportional) = 0; // +0x18
};

class IModelLookup40
{
public:
    VPAD4(0) VPAD4(1)
    virtual void* FindOrLoad40(const char* name) = 0; // slot 8 = +0x40
};

class IScrollBarPanel
{
public:
    VPAD16(0) VPAD16(1)
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
    virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0;
    virtual bool IsVisible138() = 0; // slot 39 = +0x138
    VPAD16(2b) VPAD16(3) VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD16(8) VPAD16(9) VPAD16(10) VPAD16(11) VPAD16(12) VPAD16(13)
    VPAD4(14a) VPAD4(14b)
    virtual void v232() = 0; virtual void v233() = 0; virtual void v234() = 0;
    virtual void v235() = 0; virtual void v236() = 0; virtual void v237() = 0; virtual void v238() = 0;
    virtual void SetValue778(int32 val) = 0; // slot 239 = +0x778
    virtual int32 GetValue780() = 0;         // slot 240 = +0x780
};

#undef VPAD16
#undef VPAD4

struct NetQueueCmd40
{
    void (*m_pfn)(void*, void*, int32, uint8); // +0x00
    uint8 m_aData08[0x0C]; // +0x08
    uint8 m_aData14[0x0C]; // +0x14
    int32 m_nArg20;        // +0x20
    uint8 m_nArg24;        // +0x24
};

struct NetQueueCmd88
{
    void (*m_pfn)(void*, void*, void*, int32, uint8); // +0x00
    uint8 m_aData08[0x30]; // +0x08
    uint8 m_aData38[0x0C]; // +0x38
    uint8 m_aData44[0x0C]; // +0x44
    int32 m_nArg50;        // +0x50
    uint8 m_nArg54;        // +0x54
};

struct NetCmdStreamRaw
{
    uint8  m_pad00[0x08];
    uint8* m_pBuf08;  // +0x08
    uint32 m_pad10;
    uint32 m_nRead14; // +0x14
};

struct NetSocketOpenRaw
{
    uint8  m_pad00[0x0C];
    uint16 m_uPort0C; // +0x0C
    uint8  m_pad0E[0x32];
    int32  m_nSock40; // +0x40
    int32  m_nErr44;  // +0x44
};

struct CTextureListPanelRaw
{
    uint8 m_pad00[0x3B4];
    int32 m_hFont3B4; // +0x3B4
};

struct JobWaitSlot
{
    uint64 m_uVal;      // +0x00
    uint8  m_pad08[0x38];
};
static_assert(sizeof(JobWaitSlot) == 0x40, "JobWaitSlot size");

struct PrngState3
{
    uint8  m_pad00[0x0C];
    uint32 m_s0; // +0x0C
    uint32 m_s1; // +0x10
    uint32 m_s2; // +0x14
};

struct PrngHolder3
{
    uint8       m_pad00[0x18];
    PrngState3* m_pState18; // +0x18
};

struct CClientSignonMsg
{
    uint8 m_pad00[0x20];
    int32 m_nState20; // +0x20
    int32 m_nCount24; // +0x24
};

struct ClientModelEntry16
{
    uint32 m_nFlags; // +0x00
    uint32 m_pad04;
    void*  m_pModel; // +0x08
};
static_assert(sizeof(ClientModelEntry16) == 0x10, "ClientModelEntry16 size");

struct ClientModelTableRaw
{
    uint8              m_pad00[0x24A18];
    ClientModelEntry16 m_Entries[256]; // +0x24A18
};

struct TreeNode64
{
    uint8  m_pad00[0x30];
    uint16 m_uChild0_30; // +0x30
    uint16 m_uChild1_32; // +0x32
    uint16 m_uWeight34;  // +0x34
    uint8  m_pad36[0x0A];
};
static_assert(sizeof(TreeNode64) == 0x40, "TreeNode64 size");

struct TileViewPanelScroll
{
    uint8            m_pad00[0x2A8];
    IScrollBarPanel* m_pScroll2A8; // +0x2A8
};

struct NetListNode48
{
    uint8          m_pad00[0x48];
    NetListNode48* m_pNext48; // +0x48
};

struct NetListHead08
{
    uint8          m_pad00[0x08];
    NetListNode48* m_pHead08; // +0x08
};

struct NetSubRef2Raw
{
    uint8  m_pad00[0x08];
    uint64 m_nOffset08; // +0x08
};

struct NetSubCtx2
{
    const char* m_pStr00;  // +0x00
    const char* m_pEmpty08;// +0x08
    uint32      m_nVal10;  // +0x10
    uint32      m_nVal14;  // +0x14
    uint8       m_bFlag18; // +0x18
    uint8       m_bFlag19; // +0x19
};

struct LumpCheckRaw
{
    const char* m_pszPath00; // +0x00
    const char* m_pszFile08; // +0x08
    const char* m_pszType10; // +0x10
};

struct NetMsgV5Helper
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0;
    virtual bool WriteToBuffer28(void* buf) = 0; // +0x28
    virtual void v6() = 0; virtual void v7() = 0;
    virtual int32 GetType40() = 0;   // +0x40
    virtual const char* GetName48() = 0; // +0x48
};

struct BitBufOutRaw
{
    uint8 m_pad00[0x14];
    bool  m_bOverflow14; // +0x14
};

struct CLC_ClaimPickupRaw
{
    uint8  m_pad00[0x20];
    uint32 m_nVal20; // +0x20
    uint32 m_nVal24; // +0x24
    int32  m_nVal28; // +0x28
    int32  m_nVal2C; // +0x2C
};

struct SVC_PersistDefWriteRaw
{
    uint8  m_pad00[0x20];
    uint64 m_uVer20;  // +0x20
    void*  m_pData28; // +0x28
    uint64 m_nLen30;  // +0x30
};

struct NetVecInit48Raw
{
    uint64 m_u00;   // +0x00
    uint32 m_n08;   // +0x08
    uint32 m_pad0C;
    uint64 m_u10;   // +0x10
    uint64 m_u18;   // +0x18
    uint64 m_u20;   // +0x20
    int32  m_n28;   // +0x28
    uint8  m_pad2C[6];
    uint8  m_b32;   // +0x32
    uint8  m_pad33;
    int32  m_n34;   // +0x34
    uint64 m_u38;   // +0x38
    uint64 m_u40;   // +0x40
};

struct DemoSlot80
{
    uint8 m_pad00[0x2C];
    int32 m_nId2C; // +0x2C
    uint8 m_pad30[0x20];
};
static_assert(sizeof(DemoSlot80) == 0x50, "DemoSlot80 size");

struct ChatUserRoleRaw
{
    int32 m_nValid00;    // +0x00
    uint8 m_pad04[0x498];
    char  m_szRole49C[32]; // +0x49C
};

extern "C" ServerGlobalState g_ServerState;
extern "C" ServerClientSlot g_ServerClients[128];
extern "C" IServerGameDLL* g_pServerGameDLL;
extern "C" void* g_NetMsgKV_Vtable;
extern "C" void* g_NetMsgBase_Vtable;
extern "C" uint8 g_KVAllocGlobal[64];
extern "C" void* g_pOriginSession;
extern "C" int32 g_nOriginLastErr;
extern "C" ConVarRef* g_pOriginDebugCvar;
extern "C" uint8 g_bChatroomFlag;
extern "C" uint32 g_nChatroomCvarFlags;
extern "C" ConVarRef* g_pChatroomCvar;
extern "C" IModelCache130* g_pModelCache130;

extern "C" int32 (*g_pfnOpenNetSocket)(uint32 af, uint16 port, void* arg, uint32 flags, uint16 type);
extern "C" uint64 g_WaitJobHandle;
extern "C" JobWaitSlot g_WaitJobSlots[4096];
extern "C" uint8 g_ModelLookupObj[64];
extern "C" uint8 g_NetListSRWLock[8];
extern "C" const char g_szNetEmpty[1];
extern "C" int32 g_nNetWorkerRunning;
extern "C" ConVarRef* g_pVoiceSendCvar;
extern "C" int32 g_nVoiceHostMode;
extern "C" uint8 g_bVoiceMuted;
extern "C" int32 g_nVoicePacketsSent;
extern "C" ChatUserRoleRaw* g_pChatUserRole;
extern "C" DemoSlot80 g_DemoSlots[32];
extern "C" ConVarRef* g_pDemoBitCvar;
extern "C" uint32 g_nDemoActiveMask;

extern "C" void* crt_memset(void* dst, int val, size_t n);
extern "C" const char* CClient_GetUserSetting(ServerClientSlot* cl, const char* key);
extern "C" int32 crt_atoi(const char* s);
extern "C" void CClient_NotifyState(ServerClientSlot* cl, uint64 state);
extern "C" void Prop_EncodeFloat(void* encoder, float val, void* out);
extern "C" void Origin_ClearEntitlements();
extern "C" void Origin_ResetState();
extern "C" void Origin_SyncUser();
extern "C" void Origin_EntitlementCallback();
extern "C" int32 OriginQueryEntitlements(void* session, int32 a, int32 b, int32 c,
    void* p0, void* p1, void* p2, const char* group, void* cb, void* ctx, int32 timeout, void* p3);
extern "C" void Net_LogError(const char* fmt, const char* fn, int32 err);
extern "C" void Matchmaking_UpdateChatroomState();
extern "C" void Net_ChatroomDispatch(const char* str);
extern "C" void Net_CmdActionA(int32 a, int32 b);
extern "C" void Net_CmdActionB(int32 a, int32 b);
extern "C" void* ModelMesh_BindCache(ModelMeshHolder* self, void* data);
extern "C" bool Net_CheckSquirrelFlag(void* obj);
extern "C" void sq_pushbool(SquirrelVmNet* vm, bool val);
extern "C" void sq_throw_err(void* errObj, SquirrelVmNet* vm);
extern "C" void KeyValues_Destroy(void* kv);
extern "C" void Frame_ApplySchemeSettings(void* self, void* scheme);
extern "C" void JT_WaitForJobAndOnlyHelpWithJobTypes(uint64 job, int32 a, int64 mask);
extern "C" uint32 crt_strtoul(const char* s, char** endptr, int32 base);
extern "C" void CClient_Reconnect(void* cl);
extern "C" bool CClient_SetSignonState(void* cl, int32 state);
extern "C" void NetSub_RunHelper2(void* ctx);
extern "C" int32 crt_strcmp(const char* a, const char* b);
extern "C" const char* crt_strstr(const char* haystack, const char* needle);
extern "C" uint32 Lump_ParseHexExt(const char* path);
extern "C" bool Lump_CheckIndex(uint32 idx);
extern "C" bool NetWorker_PollA();
extern "C" int32 NetWorker_PollB();
extern "C" void bf_write_UBitLong(void* buf, uint32 val, int32 bits);
extern "C" void bf_write_SBitLong(void* buf, int32 val, int32 bits);
extern "C" void bf_write_Bits(void* buf, const void* data, int64 bits);
extern "C" void NetVec_InitInner(void* vec);
extern "C" void NetVec_GrowInner(void* vec, int32 cur, int32 add);
extern "C" int32 Voice_ReadMicData(void* dst, int32 maxBytes);
extern "C" void Voice_TransmitPacket(void* unused, void* data, int32 len, float scale);
extern "C" int32 Demo_FindSlotIdx(int32 id, int32 b, int32 id2);

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) void Sleep(uint32 ms);
extern "C" __declspec(dllimport) void GetSystemTimeAsFileTime(uint64* pFt);
extern "C" __declspec(dllimport) int32 FileTimeToLocalFileTime(const uint64* pUtc, uint64* pLocal);

// ============================================================================
// Server Engine, Network Property & Channel Helpers
// ============================================================================

// @decomp va=0x140315b40 symbol=CVEngineServer_AddClientSlotId status=cleaned name=CVEngineServer::AddClientSlotId subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_AddClientSlotId(void* self, int16 entIdx, int32 val)
{
    if ((uint16)(entIdx - 1) >= 0x80)
        return;
    ServerClientSlot* cl = &g_ServerClients[entIdx - 1];
    if (!cl)
        return;
    for (int32 i = 0; i < 3; ++i)
    {
        if (cl->m_nSlotIds344[i] == 0)
        {
            cl->m_nSlotIds344[i] = val;
            return;
        }
    }
}

// @decomp va=0x140315840 symbol=CVEngineServer_IsClientMatchSearching status=cleaned name=CVEngineServer::IsClientMatchSearching subsys=network
extern "C" DECOMP_NOINLINE bool CVEngineServer_IsClientMatchSearching(void* self, int32 slot)
{
    ServerClientSlot* cl = &g_ServerClients[slot];
    if (!cl || cl->m_nSignonState3B0 < 2 || cl->m_bFlag5A0 != 0 || cl->m_bFlag391 != 0)
        return false;
    const char* val = CClient_GetUserSetting(cl, "match_searching");
    return crt_atoi(val) > 0;
}

// @decomp va=0x1403140c0 symbol=CVEngineServer_ToggleClientState status=cleaned name=CVEngineServer::ToggleClientState subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_ToggleClientState(void* self, int32 entIdx)
{
    if (entIdx < 1 || entIdx > g_ServerState.m_nClients3BC)
        return;
    ServerClientSlot* cl = &g_ServerClients[entIdx - 1];
    uint64 newState = (cl->m_nState5B8 == 2) ? 3 : 2;
    g_pServerGameDLL->OnClientStateE8((uint16)cl->m_nEntityIdx14, (int32)newState);
    CClient_NotifyState(cl, newState);
    cl->m_nState5B8 = (int32)newState;
}

#pragma float_control(precise, on)
// @decomp va=0x140339120 symbol=NetProp_EncodeVec4 status=cleaned name=NetProp::EncodeVec4 subsys=network
extern "C" DECOMP_NOINLINE void NetProp_EncodeVec4(
    void* unused, const float* vec, void* encoder, void* out, void* unused5, int32* pIsZero)
{
    int32 isZero = (vec[0] == 0.0f && vec[1] == 0.0f && vec[2] == 0.0f && vec[3] == 0.0f) ? 1 : 0;
    *pIsZero = isZero;
    Prop_EncodeFloat(encoder, vec[0], out);
    Prop_EncodeFloat(encoder, vec[1], out);
    Prop_EncodeFloat(encoder, vec[2], out);
    Prop_EncodeFloat(encoder, vec[3], out);
}
#pragma float_control(precise, off)

// @decomp va=0x14032c870 symbol=Origin_RefreshEntitlements status=cleaned name=Origin_RefreshEntitlements subsys=network
extern "C" DECOMP_NOINLINE void Origin_RefreshEntitlements()
{
    if (!g_pOriginSession)
    {
        Origin_ClearEntitlements();
        return;
    }
    Origin_ResetState();
    Origin_SyncUser();
    int32 err = OriginQueryEntitlements(
        g_pOriginSession, 0, 0, 0, nullptr, nullptr, nullptr,
        "Titanfall3PC", reinterpret_cast<void*>(&Origin_EntitlementCallback), nullptr, 10000, nullptr);
    if (err != 0)
    {
        g_nOriginLastErr = err;
        if (g_pOriginDebugCvar->m_nValue6C != 0)
            Net_LogError("s_origin.errorLevel.%s.%d:1|c\n", "OriginQueryEntitlements", err);
    }
}

// @decomp va=0x1402c2920 symbol=Net_UpdateChatroomAndDispatch status=cleaned name=Net_UpdateChatroomAndDispatch subsys=network
extern "C" DECOMP_NOINLINE void Net_UpdateChatroomAndDispatch()
{
    Matchmaking_UpdateChatroomState();
    if (!g_bChatroomFlag)
        return;
    const char* s;
    if ((g_nChatroomCvarFlags & 0x1000) != 0)
        s = "FCVAR_NEVER_AS_STRING";
    else
        s = g_pChatroomCvar->m_pszString58 ? g_pChatroomCvar->m_pszString58 : "";
    Net_ChatroomDispatch(s);
}

// @decomp va=0x1403271d0 symbol=Net_ConCmdHandlerA status=cleaned name=Net_ConCmdHandlerA subsys=network
extern "C" DECOMP_NOINLINE void Net_ConCmdHandlerA(CmdArgsBuf* args)
{
    if (args->m_nArgc04 < 2)
        return;
    int32 a = crt_atoi(args->m_pArgv418[0]);
    const char* s2 = "";
    if (args->m_nArgc04 > 2)
        s2 = args->m_pArgv418[1];
    int32 b = crt_atoi(s2);
    if (a != 0)
        Net_CmdActionA(a, b);
}

// @decomp va=0x1403274e0 symbol=Net_ConCmdHandlerB status=cleaned name=Net_ConCmdHandlerB subsys=network
extern "C" DECOMP_NOINLINE void Net_ConCmdHandlerB(CmdArgsBuf* args)
{
    if (args->m_nArgc04 < 2)
        return;
    int32 a = crt_atoi(args->m_pArgv418[0]);
    const char* s2 = "";
    if (args->m_nArgc04 > 2)
        s2 = args->m_pArgv418[1];
    int32 b = crt_atoi(s2);
    if (a != 0)
        Net_CmdActionB(a, b);
}

// @decomp va=0x14033d9c0 symbol=ModelMesh_EnsureCached status=cleaned name=ModelMesh_EnsureCached subsys=network
extern "C" DECOMP_NOINLINE bool ModelMesh_EnsureCached(ModelMeshHolder* self)
{
    uint8* mdl = self->m_pModel08;
    if (*reinterpret_cast<int32*>(mdl + 0x158) == 0 || self->m_pCache10 != nullptr)
        return true;
    void* data = g_pModelCache130->LoadModel130(mdl, *reinterpret_cast<uint16*>(mdl + 0x160));
    return ModelMesh_BindCache(self, data) != nullptr;
}

// @decomp va=0x1403173d0 symbol=SQ_NetCheckFlag status=cleaned name=SQ_NetCheckFlag subsys=network
extern "C" DECOMP_NOINLINE int32 SQ_NetCheckFlag(SquirrelVmNet* vm)
{
    void* inner = *reinterpret_cast<void**>(vm->m_pUser58 + 0x18);
    bool res = Net_CheckSquirrelFlag(reinterpret_cast<uint8*>(inner) + 0x40);
    sq_pushbool(vm, res);
    uint8* shared = vm->m_pShared60;
    if (*reinterpret_cast<int32*>(shared + 0x4438) == 0)
        return 1;
    sq_throw_err(*reinterpret_cast<void**>(shared + 0x4428), vm);
    return -1;
}

// @decomp va=0x1403024e0 symbol=BitSet_SetAllBits status=cleaned name=BitSet_SetAllBits subsys=network
extern "C" DECOMP_NOINLINE void BitSet_SetAllBits(uint64* words, uint32 numBits)
{
    uint32 lastWord = ((numBits + 63) >> 6) - 1;
    crt_memset(words, 0xFF, (size_t)lastWord * 8);
    words[lastWord] = (~0ULL) >> ((-(int32)numBits) & 63);
}

// @decomp va=0x1403532c0 symbol=NetMsgKV_Dtor status=cleaned name=NetMsgKV_Dtor subsys=network
extern "C" DECOMP_NOINLINE void NetMsgKV_Dtor(KeyValuesMsgHolder* self)
{
    void* kv = self->m_pKV18;
    self->m_pVtable = &g_NetMsgKV_Vtable;
    if (kv)
    {
        KeyValues_Destroy(kv);
        reinterpret_cast<IKVMemFree10*>(g_KVAllocGlobal)->Free10(kv);
    }
    self->m_pKV18 = nullptr;
    self->m_pVtable = &g_NetMsgBase_Vtable;
}

// ============================================================================
// Network Worker, Asset Filter & Timezone Helpers
// ============================================================================

// @decomp va=0x1402cb4d0 symbol=CTextureListPanel_ApplySchemeSettings status=cleaned name=CTextureListPanel::ApplySchemeSettings subsys=network
extern "C" DECOMP_NOINLINE void CTextureListPanel_ApplySchemeSettings(CTextureListPanelRaw* self, ISchemeFont18* scheme)
{
    Frame_ApplySchemeSettings(self, scheme);
    self->m_hFont3B4 = scheme->GetFont18("DefaultVerySmall", false);
}

#pragma float_control(precise, off)

// @decomp va=0x140340b70 symbol=Lump_ShouldIncludeAsset status=cleaned name=Lump_ShouldIncludeAsset subsys=network
extern "C" DECOMP_NOINLINE bool Lump_ShouldIncludeAsset(const LumpCheckRaw* asset)
{
    if (crt_strcmp(asset->m_pszType10, "bsp_lump") == 0)
    {
        if (crt_strstr(asset->m_pszPath00, "depot/") != nullptr)
            return false;
        return Lump_CheckIndex(Lump_ParseHexExt(asset->m_pszFile08));
    }
    return true;
}

// @decomp va=0x14034c650 symbol=NetWorker_ThreadLoop status=cleaned name=NetWorker_ThreadLoop subsys=network
extern "C" DECOMP_NOINLINE uint32 NetWorker_ThreadLoop()
{
    if (g_nNetWorkerRunning == 0)
    {
        g_nNetWorkerRunning = 1;
        do
        {
            bool a = NetWorker_PollA();
            int32 b = NetWorker_PollB();
            uint32 delay = 16;
            if (a || b != 0)
                delay = 1;
            Sleep(delay);
        } while (g_nNetWorkerRunning != 0);
    }
    return 0;
}

// ============================================================================
// ClientState, Server Engine, BitBuffer & Panel Network Helpers
// ============================================================================

extern "C" void ClientClock_UpdateTick(void* clock, int32 tick);
extern "C" void* ModelData_FetchExternal33DAC0(void* self, int32 idx);
extern "C" void Metric_ClassifyUrl(
    void* self, void* arg2, void* url, const void* arg4,
    const char* method, void* arg6, void* hdr, uint32 zero8,
    void* zero9, void* bodyPtr, uint32 bodyLen, uint32 flag12,
    void* cb13, void* zero14, void* zero15, uint32 opt16,
    uint32 pad17, uint32 opt18);
extern "C" uint64 NetHash_Aligned(const void* p);
extern "C" uint64 NetHash_Unaligned(const void* p);
extern "C" void Engine_Error(const char* msg);
extern "C" void Party_LeaveParty(void* party, int32 reason);
extern "C" void Net_DispatchMode2BF720(void* obj);
extern "C" void* VGui_GetPanelRegistry();
extern "C" void* VGui_LookupPanelClass(void* reg, const char* name);
extern "C" void NetCallback_Register(void* target, void* a, void* b, void* c, void* fn);
extern "C" void NetCallback_DefaultHandler();
extern "C" void* CreateInterfaceInternal(const char* name, int32* ret);
extern "C" void SVC_ServerTick_ReadFields(void* buf, void* dst);
extern "C" void OriginShowInviteUISync(void* user, int32 a, int32 b, int32 c);
extern "C" void RenderTexEditor_Refresh(void* self, int32 a, int32 b);
extern "C" void Origin_QueryUserById(const char** pId, int32 count);
extern "C" void* OriginGetDefaultUser();
extern "C" void OriginAcceptInviteSync(void* user, uint64 inviteId, uint32 timeoutMs);

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class INetMsgHandlerE8
{
public:
    VPAD16(0) VPAD4(1a) VPAD4(1b) VPAD4(1c)
    virtual void v28() = 0;
    virtual bool ProcessPersistSavedE8(void* msg) = 0; // slot 29 = +0xE8
};

class IEngineFlag80
{
public:
    VPAD16(0)
    virtual void SetFlag80(bool val) = 0; // slot 16 = +0x80
};

class IServerEngine88
{
public:
    VPAD16(0)
    virtual void v16() = 0;
    virtual bool IsDedicated88(void* a, int32 zero) = 0; // slot 17 = +0x88
};

class IRenderTexEd838
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD16(8) VPAD16(9) VPAD16(10) VPAD16(11)
    VPAD16(12) VPAD16(13) VPAD16(14) VPAD16(15)
    VPAD4(16a)
    virtual void v260() = 0; virtual void v261() = 0; virtual void v262() = 0;
    virtual void ResetView838() = 0; // slot 263 = +0x838
};

class IClientHandler50
{
public:
    VPAD4(0) VPAD4(1)
    virtual void v8() = 0; virtual void v9() = 0;
    virtual void OnClientEvent50(uint16 slot, void* data, void* cl) = 0; // slot 10 = +0x50
};

class IPanelReset240
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void PostReset28() = 0; // slot 5 = +0x28
    virtual void v6() = 0; virtual void v7() = 0;
    VPAD4(0c) VPAD4(0d)
    VPAD16(1) VPAD16(2) VPAD16(3) VPAD4(4a) VPAD4(4b)
    virtual void ClearState240(int32 a, int32 b) = 0; // slot 72 = +0x240
};

#undef VPAD16
#undef VPAD4

struct CClientStateTickRaw
{
    uint8 m_pad00[0x50];
    struct TickTarget
    {
        uint8  m_pad00[0x1A4];
        uint32 m_nVal1A4;  // +0x1A4
        float  m_flVal1A8; // +0x1A8
        uint8  m_bVal1AC;  // +0x1AC
    }* m_pTarget50;        // +0x50
    uint8 m_pad58[0x30];
    int32 m_nSignonState88;// +0x88
    uint8 m_pad8C[0x18];
    uint8 m_ClockA4[0x250];// +0xA4
    float m_flServerTime2F4;// +0x2F4
    float m_flPrevTime2F8;  // +0x2F8
};

struct SVC_ServerTickMsgRaw
{
    uint8  m_pad00[0x24];
    int32  m_nTick24;   // +0x24
    uint32 m_nVal28;    // +0x28
    float  m_flVal2C;   // +0x2C
    uint8  m_pad30;
    uint8  m_bVal31;    // +0x31
};

struct NetMsgQueueSlot88
{
    uint64 m_u00;
    void*  m_pOwner08; // +0x08
    uint8  m_pad10[0x78];
};
static_assert(sizeof(NetMsgQueueSlot88) == 0x88, "NetMsgQueueSlot88 size");

struct NetMsgQueueRaw
{
    NetMsgQueueSlot88* m_pSlots00; // +0x00
    int32              m_nCount08; // +0x08
    uint8              m_pad0C[0x4A4];
    uint32             m_nVal4B0;  // +0x4B0
    uint32             m_pad4B4;
    void*              m_pCb4B8;   // +0x4B8
    uint64             m_u4C0;     // +0x4C0
    uint64             m_u4C8;     // +0x4C8
    uint64             m_u4D0;     // +0x4D0
    uint64             m_u4D8;     // +0x4D8
    uint64             m_u4E0;     // +0x4E0
    uint64             m_u4E8;     // +0x4E8
    uint64             m_u4F0;     // +0x4F0
    int32              m_nIdx4F8;  // +0x4F8
    uint32             m_pad4FC;
    uint8              m_nFlags500;// +0x500
    uint8              m_pad501[7];
    uint64             m_u508;     // +0x508
};

struct NetChanPacket84
{
    uint32 m_nType00; // +0x00
    uint32 m_nBits04; // +0x04
    uint8  m_pad08[0x20];
    uint32 m_nVal28;  // +0x28
    int32  m_nVal2C;  // +0x2C
    uint8  m_pad30[0x10];
    void*  m_pData40; // +0x40
    uint32 m_nLen48;  // +0x48
    uint8  m_pad4C[0x08];
    uint8  m_bFlag54; // +0x54
    uint8  m_pad55[3];
    uint32 m_nVal58;  // +0x58
    uint8  m_pad5C[0x1C];
    uint32 m_nVal78;  // +0x78
    uint32 m_pad7C;
    int32  m_nVal80;  // +0x80
};

struct ModelDataEntry20
{
    uint32 m_aData[5];
};
static_assert(sizeof(ModelDataEntry20) == 20, "ModelDataEntry20 size");

struct ModelDataHdr138
{
    uint8 m_pad00[0x138];
    int32 m_nEntryOffset138; // +0x138
};

struct ModelDataMapItem8
{
    int32 m_nExtFlag00; // +0x00
    int32 m_nIndex04;   // +0x04
};

struct ModelDataMapHolder
{
    uint8              m_pad00[0x48];
    ModelDataMapItem8* m_pItems48; // +0x48
};

struct ModelDataOwnerRaw
{
    uint8               m_pad00[0x08];
    ModelDataHdr138*    m_pHdr08; // +0x08
    ModelDataMapHolder* m_pMap10; // +0x10
};

struct BitWriteFastRaw
{
    uint32* m_pData00;   // +0x00
    uint8   m_pad08[0x08];
    int32   m_iCurBit10; // +0x10
};

struct MetricBodyRaw
{
    void*  m_pBuf00; // +0x00
    uint8  m_pad08[0x18];
    uint32 m_nLen20; // +0x20
};

struct PersistNotifyMsgRaw
{
    uint8             m_pad00[0x18];
    INetMsgHandlerE8* m_pHandler18; // +0x18
};

struct NetModeObj418
{
    uint32 m_pad00;
    int32  m_nMode04; // +0x04
    uint8  m_pad08[0x410];
    void*  m_pTarget418; // +0x418
};

struct ServerClientSlotRaw
{
    uint8 m_pad00[0x4A4C0];
};
static_assert(sizeof(ServerClientSlotRaw) == 0x4A4C0, "ServerClientSlotRaw size");

struct NetAddrInitRaw
{
    uint32 m_pad00;
    uint32 m_nType04; // +0x04
    uint64 m_u08;     // +0x08
    uint64 m_u10;     // +0x10
    uint16 m_u18;     // +0x18
    uint8  m_pad1A;
    uint8  m_b1B;     // +0x1B
};

struct NetSortKey10
{
    uint64 m_uKey00; // +0x00
    int16  m_nSub08; // +0x08
};

struct CClientSignonInitRaw
{
    uint8  m_pad00[0x0C];
    uint16 m_uSlot0C; // +0x0C
    uint8  m_pad0E[0x593];
    bool   m_bFlag5A1; // +0x5A1
    uint8  m_pad5A2[0x49E72];
    int32  m_nTick4A414; // +0x4A414
};

struct SplitScreenSlotRaw
{
    uint8 m_pad00[0x08];
    bool  m_bActive08;
    uint8 m_pad09[0x34A1F];
};
static_assert(sizeof(SplitScreenSlotRaw) == 0x34A28, "SplitScreenSlotRaw size");

struct SVC_ServerTickReadRaw
{
    uint8 m_pad00[0x20];
    uint8 m_Fields20[0x20]; // +0x20
};

struct BitReadFlag08
{
    uint8 m_pad00[0x08];
    uint8 m_bOverflow08; // +0x08
};

struct ClientEventMsg18
{
    uint8 m_pad00[0x18];
    void* m_pData18; // +0x18
};

struct ClientTimeStateRaw
{
    uint8 m_pad00[0xB0];
    float m_flCurTimeB0; // +0xB0
    uint8 m_padB4[0x90];
    int32 m_nTick144;    // +0x144
    uint8 m_pad148[0x18B70];
    uint8 m_bUseTick18CB8; // +0x18CB8
};

extern "C" float g_flNetTickInterval;
extern "C" float g_flClientLastTickInterval;
extern "C" uint32 g_aWriteBitMasks[32][33];
extern "C" void* g_aNetHashTable[32];
extern "C" int32 g_nServerMaxClients;
extern "C" uint8 g_bPartyActive;
extern "C" uint8 g_PartyGlobalObj[64];
extern "C" uint8 g_aServerClientFlags68[0x4A4C0 * 4];
extern "C" uint8 g_aServerClientFlags55[0x4A4C0 * 4];
extern "C" int32 g_nServerTickCounter;
extern "C" void* g_pActiveSignonClient;
extern "C" int32 g_nMaxSplitScreenSlots;
extern "C" bool  g_bServerEngineFlag133;
extern "C" IEngineFlag80* g_pServerEngineFlagObj;
extern "C" int32 g_nOriginInviteState;
extern "C" bool  g_bVoiceAdminFlag;
extern "C" int32 g_nHostNetMode;
extern "C" bool  g_bHostNetOverride;
extern "C" bool  g_bHostNetDirty;
extern "C" IServerEngine88* g_pServerEngineVtbl;
extern "C" IClientHandler50* g_pClientEventHandler;
struct ServerDedCvar6C
{
    uint8 m_pad00[0x6C];
    int32 m_nValue6C;
};

extern "C" ServerDedCvar6C* g_pServerDedicatedCvar;
extern "C" const char* g_pszServerMapName;
extern "C" IEngineFlag80* g_pTexListFlagObj;
extern "C" int32 g_nTexListMode;
extern "C" bool  g_bGlobalUseTickTime;
extern "C" int32 g_nGlobalCurTick;
extern "C" float g_flGlobalCurTime;

// @decomp va=0x140350580 symbol=NetMsgQueue_Init status=cleaned name=NetMsgQueue_Init subsys=network
extern "C" DECOMP_NOINLINE void NetMsgQueue_Init(NetMsgQueueRaw* self, NetMsgQueueSlot88* slots, int32 count, void* cb)
{
    self->m_nFlags500 &= 0xFC;
    self->m_pCb4B8 = cb;
    self->m_u508 = 0;
    self->m_pSlots00 = slots;
    self->m_nCount08 = count;
    self->m_u4C0 = 0;
    self->m_nVal4B0 = 0;
    self->m_nIdx4F8 = -1;
    for (int32 i = 0; i < count; ++i)
        slots[i].m_pOwner08 = self;
    self->m_u4D0 = 0;
    self->m_u4C8 = 0;
    self->m_u4D8 = 0;
    self->m_u4E8 = 0;
    self->m_u4E0 = 0;
    self->m_u4F0 = 0;
}

// @decomp va=0x1403500f0 symbol=NetChanPacket_Init status=cleaned name=NetChanPacket_Init subsys=network
extern "C" DECOMP_NOINLINE NetChanPacket84* NetChanPacket_Init(
    NetChanPacket84* self, void* data, uint32 arg3, uint32 len, uint32 arg5, void* unused6, uint8 flag7)
{
    crt_memset(self, 0, 0x80);
    self->m_pData40 = data;
    self->m_nBits04 = len * 8;
    self->m_nVal58 = arg5;
    self->m_bFlag54 = flag7;
    self->m_nVal78 = arg3;
    self->m_nLen48 = len;
    self->m_nVal28 = 1;
    self->m_nVal2C = -1;
    self->m_nVal80 = -1;
    self->m_nType00 = 9;
    return self;
}

// @decomp va=0x14033dd80 symbol=ModelData_ResolveEntry status=cleaned name=ModelData_ResolveEntry subsys=network
extern "C" DECOMP_NOINLINE ModelDataEntry20* ModelData_ResolveEntry(ModelDataOwnerRaw* self, int32 idx)
{
    if (!self->m_pMap10)
    {
        uint8* base = reinterpret_cast<uint8*>(self->m_pHdr08) + self->m_pHdr08->m_nEntryOffset138;
        return reinterpret_cast<ModelDataEntry20*>(base) + idx;
    }
    const intptr_t offset = (intptr_t)idx * 8;
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(self->m_pMap10->m_pItems48), 0, &address);
    const auto* items = reinterpret_cast<const ModelDataMapItem8*>(address);
    const ModelDataMapItem8& item = *reinterpret_cast<const ModelDataMapItem8*>(reinterpret_cast<const u8*>(items) + offset);
    if (item.m_nExtFlag00 == 0)
    {
        uint8* base = reinterpret_cast<uint8*>(self->m_pHdr08) + self->m_pHdr08->m_nEntryOffset138;
        return reinterpret_cast<ModelDataEntry20*>(base) + item.m_nIndex04;
    }
    ModelDataHdr138* extHdr = reinterpret_cast<ModelDataHdr138*>(ModelData_FetchExternal33DAC0(self, item.m_nExtFlag00));
    int32 mappedIdx = reinterpret_cast<const ModelDataMapItem8*>(reinterpret_cast<const u8*>(self->m_pMap10->m_pItems48) + offset)->m_nIndex04;
    uint8* base = reinterpret_cast<uint8*>(extHdr) + extHdr->m_nEntryOffset138;
    return reinterpret_cast<ModelDataEntry20*>(base) + mappedIdx;
}

// @decomp va=0x1402d0d80 symbol=SVC_PersistenceNotifySaved_Process status=cleaned name=SVC_PersistenceNotifySaved::Process subsys=network
extern "C" DECOMP_NOINLINE bool SVC_PersistenceNotifySaved_Process(PersistNotifyMsgRaw* self)
{
    return self->m_pHandler18->ProcessPersistSavedE8(self);
}

// @decomp va=0x140308870 symbol=CClient_UpdateTickInterval status=cleaned name=CClient::UpdateTickInterval subsys=network
extern "C" DECOMP_NOINLINE void CClient_UpdateTickInterval()
{
    g_flClientLastTickInterval = g_flNetTickInterval;
}

// @decomp va=0x1402baf40 symbol=Net_ReportFatalError status=cleaned name=Net_ReportFatalError subsys=network
extern "C" DECOMP_NOINLINE bool Net_ReportFatalError(void* a, void* b, const char* msg)
{
    Engine_Error(msg);
    return true;
}

// @decomp va=0x1403328b0 symbol=Party_LeaveIfActive status=cleaned name=Party_LeaveIfActive subsys=network
extern "C" DECOMP_NOINLINE void Party_LeaveIfActive()
{
    if (g_bPartyActive)
        Party_LeaveParty(g_PartyGlobalObj, 0);
}

// @decomp va=0x1402bf800 symbol=Net_DispatchMode2 status=cleaned name=Net_DispatchMode2 subsys=network
extern "C" DECOMP_NOINLINE void Net_DispatchMode2(const NetModeObj418* self)
{
    Net_DispatchMode2BF720((self->m_nMode04 == 2) ? self->m_pTarget418 : nullptr);
}

// @decomp va=0x1402c34e0 symbol=TileViewPanelEx_GetPanelClass status=cleaned name=vgui::TileViewPanelEx::GetPanelClass subsys=network
extern "C" DECOMP_NOINLINE void* TileViewPanelEx_GetPanelClass()
{
    return VGui_LookupPanelClass(VGui_GetPanelRegistry(), "TileViewPanelEx");
}

// @decomp va=0x1402c5380 symbol=CVmtTextEntry_GetPanelClass status=cleaned name=CVmtTextEntry::GetPanelClass subsys=network
extern "C" DECOMP_NOINLINE void* CVmtTextEntry_GetPanelClass()
{
    return VGui_LookupPanelClass(VGui_GetPanelRegistry(), "CVmtTextEntry");
}

// @decomp va=0x1402c5820 symbol=CRenderTextureEditor_GetPanelClass status=cleaned name=CRenderTextureEditor::GetPanelClass subsys=network
extern "C" DECOMP_NOINLINE void* CRenderTextureEditor_GetPanelClass()
{
    return VGui_LookupPanelClass(VGui_GetPanelRegistry(), "CRenderTextureEditor");
}

// @decomp va=0x1402c8e80 symbol=CRenderTexturesListViewPanel_GetPanelClass status=cleaned name=CRenderTexturesListViewPanel::GetPanelClass subsys=network
extern "C" DECOMP_NOINLINE void* CRenderTexturesListViewPanel_GetPanelClass()
{
    return VGui_LookupPanelClass(VGui_GetPanelRegistry(), "CRenderTexturesListViewPanel");
}

// @decomp va=0x1402ca470 symbol=CTextureListPanel_GetPanelClass status=cleaned name=CTextureListPanel::GetPanelClass subsys=network
extern "C" DECOMP_NOINLINE void* CTextureListPanel_GetPanelClass()
{
    return VGui_LookupPanelClass(VGui_GetPanelRegistry(), "CTextureListPanel");
}

// @decomp va=0x1402ff090 symbol=NetCallback_BindDefault status=cleaned name=NetCallback_BindDefault subsys=network
extern "C" DECOMP_NOINLINE void NetCallback_BindDefault(uint8* self, void* a, void* b, void* c)
{
    NetCallback_Register(self + 0x10, a, b, c, reinterpret_cast<void*>(&NetCallback_DefaultHandler));
}

// @decomp va=0x140340800 symbol=Net_AcquireLauncherAPI status=cleaned name=Net_AcquireLauncherAPI subsys=network
extern "C" DECOMP_NOINLINE void Net_AcquireLauncherAPI(void** outIface)
{
    *outIface = CreateInterfaceInternal("VENGINE_LAUNCHER_API_VERSION004", nullptr);
}

// @decomp va=0x14032fa90 symbol=Origin_ShowInviteUI status=cleaned name=Origin_ShowInviteUI subsys=network
extern "C" DECOMP_NOINLINE int32 Origin_ShowInviteUI(void* user)
{
    OriginShowInviteUISync(user, 0, 0, 0);
    g_nOriginInviteState = 1;
    return 0;
}

// @decomp va=0x1402c58e0 symbol=CRenderTextureEditor_ResetView status=cleaned name=CRenderTextureEditor::ResetView subsys=network
extern "C" DECOMP_NOINLINE void CRenderTextureEditor_ResetView(IRenderTexEd838* self)
{
    self->ResetView838();
    RenderTexEditor_Refresh(self, 0, 0);
}

// @decomp va=0x140314ed0 symbol=CVEngineServer_HasActiveMapName status=cleaned name=CVEngineServer::HasActiveMapName subsys=network
extern "C" DECOMP_NOINLINE bool CVEngineServer_HasActiveMapName()
{
    return g_pServerDedicatedCvar->m_nValue6C != 0 && g_pszServerMapName != nullptr && *g_pszServerMapName != '\0';
}

// @decomp va=0x140330c60 symbol=Origin_QueryDefaultTestId status=cleaned name=Origin_QueryDefaultTestId subsys=network
extern "C" DECOMP_NOINLINE void Origin_QueryDefaultTestId()
{
    const char* id = "1000256180110";
    Origin_QueryUserById(&id, 1);
}

// @decomp va=0x1402ccf90 symbol=CTextureListPanel_OnClose status=cleaned name=CTextureListPanel::OnClose subsys=network
extern "C" DECOMP_NOINLINE void CTextureListPanel_OnClose()
{
    g_pTexListFlagObj->SetFlag80(false);
    g_nTexListMode = 3;
}

// @decomp va=0x1402c3ed0 symbol=Panel_ClearAndPostReset status=cleaned name=Panel_ClearAndPostReset subsys=network
extern "C" DECOMP_NOINLINE void Panel_ClearAndPostReset(IPanelReset240* self)
{
    self->ClearState240(0, 0);
    self->PostReset28();
}

#pragma float_control(precise, on)
// @decomp va=0x1402d9c40 symbol=Client_GetGlobalTickTime status=cleaned name=Client_GetGlobalTickTime subsys=network
extern "C" DECOMP_NOINLINE float Client_GetGlobalTickTime()
{
    if (g_bGlobalUseTickTime)
        return (float)g_nGlobalCurTick * g_flNetTickInterval;
    return g_flGlobalCurTime;
}

// @decomp va=0x1402d9c70 symbol=Client_GetInstanceTickTime status=cleaned name=Client_GetInstanceTickTime subsys=network
extern "C" DECOMP_NOINLINE float Client_GetInstanceTickTime(const ClientTimeStateRaw* self)
{
    if (self->m_bUseTick18CB8)
        return (float)self->m_nTick144 * g_flNetTickInterval;
    return self->m_flCurTimeB0;
}
#pragma float_control(precise, off)
