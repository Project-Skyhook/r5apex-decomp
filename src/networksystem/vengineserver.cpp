#include "tier0/platform.h"

#include <intrin.h>

// ============================================================================
// Source Engine CVEngineServer, CClient, & Network Utility Helpers
// ============================================================================

extern "C" void CClient_Disconnect(void* client, int reason, const char* msg);
extern "C" bool SV_CheckBroadcastReady(bool flag, int count);
extern "C" void CClient_Kick(void* client, int64 arg);
extern "C" const char* CClient_GetUserInfoValue(void* client, const char* key);
extern "C" void SV_LogWarning(const char* msg);

extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);

// ============================================================================
// Interfaces & Structures
// ============================================================================

struct NetChanFlowChannel
{
    uint8 m_pad00[0x1F4];
    float m_flLatency;    // +0x1F4
    float m_flPad1F8;     // +0x1F8
    float m_flAvgLatency; // +0x1FC
    float m_flTotal;      // +0x200
    float m_flLoss;       // +0x204
    uint8 m_pad208[0x10];
    uint64 m_nSamples;
    uint8 m_pad220[0xA28];
};
static_assert(sizeof(NetChanFlowChannel) == 0xC48, "NetChanFlowChannel size");

struct ServerClient
{
    uint8               m_pad00[0x16];
    bool                m_bConnected;         // +0x16
    uint8               m_pad17[0xFF];
    char                m_szName[0x100];      // +0x116
    char                m_szNetworkID[0x100]; // +0x216
    uint8               m_pad316[2];
    int32               m_nClientTickA;       // +0x318
    bool                m_bFakeClient;        // +0x31C
    uint8               m_pad31D[0x1B];
    int32               m_nStatA;             // +0x338
    int32               m_nStatB;             // +0x33C
    int32               m_nStatC;             // +0x340
    int32               m_PendingSlots[3];    // +0x344
    int32               m_nStatD;             // +0x350
    uint8               m_pad354[4];
    int32               m_nClientData;        // +0x358
    uint8               m_pad35C[0x24];
    int32               m_nTeamNum;           // +0x380
    int32               m_nClassNum;          // +0x384
    uint8               m_pad388[0x10];
    int32               m_nUserID;            // +0x398
    uint8               m_pad39C[4];
    NetChanFlowChannel* m_pFlowChannels;      // +0x3A0
    uint8               m_pad3A8[8];
    int32               m_nSignonState;       // +0x3B0
    uint8               m_pad3B4[0x68];
    char                m_szClanTag[0x186];   // +0x41C
    bool                m_bVoiceActive;       // +0x5A2
    uint8               m_pad5A3[0x19];
    int32               m_nPersistState;      // +0x5BC
    uint8               m_pad5C0[0x56];
    uint8               m_PersistData[0x18006]; // +0x616
    char                m_szUserData[0x30100];  // +0x1861C
    uint32              m_TransmitBits[0x6A2];  // +0x4871C
    uint8               m_pad4A1A4[0x274];
    float               m_flClientTickB;        // +0x4A418
    int32               m_nPad4A41C;            // +0x4A41C
    uint16              m_nClientToken;         // +0x4A420
    uint8               m_pad4A422[0x86];
    int32               m_nTokenChangeCount;    // +0x4A4A8
    uint8               m_pad4A4AC[0x14];
};
static_assert(sizeof(ServerClient) == 0x4A4C0, "ServerClient size");

struct ServerGlobalState
{
    uint8        m_pad00[0x3BC];
    int32        m_nMaxClients;        // +0x3BC
    int32        m_nTotalClientSlots;  // +0x3C0
    uint8        m_pad3C4[0x3C];
    ServerClient m_Clients[128];       // +0x400
    uint8        m_pad2526400[0x7E1200];
    uint16       m_EdictFlags[0x8000]; // +0x2D07600
    uint16       m_EdictSerial[0x8000]; // +0x2D17600
};

struct ConVarStringData
{
    uint8       m_pad00[0x58];
    const char* m_pszString; // +0x58
};

struct ConVarSlot
{
    int32             m_nFlags;  // +0x00
    uint8             m_pad04[0x0C];
    ConVarStringData* m_pParent; // +0x10
};

struct ConVarIntVal
{
    uint8 m_pad00[0x6C];
    int32 m_nValue; // +0x6C
};

class ISplitScreenSubObj
{
public:
    virtual void v0() = 0;
    virtual void OnAction() = 0; // +0x08
};

