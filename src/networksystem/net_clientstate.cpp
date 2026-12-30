#include "tier0/platform.h"
#include "vscript/native_calls.h"

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);


#include <cstring>

// ============================================================================
// Source Engine ClientState, VEngineServer, & Network Message Lifecycle
// ============================================================================

extern "C" double Plat_FloatTime();
extern "C" int32 Net_Stricmp(const char* a, const char* b);
extern "C" void Net_LeaveParty(void* party, int32 reason);
extern "C" void CClient_Printf(void* client, int32 type, const char* fmt, const char* str);
extern "C" void CClient_OnVoiceMismatch(void* client);
extern "C" int32 crt_atoi(const char* s);
extern "C" char* crt_strncpy(char* dst, const char* src, size_t n);
extern "C" void Net_SetBoolFlag(bool hasArg, bool val);
extern "C" void* crt_memset(void* dst, int val, size_t len);
extern "C" int32 Net_FlushBuffer2BA(void* self);
extern "C" int32 Net_FlushBuffer2BB(void* self);
extern "C" int32 Net_FlushBuffer2BC(void* self);
extern "C" int32 Net_FlushBuffer2BD(void* self);
extern "C" void Net_UpdateEntitySlot(void* state, int32 idx, void* data);
extern "C" void Net_ResizeRingBuf(void* ring, int32 size, bool flag);
extern "C" void bf_write_WriteLong(void* buf, int32 val, int32 bits);
extern "C" void bf_write_WriteUBitLong(void* buf, uint32 val, int32 bits);
extern "C" bool bf_write_WriteBytes(void* buf, const void* data, size_t len);
extern "C" bool bf_write_WriteBits(void* buf, const void* data, int64 numBits);
extern "C" bool bf_write_WriteString(void* buf, const char* str);
extern "C" uint64 bf_read_ReadUInt64(void* buf);
extern "C" bool bf_read_ReadString(void* buf, char* out, int32 maxLen, bool bLine, int32* pOutNum);
extern "C" void bf_read_ReadBits(void* buf, void* dst, int32 numBits);
extern "C" float bf_read_ReadBitAngle(void* buf);
extern "C" float crt_floorf(float x);
extern "C" int32 Q_snprintf(char* dst, int32 maxLen, const char* fmt, ...);
class IMemAllocNet;
extern "C" IMemAllocNet* CreateGlobalMemAlloc();
extern "C" void NetMsg_FreeSized(void* ptr, size_t size);
extern "C" void NetVec_Init1D1990(void* self);
extern "C" void NetVec_Grow1D1BE0(void* self, int32 cur, int32 add);
extern "C" uint64 crt_strtoull(const char* str, char** endptr, int32 base);
extern "C" void Net_ResetChangeLevel(int32 a);
extern "C" uint64 OriginGetDefaultUser();
extern "C" void OriginRequestFriend(uint64 user, uint64 friendId, int32 timeout, void* cb, void* ctx);
extern "C" void Origin_FriendCallback();
extern "C" void Panel_BaseDtor(void* self);
extern "C" void operator_delete_sized(void* ptr, size_t size);
extern "C" uint32 Plat_MSTime();

extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class IMemAllocNet
{
public:
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0; // +0x08
    virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void Free(void* ptr) = 0; // +0x28
};

class IStringTableRaw
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual int32 GetNumStrings() = 0; // +0x18
};

class IStringTableContainerRaw
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual IStringTableRaw* FindTable(const char* name) = 0; // +0x18
};

class CNetMessageNamed
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual const char* GetName() = 0; // +0x48
};

class IEntLockMgr
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2)
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0;
    virtual void v51() = 0; virtual void v52() = 0;
    virtual void Lock1A8() = 0;   // slot 53 = +0x1A8
    virtual void Unlock1B0() = 0; // slot 54 = +0x1B0
};

class IEntTargetB0
{
public:
    VPAD16(0) VPAD4(1a)
    virtual void v20() = 0; virtual void v21() = 0;
    virtual void NotifyB0() = 0; // slot 22 = +0xB0
};