class ISplitScreenMgr
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0;
    virtual int GetActiveSplitScreenPlayerSlot() = 0; // +0x28
};

class ISplitScreenResettable
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0;
    virtual void Finalize() = 0; // +0x28
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0;
    virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0;
    virtual void v39() = 0; virtual void v40() = 0; virtual void v41() = 0;
    virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0;
    virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0;
    virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0;
    virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0;
    virtual void v63() = 0; virtual void v64() = 0; virtual void v65() = 0;
    virtual void v66() = 0; virtual void v67() = 0; virtual void v68() = 0;
    virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void ClearSlot(int a, int b) = 0; // +0x240
};

struct SplitScreenMgrRaw
{
    ISplitScreenMgr* AsInterface() { return reinterpret_cast<ISplitScreenMgr*>(this); }
    void* vtable;
    uint8 m_pad08[0x18760];
};

struct NetHashTable
{
    bool    m_bInitialized; // +0x00
    uint8   m_pad01[7];
    uint32  m_nCount;       // +0x08
    int32   m_nPad0C;       // +0x0C
    int32   m_nPad10;       // +0x10
    uint32  m_nSeq;         // +0x14
    int32*  m_pKeys;        // +0x18
    uint8*  m_pBuckets;     // +0x20
    uint8   m_pad28[0x108718];
    uint8*  m_pValues;      // +0x108740
};

class IClientItemObj
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void OnRelease() = 0; // +0xB0
};

class IClientItemMgr
{
public:
    virtual void v0() = 0;
    virtual IClientItemObj* GetItem(int idx) = 0; // +0x08
    virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0;
    virtual int GetCount() = 0; // +0x50
};

class IClientLockable
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0;
    virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0;
    virtual void v39() = 0; virtual void v40() = 0; virtual void v41() = 0;
    virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0;
    virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0;
    virtual void v51() = 0; virtual void v52() = 0;
    virtual void Lock() = 0;   // +0x1A8
    virtual void Unlock() = 0; // +0x1B0
};

struct PersistenceVarDesc
{
    uint64 m_nByteOffset;
    uint8  m_pad08[0x18];
};
static_assert(sizeof(PersistenceVarDesc) == 0x20, "PersistenceVarDesc size");

class IDemoPlayerCheck
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0;
    virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0;
    virtual bool IsPlayingBack() = 0; // +0x128
};

struct GlobalDemoPlayer
{
    IDemoPlayerCheck* AsInterface() { return reinterpret_cast<IDemoPlayerCheck*>(this); }
    void* vtable;
};

struct ClientTimeState
{
    uint8 m_pad00[0x160];
    bool  m_bPaused;         // +0x160
    uint8 m_pad161[0x18B67];
    float m_flLastFrameTime; // +0x18CC8
};

class IResourceHandle
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void Detach(int id) = 0; // +0x78
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0;
    virtual void v19() = 0; virtual void v20() = 0; virtual void v21() = 0;
    virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0;
    virtual void Release() = 0; // +0xF0
};

struct LockedResourceSlot
{
    IResourceHandle* m_pHandle; // +0x00
    uint8            m_pad08[0x0C];
    long             m_nSpinLock; // +0x14
};

struct DetachContext
{
    uint8 m_pad00[0x250];
    int32 m_nId; // +0x250
};

struct BvhTriNode
{
    uint8  m_pad00[0x30];
    uint16 m_nChild0; // +0x30
    uint16 m_nChild1; // +0x32
    uint16 m_nLeaf;   // +0x34
    uint8  m_pad36[0x0A];
};
static_assert(sizeof(BvhTriNode) == 0x40, "BvhTriNode size");

class IScrollBarPanel
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0;
    virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0;
    virtual bool IsVisible() = 0; // +0x138
    // ...pad up to +0x778 (index 239) and +0x780 (index 240)
};

struct IScrollBarRaw
{
    void** vtable;
};

struct TileViewPanelEx
{
    uint8          m_pad00[0x28C];
    int32          m_nTileWidth;   // +0x28C
    int32          m_nTileHeight;  // +0x290
    int32          m_nColumns;     // +0x294
    uint8          m_pad298[8];
    int32          m_nFirstItem;   // +0x2A0
    int32          m_nEndItem;     // +0x2A4
    IScrollBarRaw* m_pScrollBar;   // +0x2A8
};