class IEntLookup8
{
public:
    virtual void v0() = 0;
    virtual IEntTargetB0* GetEntity08(int32 idx) = 0; // +0x08
};

#undef VPAD16
#undef VPAD4

struct VTableObjNet
{
    void* vtable;
};

struct CClientStateRaw
{
    uint8 m_pad00[0x98];
    int32 m_nSignonStateAlt; // +0x98
    uint8 m_pad9C[0x182BA];
    char  m_szLevelName[0x100]; // +0x18356
};

struct ServerClientRaw
{
    uint8 m_pad00[0x368];
    void* m_pServer; // +0x368
    uint8 m_pad370[0x1C];
    int32 m_nDeltaA; // +0x38C
    int32 m_nDeltaB; // +0x390
};

struct ServerClientEntry
{
    uint8  m_pad00[0x3B0];
    int32  m_nSignonState; // +0x3B0
    uint8  m_pad3B4[0x1EC];
    uint8  m_bFakeClient;  // +0x5A0
    uint8  m_bFlag5A1;     // +0x5A1
    uint8  m_bFlag5A2;     // +0x5A2
    uint8  m_pad5A3[0x48175];
    uint32 m_BitArray[0x76A]; // +0x48718 .. +0x4A4C0
};
static_assert(sizeof(ServerClientEntry) == 0x4A4C0, "ServerClientEntry size");

struct ServerStateRaw
{
    uint8 m_pad00[0x3B8];
    int32 m_nServerCount; // +0x3B8
};

struct CClientMsgV5
{
    uint8 m_pad00[0x20];
    int32 m_nField20;     // +0x20
    int32 m_nField24;     // +0x24
    int32 m_nServerCount; // +0x28
};

struct CCommandRaw
{
    uint32      m_pad00;
    int32       m_nArgc;   // +0x04
    uint8       m_pad08[0x410];
    const char* m_pszArg1; // +0x418
};

struct NetStreamOwner
{
    uint8 m_pad00[0x4428];
    void* m_pTarget; // +0x4428
    uint8 m_pad4430[0x08];
    int32 m_nActive; // +0x4438
};

struct NetStreamJob
{
    uint8           m_pad00[0x60];
    NetStreamOwner* m_pOwner; // +0x60
};

struct ConVarIntRaw
{
    uint8 m_pad00[0x6C];
    int32 m_nValue; // +0x6C
};

struct NetSendBufMsg
{
    uint8 m_pad00[0x20];
    int32 m_nByteCount;  // +0x20
    uint8 m_pad24[0x44];
    void* m_pData;       // +0x68
    uint8 m_pad70[0x08];
    int32 m_nPendingLen; // +0x78
};

struct NetInitStruct84
{
    uint8 m_pad00[0x28];
    int32 m_nField28; // +0x28
    int32 m_nField2C; // +0x2C
    uint8 m_pad30[0x24];
    uint8 m_nFlag54;  // +0x54
    uint8 m_pad55[0x2B];
    int32 m_nField80; // +0x80
};

struct bf_write_overflow
{
    uint8 m_pad00[0x14];
    bool  m_bOverflow; // +0x14
};

struct bf_read_overflow
{
    uint8 m_pad00[0x08];
    bool  m_bOverflow; // +0x08
};

struct NetCmdDispatchEntry
{
    void (*m_pfn)(void*, float, int32, int32, int32, uint8); // +0x00
    uint8  m_aData08[0x0C]; // +0x08
    float  m_flArg14;       // +0x14
    int32  m_nArg18;        // +0x18
    int32  m_nArg1C;        // +0x1C
    int32  m_nArg20;        // +0x20
    uint8  m_nArg24;        // +0x24
};

struct NetCmdQueueRaw
{
    uint8  m_pad00[0x08];
    uint8* m_pBuf08;  // +0x08
    uint32 m_pad10;
    uint32 m_nRead14; // +0x14
};

struct SVC_CachedPersistDefRaw
{
    uint8  m_pad00[0x20];
    uint64 m_uVer20; // +0x20
};

struct SVC_PlaylistChangeNamed : CNetMessageNamed
{
    uint8 m_pad08[0x18];
    char  m_szName20[0x40]; // +0x20
};