struct NetListNode
{
    uint8        m_pad00[0x48];
    NetListNode* m_pNext; // +0x48
};

struct NetListHead
{
    void*        m_pad00;
    NetListNode* m_pHead; // +0x08
};

struct EntityNode
{
    uint8       m_pad00[0x10];
    EntityNode* m_pNext; // +0x10
};

class IServerEntityList
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual EntityNode* GetFirstEntity() = 0; // +0x60
    virtual bool UseFlatArray() = 0;          // +0x68
};

class IEdictNotifier
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void OnEdictFreed() = 0; // +0x10
};

// ============================================================================
// External Globals
// ============================================================================

extern "C" ServerGlobalState g_ServerState;
extern "C" ServerClient g_ServerClients_16073B200[128];
extern "C" ConVarSlot g_CvarClientStateStr;
extern "C" ConVarIntVal* g_pCvarSvBroadcast;
extern "C" bool g_bSvFlagA;
extern "C" bool g_bSvFlagB;
extern "C" bool g_bSvFlagC;
extern "C" int32 g_nSvBroadcastCount;
extern "C" SplitScreenMgrRaw g_SplitScreenMgr;
extern "C" IClientItemMgr* g_pClientItemMgr;
extern "C" IClientLockable* g_pClientLockable;
extern "C" PersistenceVarDesc g_PersistenceVars[1024];
extern "C" bool g_bSvSessionActive;
extern "C" int32 g_nSvSessionState;
extern "C" uint64 g_pSvSessionPtrA;
extern "C" uint8 g_bSvSessionFlag;
extern "C" int32 g_nSvSessionCount;
extern "C" uint64 g_pSvSessionPtrB;
extern "C" uint64 g_pSvSessionPtrC;
extern "C" bool g_bClientInGame;
extern "C" GlobalDemoPlayer g_DemoPlayer;
extern "C" uint8 g_NetListMutex[40];
extern "C" IServerEntityList* g_pServerEntityList;
extern "C" EntityNode* g_FlatEntityArray[4096];
extern "C" int32 g_nMinFreeEdict;
extern "C" IEdictNotifier* g_pEdictNotifier;

static FORCEINLINE ServerClient* GetClientByEdict(int16 edict)
{
    if ((uint16)(edict - 1) >= 128)
        return NULL;
    return &g_ServerState.m_Clients[edict - 1];
}

static FORCEINLINE uint8* GetClientPersistData(int clientIdx)
{
    ServerClient* client = &g_ServerClients_16073B200[clientIdx];
    if (!client || client->m_nSignonState < 2 || client->m_nPersistState < 5)
        return NULL;
    return client->m_PersistData;
}

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x140308820 symbol=CClient_vfunc_3 status=cleaned name=CClient::vfunc_3 subsys=network
extern "C" DECOMP_NOINLINE void CClient_vfunc_3(ServerClient* self, const char* reason)
{
    if (self->m_bConnected && self->m_nSignonState >= 2)
    {
        CClient_Disconnect(self, 2, reason ? reason : "Connection lost");
    }
}

// @decomp va=0x140315040 symbol=CVEngineServer_vfunc_65 status=cleaned name=CVEngineServer::vfunc_65 subsys=network
extern "C" DECOMP_NOINLINE bool CVEngineServer_vfunc_65(void* self, int clientIdx)
{
    if (clientIdx < 0 || clientIdx >= g_ServerState.m_nMaxClients)
        return false;
    return g_ServerState.m_Clients[clientIdx].m_nSignonState == 8;
}

// @decomp va=0x140315460 symbol=CVEngineServer_vfunc_130 status=cleaned name=CVEngineServer::vfunc_130 subsys=network
extern "C" DECOMP_NOINLINE const char* CVEngineServer_vfunc_130(void* self, int16 edict)
{
    return GetClientByEdict(edict)->m_szName;
}

// @decomp va=0x140315490 symbol=CVEngineServer_vfunc_131 status=cleaned name=CVEngineServer::vfunc_131 subsys=network
extern "C" DECOMP_NOINLINE const char* CVEngineServer_vfunc_131(void* self, int16 edict)
{
    return GetClientByEdict(edict)->m_szNetworkID;
}

// @decomp va=0x1403154c0 symbol=CVEngineServer_vfunc_132 status=cleaned name=CVEngineServer::vfunc_132 subsys=network
extern "C" DECOMP_NOINLINE const char* CVEngineServer_vfunc_132(void* self, int16 edict)
{
    return GetClientByEdict(edict)->m_szClanTag;
}