struct CLC_ClientInfoNamed : CNetMessageNamed
{
    uint8  m_pad08[0x18];
    uint32 m_nCrc20; // +0x20
};

struct CLC_AntiCheatNamed : CNetMessageNamed
{
    uint8  m_pad08[0x18];
    void*  m_pData20; // +0x20
    uint32 m_nLen28;  // +0x28
};

struct SVC_ServerTickNamed : CNetMessageNamed
{
    uint8 m_pad08[0x18];
    int32 m_nTick20; // +0x20
};

struct SVC_PrintNamed : CNetMessageNamed
{
    uint8       m_pad08[0x18];
    uint32      m_nFlags20;    // +0x20
    uint32      m_pad24;
    const char* m_pszText28;   // +0x28
    char        m_szBuf30[0x800]; // +0x30
};

struct NET_StringCmdNamed : CNetMessageNamed
{
    uint8       m_pad08[0x18];
    const char* m_pszCmd20; // +0x20
};

struct SVC_SetTeamNamed : CNetMessageNamed
{
    uint8  m_pad08[0x18];
    uint64 m_uTeam20; // +0x20
};

struct CLC_VoiceDataNamed : CNetMessageNamed
{
    uint8 m_pad08[0x18];
    int32 m_nLengthBits20; // +0x20
};

struct SVC_DatatableChecksumRaw
{
    uint8  m_pad00[0x20];
    uint64 m_uCrc20;       // +0x20
    char   m_szName28[0x200]; // +0x28
};

struct SpanCompareRaw
{
    uint8 m_pad00[0x2C];
    int32 m_nMin2C; // +0x2C
    int32 m_nMax30; // +0x30
};

struct NetVecInit28Raw
{
    uint64 m_u00;   // +0x00
    uint64 m_u08;   // +0x08
    uint64 m_u10;   // +0x10
    int32  m_n18;   // +0x18
    uint8  m_pad1C[6];
    uint8  m_b22;   // +0x22
    uint8  m_pad23;
    int32  m_n24;   // +0x24
};

struct CLC_ClientTickWriteRaw
{
    uint8 m_pad00[0x20];
    int32 m_nTick20; // +0x20
    int32 m_nSub24;  // +0x24
};

struct SVC_CrosshairAngleReadRaw
{
    uint8 m_pad00[0x20];
    float m_flPitch20; // +0x20
    float m_flYaw24;   // +0x24
    float m_flRoll28;  // +0x28
};

struct PrngStateRaw
{
    uint8  m_pad00[0x0C];
    uint32 m_s0; // +0x0C
    uint32 m_s1; // +0x10
    uint32 m_s2; // +0x14
};

struct PrngHolderRaw
{
    uint8         m_pad00[0x18];
    PrngStateRaw* m_pState18; // +0x18
};

struct NetSlotD8
{
    uint64 m_uTime00; // +0x00
    uint8  m_pad08[0xD0];
};
static_assert(sizeof(NetSlotD8) == 0xD8, "NetSlotD8 size");

struct NetAllocWstrRaw
{
    uint8  m_pad00[0x20];
    int64  m_nSize20; // +0x20
};

struct CLC_PersistClientTokenRaw
{
    uint8  m_pad00[0x20];
    void*  m_pData20; // +0x20
    uint8  m_pad28[0x400];
    uint32 m_nLen428; // +0x428
};

// ============================================================================
// External Globals
// ============================================================================

extern "C" double g_flScriptErrorTime;
extern "C" int32 g_nServerClientCount;
extern "C" ServerClientEntry g_ServerClients[128];
extern "C" IStringTableRaw* g_pUserInfoTable;
extern "C" IStringTableContainerRaw* g_pServerStringTables;
extern "C" int32 g_nPartyActive;
extern "C" bool  g_bPartyConnected;
extern "C" uint8 g_PartyState_1418604C0[0x200];
extern "C" uint8 g_ClientStateEntityMgr[64];
extern "C" ConVarIntRaw* g_pCvarRingBufSize;
extern "C" uint8 g_NetRingCS[0x28];
extern "C" uint8 g_NetRingBuf[0x50];
extern "C" IMemAllocNet* g_pMemAlloc;
extern "C" void* g_CNetMessage_vftable;
extern "C" char  g_netMsgToStringBuf[4096];
extern "C" ConVarIntRaw* g_pCvarRingBufSize2;
extern "C" uint8 g_NetRingCS2[0x28];
extern "C" uint8 g_NetRingBuf2[0x50];
extern "C" ConVarIntRaw* g_pCvarSpanTol;
extern "C" char  g_szDemoMapArg[0x104];
extern "C" int32 g_nDemoMapState;
extern "C" void* g_CTextureListPanel_vftable;
extern "C" void* g_pTextureListPanelInstance;
extern "C" uint8 g_NetTimeCS[0x28];
extern "C" NetSlotD8 g_NetTimeSlots[64];
extern "C" IEntLockMgr* g_pEntLockMgr;
extern "C" IEntLookup8* g_pEntLookup;

// ============================================================================
// ClientState, VEngineServer & Network Message Operations
// ============================================================================

// @decomp va=0x1403166c0 symbol=CVEngineServer_OnScriptError status=cleaned name=CVEngineServer::OnScriptError subsys=network
#pragma float_control(precise, on)
extern "C" DECOMP_NOINLINE void CVEngineServer_OnScriptError(void* self)
{
    if (g_flScriptErrorTime == 0.0)
        g_flScriptErrorTime = Plat_FloatTime();
}
#pragma float_control(precise, off)

// @decomp va=0x1402d3e40 symbol=CClientState_IsSameLevel status=cleaned name=CClientState::IsSameLevel subsys=network
extern "C" DECOMP_NOINLINE bool CClientState_IsSameLevel(const CClientStateRaw* self, const char* levelName)
{
    if (self->m_nSignonStateAlt < 2)
        return false;
    return Net_Stricmp(self->m_szLevelName, levelName) == 0;
}

// @decomp va=0x140322350 symbol=Net_CmdBoolToggle status=cleaned name=Net_CmdBoolToggle subsys=network
extern "C" DECOMP_NOINLINE void Net_CmdBoolToggle(const CCommandRaw* cmd)
{
    bool hasArg = false;
    bool val = false;
    if (cmd->m_nArgc > 1)
    {
        hasArg = true;
        val = crt_atoi(cmd->m_pszArg1) > 0;
    }
    Net_SetBoolFlag(hasArg, val);
}

// @decomp va=0x140314d70 symbol=CVEngineServer_GetNumFakeClients status=cleaned name=CVEngineServer::GetNumFakeClients subsys=network
extern "C" DECOMP_NOINLINE int32 CVEngineServer_GetNumFakeClients(void* self)
{
    int32 count = 0;
    for (int32 i = 0; i < g_nServerClientCount; ++i)
    {
        if (g_ServerClients[i].m_nSignonState >= 2 && g_ServerClients[i].m_bFakeClient)
            ++count;
    }
    return count;
}

// @decomp va=0x1402c28e0 symbol=CL_LeavePartyIfConnected status=cleaned name=CL_LeavePartyIfConnected subsys=network
extern "C" DECOMP_NOINLINE void CL_LeavePartyIfConnected()
{
    if (g_nPartyActive && g_bPartyConnected)
    {
        Net_LeaveParty(g_PartyState_1418604C0, 0);
        *reinterpret_cast<int32*>(g_PartyState_1418604C0) = 0;
    }
}

// @decomp va=0x140316680 symbol=CVEngineServer_AnyClientHasFlag5A2 status=cleaned name=CVEngineServer::AnyClientHasFlag5A2 subsys=network
extern "C" DECOMP_NOINLINE bool CVEngineServer_AnyClientHasFlag5A2(void* self)
{
    for (int32 i = 0; i < g_nServerClientCount; ++i)
    {
        ServerClientEntry* cl = &g_ServerClients[i];
        if (cl && cl->m_bFlag5A2)
            return true;
    }
    return false;
}