// @decomp va=0x1402d1540 symbol=CClientState_vfunc_16 status=cleaned name=CClientState::vfunc_16 subsys=network
extern "C" DECOMP_NOINLINE const char* CClientState_vfunc_16(void* self)
{
    if (g_CvarClientStateStr.m_nFlags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    const char* str = g_CvarClientStateStr.m_pParent->m_pszString;
    return str ? str : "";
}

// @decomp va=0x1403162e0 symbol=CVEngineServer_vfunc_202 status=cleaned name=CVEngineServer::vfunc_202 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_202(void* self, int clientIdx)
{
    uint8* base = reinterpret_cast<uint8*>(&g_ServerState) + (intptr_t)clientIdx * sizeof(ServerClient);
    if (base[0x9A0] != 0 && base[0x791] == 0)
        base[0x791] = 1;
}

// @decomp va=0x140314a20 symbol=CVEngineServer_vfunc_37 status=cleaned name=CVEngineServer::vfunc_37 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_37(void* self, int16 edict, int val)
{
    GetClientByEdict(edict)->m_nClassNum = val;
}

// @decomp va=0x140315a80 symbol=CVEngineServer_vfunc_148 status=cleaned name=CVEngineServer::vfunc_148 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_148(void* self, int16 edict)
{
    ServerClient* client = GetClientByEdict(edict);
    if (client)
        client->m_nStatA++;
}

// @decomp va=0x140315ac0 symbol=CVEngineServer_vfunc_149 status=cleaned name=CVEngineServer::vfunc_149 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_149(void* self, int16 edict)
{
    ServerClient* client = GetClientByEdict(edict);
    if (client)
        client->m_nStatB++;
}

// @decomp va=0x140315b00 symbol=CVEngineServer_vfunc_150 status=cleaned name=CVEngineServer::vfunc_150 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_150(void* self, int16 edict, int delta)
{
    ServerClient* client = GetClientByEdict(edict);
    if (client)
        client->m_nStatC += delta;
}

// @decomp va=0x140315ba0 symbol=CVEngineServer_vfunc_152 status=cleaned name=CVEngineServer::vfunc_152 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_152(void* self, int16 edict, int delta)
{
    ServerClient* client = GetClientByEdict(edict);
    if (client)
        client->m_nStatD += delta;
}

// @decomp va=0x140315600 symbol=CVEngineServer_vfunc_142 status=cleaned name=CVEngineServer::vfunc_142 subsys=network
extern "C" DECOMP_NOINLINE int CVEngineServer_vfunc_142(void* self, int16 edict)
{
    ServerClient* client = GetClientByEdict(edict);
    if (client)
        return client->m_nUserID;
    return 0;
}

// @decomp va=0x140316640 symbol=CVEngineServer_vfunc_204 status=cleaned name=CVEngineServer::vfunc_204 subsys=network
extern "C" DECOMP_NOINLINE bool CVEngineServer_vfunc_204(void* self)
{
    if (g_pCvarSvBroadcast->m_nValue != 0 || g_bSvFlagA || g_bSvFlagB)
        return SV_CheckBroadcastReady(g_bSvFlagC, g_nSvBroadcastCount);
    return false;
}

// @decomp va=0x140313f10 symbol=CVEngineServer_GetClientMetricRatio status=cleaned name=CVEngineServer::GetClientMetricRatio subsys=network
extern "C" DECOMP_NOINLINE float CVEngineServer_GetClientMetricRatio(void* self, int clientIdx, int flow)
{
    const NetChanFlowChannel* channels = g_ServerClients_16073B200[s64(clientIdx) - 1].m_pFlowChannels;
    if (!channels)
        return 0.0f;
    const NetChanFlowChannel& channel = channels[flow];
    return !channel.m_nSamples ? 0.0f : channel.m_flTotal / float(channel.m_nSamples);
}

// @decomp va=0x140313f70 symbol=CVEngineServer_vfunc_13 status=cleaned name=CVEngineServer::vfunc_13 subsys=network
extern "C" DECOMP_NOINLINE float CVEngineServer_vfunc_13(void* self, int clientIdx, int flow)
{
    NetChanFlowChannel* flowCh = g_ServerClients_16073B200[clientIdx - 1].m_pFlowChannels;
    if (!flowCh)
        return 0.0f;
    return flowCh[flow].m_flLoss;
}

// @decomp va=0x1402c3970 symbol=SplitScreen_ClearAndFinalize status=cleaned name=shared_vfunc_2c3970 subsys=network
extern "C" DECOMP_NOINLINE void SplitScreen_ClearAndFinalize(ISplitScreenResettable* self)
{
    self->ClearSlot(0, 0);
    self->ClearSlot(0, 0);
    self->Finalize();
}

// @decomp va=0x140314020 symbol=CVEngineServer_vfunc_15 status=cleaned name=CVEngineServer::vfunc_15 subsys=network
extern "C" DECOMP_NOINLINE bool CVEngineServer_vfunc_15(void* self, int clientIdx)
{
    if (clientIdx < 1 || clientIdx > g_ServerState.m_nMaxClients)
        return false;
    if (g_ServerState.m_Clients[clientIdx - 1].m_nSignonState != 8)
        return false;
    return !g_ServerState.m_Clients[clientIdx - 1].m_bFakeClient;
}

// @decomp va=0x140315590 symbol=CVEngineServer_vfunc_140 status=cleaned name=CVEngineServer::vfunc_140 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_140(void* self, int16 edict, int arg)
{
    CClient_Kick(GetClientByEdict(edict), arg);
}

// @decomp va=0x1403149e0 symbol=CVEngineServer_vfunc_36 status=cleaned name=CVEngineServer::vfunc_36 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_36(void* self, int16 edict, int16 team)
{
    GetClientByEdict(edict)->m_nTeamNum = team;
}

// @decomp va=0x1403407c0 symbol=Net_FindFileExtension status=cleaned name=sub_1403407c0 subsys=network
extern "C" DECOMP_NOINLINE const char* Net_FindFileExtension(const char* path)
{
    const char* ext = NULL;
    while (*path != '\0')
    {
        char c = *path;
        if (c == '.')
        {
            ext = path;
        }
        else if (c == '\\' || c == '/')
        {
            ext = NULL;
        }
        ++path;
    }
    return ext ? ext : path;
}

// @decomp va=0x1402d45f0 symbol=SplitScreen_DispatchActiveSlotAction status=cleaned name=sub_1402d45f0 subsys=network
extern "C" DECOMP_NOINLINE void SplitScreen_DispatchActiveSlotAction()
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(&g_SplitScreenMgr), 0, &address);
    auto* mgr = reinterpret_cast<SplitScreenMgrRaw*>(address);
    using GetSlot = int (*)(SplitScreenMgrRaw*);
    auto slots = *reinterpret_cast<GetSlot**>(&g_SplitScreenMgr);
    int slot = slots[5](mgr);
    ISplitScreenSubObj* obj = reinterpret_cast<ISplitScreenSubObj*>(
        reinterpret_cast<uint8*>(mgr) + 0x18768 + (intptr_t)slot * 0x34A28);
    obj->OnAction();
}