// @decomp va=0x1402ba0e0 symbol=Net_StreamFinishA status=cleaned name=Net_StreamFinishA subsys=network
extern "C" DECOMP_NOINLINE int32 Net_StreamFinishA(NetStreamJob* self)
{
    int32 ret = Net_FlushBuffer2BA(self);
    if (self->m_pOwner->m_nActive)
    {
        ScriptNative::PopPendingError(self->m_pOwner->m_pTarget, self);
        return -1;
    }
    return ret;
}

// @decomp va=0x1402ba120 symbol=Net_StreamFinishB status=cleaned name=Net_StreamFinishB subsys=network
extern "C" DECOMP_NOINLINE int32 Net_StreamFinishB(NetStreamJob* self)
{
    int32 ret = Net_FlushBuffer2BB(self);
    if (self->m_pOwner->m_nActive)
    {
        ScriptNative::PopPendingError(self->m_pOwner->m_pTarget, self);
        return -1;
    }
    return ret;
}

// @decomp va=0x1402ba160 symbol=Net_StreamFinishC status=cleaned name=Net_StreamFinishC subsys=network
extern "C" DECOMP_NOINLINE int32 Net_StreamFinishC(NetStreamJob* self)
{
    int32 ret = Net_FlushBuffer2BC(self);
    if (self->m_pOwner->m_nActive)
    {
        ScriptNative::PopPendingError(self->m_pOwner->m_pTarget, self);
        return -1;
    }
    return ret;
}

// @decomp va=0x1402ba1a0 symbol=Net_StreamFinishD status=cleaned name=Net_StreamFinishD subsys=network
extern "C" DECOMP_NOINLINE int32 Net_StreamFinishD(NetStreamJob* self)
{
    int32 ret = Net_FlushBuffer2BD(self);
    if (self->m_pOwner->m_nActive)
    {
        ScriptNative::PopPendingError(self->m_pOwner->m_pTarget, self);
        return -1;
    }
    return ret;
}

// @decomp va=0x1403148c0 symbol=CVEngineServer_ClientPrintf status=cleaned name=CVEngineServer::ClientPrintf subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_ClientPrintf(void* self, int16 entIdx, const char* msg)
{
    if ((uint16)(entIdx - 1) >= 0x80u)
        return;
    ServerClientEntry* cl = &g_ServerClients[entIdx - 1];
    if (cl)
        CClient_Printf(cl, 0, "%s", msg);
}

// @decomp va=0x140314ce0 symbol=CVEngineServer_GetNumConnectedClients status=cleaned name=CVEngineServer::GetNumConnectedClients subsys=network
extern "C" DECOMP_NOINLINE int32 CVEngineServer_GetNumConnectedClients(void* self)
{
    int32 count = 0;
#pragma loop(no_vector)
    for (int32 i = 0; i < g_nServerClientCount; ++i)
    {
        if (g_ServerClients[i].m_nSignonState >= 2)
            ++count;
    }
    return count;
}

// @decomp va=0x140306720 symbol=CClient_ProcessDeltaMsg status=cleaned name=CClient::ProcessDeltaMsg subsys=network
extern "C" DECOMP_NOINLINE bool CClient_ProcessDeltaMsg(uint8* self, const CClientMsgV5* msg)
{
    ServerClientRaw* cl = reinterpret_cast<ServerClientRaw*>(self);
    cl->m_nDeltaA = msg->m_nField20;
    cl->m_nDeltaB = msg->m_nField24;
    ServerStateRaw* sv = reinterpret_cast<ServerStateRaw*>(cl->m_pServer);
    if (msg->m_nServerCount != sv->m_nServerCount)
        CClient_OnVoiceMismatch(self - 8);
    return true;
}

// @decomp va=0x140310330 symbol=SV_GetUserInfoTable status=cleaned name=SV_GetUserInfoTable subsys=network
extern "C" DECOMP_NOINLINE IStringTableRaw* SV_GetUserInfoTable()
{
    if (!g_pUserInfoTable)
    {
        if (!g_pServerStringTables)
            return NULL;
        g_pUserInfoTable = g_pServerStringTables->FindTable("userinfo");
    }
    return g_pUserInfoTable;
}

// @decomp va=0x140350540 symbol=Net_InitStruct84 status=cleaned name=Net_InitStruct84 subsys=network
extern "C" DECOMP_NOINLINE NetInitStruct84* Net_InitStruct84(NetInitStruct84* self)
{
    crt_memset(self, 0, 0x80);
    self->m_nField28 = 1;
    self->m_nField2C = -1;
    self->m_nFlag54 = 0x80;
    self->m_nField80 = -1;
    return self;
}

// @decomp va=0x140314080 symbol=CVEngineServer_TestClientBit status=cleaned name=CVEngineServer::TestClientBit subsys=network
extern "C" DECOMP_NOINLINE bool CVEngineServer_TestClientBit(void* self, int32 entIdx, int32 bitIdx)
{
    if (entIdx < 1 || entIdx > g_nServerClientCount)
        return false;
    uint32 word = g_ServerClients[entIdx - 1].m_BitArray[bitIdx >> 5];
    return (word & (1u << (bitIdx & 31))) != 0;
}

// @decomp va=0x14034f6a0 symbol=SendProxy_AngleSingle status=cleaned name=SendProxy_AngleSingle subsys=network
#pragma float_control(precise, on)
extern "C" DECOMP_NOINLINE void SendProxy_AngleSingle(const void* pProp, const void* pStruct, const float* pData, float* pOut, int iElement, int objectID)
{
    float x = *pData / 360.0f;
    *pOut = (x - crt_floorf(x)) * 360.0f;
}
#pragma float_control(precise, off)

// @decomp va=0x140355490 symbol=NetMsg_WriteRawPayload status=cleaned name=shared_vfunc_355490 subsys=network
extern "C" DECOMP_NOINLINE bool NetMsg_WriteRawPayload(NetSendBufMsg* self, void* buf)
{
    self->m_nByteCount = self->m_nPendingLen;
    bf_write_WriteLong(buf, self->m_nPendingLen, 32);
    return bf_write_WriteBytes(buf, self->m_pData, (size_t)self->m_nByteCount);
}

// @decomp va=0x1402c23d0 symbol=CL_UpdateStringTableEntry status=cleaned name=CL_UpdateStringTableEntry subsys=network
extern "C" DECOMP_NOINLINE void CL_UpdateStringTableEntry(void* unused, IStringTableRaw* table, int32 idx, void* data)
{
    if (idx >= 1 && idx < table->GetNumStrings())
        Net_UpdateEntitySlot(g_ClientStateEntityMgr, idx, data);
}

// @decomp va=0x1402ee5c0 symbol=Net_ResizeRingFromConVar status=cleaned name=Net_ResizeRingFromConVar subsys=network
extern "C" DECOMP_NOINLINE void Net_ResizeRingFromConVar()
{
    int32 size = g_pCvarRingBufSize->m_nValue;
    AcquireSRWLockExclusive(g_NetRingCS);
    Net_ResizeRingBuf(g_NetRingBuf, size * 2, true);
    ReleaseSRWLockExclusive(g_NetRingCS);
}

// ============================================================================
// Network Message Serialization & Formatting Helpers
// ============================================================================

struct IMemAllocVT
{
    void* pad[5];
    void (*Free)(void*, void*);
};
struct IMemAllocRawVT
{
    IMemAllocVT* vt;
};

#define DEFINE_NETMSG_DTOR(sym, sz) \
extern "C" DECOMP_NOINLINE void* sym(VTableObjNet* self, uint32 flags) \
{ \
    self->vtable = &g_CNetMessage_vftable; \
    if (flags & 1) \
    { \
        if (!(flags & 4)) \
        { \
            IMemAllocNet* alloc = g_pMemAlloc; \
            if (!alloc) \
            { \
                alloc = CreateGlobalMemAlloc(); \
                g_pMemAlloc = alloc; \
            } \
            reinterpret_cast<IMemAllocRawVT*>(alloc)->vt->Free(alloc, self); \
            return self; \
        } \
        NetMsg_FreeSized(self, sz); \
    } \
    return self; \
}