// @decomp va=0x14033a910 symbol=NetHashTable_FindValue status=cleaned name=sub_14033a910 subsys=network
extern "C" DECOMP_NOINLINE void* NetHashTable_FindValue(const NetHashTable* self, int32 key)
{
    int count = (int)self->m_nCount;
    for (int i = 0; i < count; ++i)
    {
        if (self->m_pKeys[i] == key)
            return self->m_pValues + ((intptr_t)i << 5);
    }
    return NULL;
}

// @decomp va=0x140314e20 symbol=CVEngineServer_vfunc_48 status=cleaned name=CVEngineServer::vfunc_48 subsys=network
extern "C" DECOMP_NOINLINE const char* CVEngineServer_vfunc_48(void* self, int clientIdx, const char* key)
{
    if ((clientIdx < 1 || clientIdx > g_ServerState.m_nMaxClients) && clientIdx != 128)
        return "";
    return CClient_GetUserInfoValue(&g_ServerState.m_Clients[clientIdx - 1], key);
}

// @decomp va=0x140313e70 symbol=CVEngineServer_vfunc_10 status=cleaned name=CVEngineServer::vfunc_10 subsys=network
extern "C" DECOMP_NOINLINE float CVEngineServer_vfunc_10(void* self, int clientIdx, int flow)
{
    if (clientIdx < 1 || clientIdx > g_ServerState.m_nMaxClients)
        return 0.0f;
    NetChanFlowChannel* flowCh = g_ServerClients_16073B200[clientIdx - 1].m_pFlowChannels;
    if (!flowCh)
        return 0.0f;
    return flowCh[flow].m_flAvgLatency;
}