// @decomp va=0x1403553a0 symbol=SVC_PlaylistChange_ToString status=cleaned name=SVC_PlaylistChange::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_PlaylistChange_ToString(SVC_PlaylistChangeNamed* self)
{
    Q_snprintf(g_netMsgToStringBuf, sizeof(g_netMsgToStringBuf), "%s: playlist \"%s\"", self->GetName(), self->m_szName20);
    return g_netMsgToStringBuf;
}

// @decomp va=0x140350f00 symbol=CLC_VoiceData_ToString status=cleaned name=CLC_VoiceData::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* CLC_VoiceData_ToString(CLC_VoiceDataNamed* self)
{
    int32 bytes = (self->m_nLengthBits20 + 7) >> 3;
    Q_snprintf(g_netMsgToStringBuf, sizeof(g_netMsgToStringBuf), "%s: %i bytes", self->GetName(), bytes);
    return g_netMsgToStringBuf;
}

// @decomp va=0x1402ee610 symbol=Net_ResizeRingFromConVar2 status=cleaned name=Net_ResizeRingFromConVar2 subsys=network
extern "C" DECOMP_NOINLINE void Net_ResizeRingFromConVar2()
{
    int32 size = g_pCvarRingBufSize2->m_nValue;
    AcquireSRWLockExclusive(g_NetRingCS2);
    Net_ResizeRingBuf(g_NetRingBuf2, size * 2, true);
    ReleaseSRWLockExclusive(g_NetRingCS2);
}

// @decomp va=0x140330d10 symbol=NetVec_Init256 status=cleaned name=NetVec_Init256 subsys=network
extern "C" DECOMP_NOINLINE NetVecInit28Raw* NetVec_Init256(NetVecInit28Raw* self)
{
    self->m_u00 = 0;
    self->m_u08 = 0;
    self->m_u10 = 0;
    self->m_n18 = 0;
    NetVec_Init1D1990(self);
    NetVec_Grow1D1BE0(self, self->m_n18, 0x100);
    self->m_b22 = 1;
    self->m_n24 = 0xFF;
    return self;
}

// @decomp va=0x140357cf0 symbol=CLC_ClientTick_WriteToBuffer status=cleaned name=CLC_ClientTick::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_ClientTick_WriteToBuffer(CLC_ClientTickWriteRaw* self, bf_write_overflow* buf)
{
    bf_write_WriteLong(buf, self->m_nTick20, 32);
    bf_write_WriteLong(buf, self->m_nSub24, 32);
    return !buf->m_bOverflow;
}

// @decomp va=0x1402bf820 symbol=Demo_PlayMapCmd status=cleaned name=Demo_PlayMapCmd subsys=network
extern "C" DECOMP_NOINLINE void Demo_PlayMapCmd(const CCommandRaw* cmd)
{
    Net_ResetChangeLevel(0);
    if (cmd->m_nArgc == 2)
    {
        crt_strncpy(g_szDemoMapArg, cmd->m_pszArg1, sizeof(g_szDemoMapArg));
        g_szDemoMapArg[sizeof(g_szDemoMapArg) - 1] = '\0';
        g_nDemoMapState = 0;
    }
}

// @decomp va=0x140353830 symbol=SVC_Print_WriteToBuffer status=cleaned name=SVC_Print::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_Print_WriteToBuffer(SVC_PrintNamed* self, void* buf)
{
    bf_write_WriteBits(buf, &self->m_nFlags20, 4);
    const char* s = self->m_pszText28 ? self->m_pszText28 : " svc_print NULL";
    return bf_write_WriteString(buf, s);
}

// @decomp va=0x140357000 symbol=SVC_CrosshairAngle_ReadFromBuffer status=cleaned name=SVC_CrosshairAngle::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_CrosshairAngle_ReadFromBuffer(SVC_CrosshairAngleReadRaw* self, bf_read_overflow* buf)
{
    self->m_flPitch20 = bf_read_ReadBitAngle(buf);
    self->m_flYaw24 = bf_read_ReadBitAngle(buf);
    self->m_flRoll28 = bf_read_ReadBitAngle(buf);
    return !buf->m_bOverflow;
}