// @decomp va=0x140313ec0 symbol=CVEngineServer_vfunc_11 status=cleaned name=CVEngineServer::vfunc_11 subsys=network
extern "C" DECOMP_NOINLINE float CVEngineServer_vfunc_11(void* self, int clientIdx, int flow)
{
    if (clientIdx < 1 || clientIdx > g_ServerState.m_nMaxClients)
        return 0.0f;
    NetChanFlowChannel* flowCh = g_ServerClients_16073B200[clientIdx - 1].m_pFlowChannels;
    if (!flowCh)
        return 0.0f;
    return flowCh[flow].m_flLatency;
}

// @decomp va=0x140315070 symbol=CVEngineServer_vfunc_66 status=cleaned name=CVEngineServer::vfunc_66 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_66(void* self, int16 edict, float flVal, int nVal)
{
    ServerClient* client = GetClientByEdict(edict);
    client->m_flClientTickB = flVal;
    client->m_nClientTickA = nVal;
}

// @decomp va=0x1402c1f60 symbol=CL_TouchAllClientItems status=cleaned name=sub_1402c1f60 subsys=network
extern "C" DECOMP_NOINLINE void CL_TouchAllClientItems()
{
    for (int i = 0; i < g_pClientItemMgr->GetCount(); ++i)
    {
        g_pClientItemMgr->GetItem(i);
    }
}

// @decomp va=0x140314870 symbol=CVEngineServer_vfunc_30 status=cleaned name=CVEngineServer::vfunc_30 subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_vfunc_30(void* self)
{
    if (!g_bSvSessionActive)
    {
        SV_LogWarning("MessageCancel called with no active message\n");
        return;
    }
    g_nSvSessionState = -1;
    g_pSvSessionPtrA = 0;
    g_bSvSessionFlag = 0;
    g_nSvSessionCount = 0;
    g_bSvSessionActive = false;
    g_pSvSessionPtrB = 0;
    g_pSvSessionPtrC = 0;
}

// @decomp va=0x1402d9ca0 symbol=CL_GetActiveFrameTime status=cleaned name=sub_1402d9ca0 subsys=network
extern "C" DECOMP_NOINLINE float CL_GetActiveFrameTime(const ClientTimeState* self)
{
    if (!self->m_bPaused && g_bClientInGame && !g_DemoPlayer.AsInterface()->IsPlayingBack())
        return self->m_flLastFrameTime;
    return 0.0f;
}

// @decomp va=0x140340ad0 symbol=Net_DetachAndReleaseResource status=cleaned name=sub_140340ad0 subsys=network
extern "C" DECOMP_NOINLINE void Net_DetachAndReleaseResource(LockedResourceSlot* slot, const DetachContext* ctx)
{
    while (_InterlockedCompareExchange(&slot->m_nSpinLock, 1, 0) != 0)
    {
    }
    if (slot->m_pHandle)
    {
        slot->m_pHandle->Detach(ctx->m_nId);
        slot->m_pHandle->Release();
        slot->m_pHandle = NULL;
    }
    _InterlockedExchange(&slot->m_nSpinLock, 0);
}

// @decomp va=0x140316390 symbol=CVEngineServer_vfunc_208 status=cleaned name=CVEngineServer::vfunc_208 subsys=network
extern "C" DECOMP_NOINLINE EntityNode* CVEngineServer_vfunc_208(void* self, int index)
{
    if (g_pServerEntityList->UseFlatArray())
        return g_FlatEntityArray[index];

    EntityNode* node = g_pServerEntityList->GetFirstEntity();
    for (int i = 0; i < index; ++i)
    {
        if (!node)
            break;
        node = node->m_pNext;
    }
    return node;
}

// @decomp va=0x1402c38b0 symbol=TileViewPanelEx_vfunc_242 status=cleaned name=vgui::TileViewPanelEx::vfunc_242 subsys=network
extern "C" DECOMP_NOINLINE bool TileViewPanelEx_vfunc_242(const TileViewPanelEx* self, int itemIdx, int* outX, int* outY)
{
    if (self->m_nColumns <= 0 || itemIdx < self->m_nFirstItem || itemIdx >= self->m_nEndItem)
        return false;
    *outX = ((itemIdx - self->m_nFirstItem) % self->m_nColumns) * self->m_nTileWidth;
    *outY = ((itemIdx - self->m_nFirstItem) / self->m_nColumns) * self->m_nTileHeight;
    return true;
}
