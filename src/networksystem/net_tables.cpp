// Source Engine networksystem: string/peer/PData tables, CVEngineServer queries, user messages, and relay heartbeats.
#include "tier0/platform.h"

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);

#include <string.h>
#include <stdarg.h>
#include <intrin.h>

#pragma function(memset)

// ============================================================================
// Network Engine, Relay, Client/Server & Session Table Ops (subsys=network)
// ============================================================================

struct NetSlotEntry4C8
{
    int32 m_nA;          // +0x000
    uint8 m_pad04[0x0C];
    int32 m_nB;          // +0x010
    uint8 m_pad14[0x4B4];
};
static_assert(sizeof(NetSlotEntry4C8) == 0x4C8, "NetSlotEntry4C8");

struct UserMessageMsg
{
    uint8 m_pad00[0x20];
    int32 m_nType;     // +0x20
    int32 m_nDataBits; // +0x24
    uint8 m_BitBuf[8]; // +0x28
};

struct BfReadUserMsg
{
    const char* m_pszDebugName; // +0x00
    uint8       m_bOverflow;    // +0x08
    uint8       m_pad09[7];
    int64       m_nDataBits;    // +0x10
    int64       m_nDataBytes;   // +0x18
    uint64      m_pad20;        // +0x20
    uint8*      m_pData;        // +0x28
    uint8*      m_pDataEnd;     // +0x30
    uint8*      m_pCur;         // +0x38
};

class IBaseClientUserMsg
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0;
    virtual bool DispatchUserMessage(int32 type, BfReadUserMsg* msg) = 0; // +0x1D8
};

struct NetRelayPeerEntry216
{
    uint32 m_nReserved;
    uint32 m_nIndex;
    uint8  m_Data[0xD0];
};
static_assert(sizeof(NetRelayPeerEntry216) == 0xD8, "NetRelayPeerEntry216");

struct NetRelayInfoBlock
{
    uint8 m_Data[0xD8];
};
static_assert(sizeof(NetRelayInfoBlock) == 0xD8, "NetRelayInfoBlock");

class IFileSystemMount
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0;
    virtual void UnmountVPK(void* vpk) = 0; // +0x298
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0;
    virtual void UnmountByPath(const char* path) = 0; // +0x2E8
};

struct PDataItemDef48 { uint8 m_Data[48]; };
static_assert(sizeof(PDataItemDef48) == 48, "PDataItemDef48");

struct PDataTableRaw
{
    PDataItemDef48 m_Items[2000];
    uint64         m_nCount; // +0x17700
};
static_assert(offsetof(PDataTableRaw, m_nCount) == 0x17700, "m_nCount");

struct ServerClientEntry4A4C0
{
    uint8  m_pad00[0x5A0];
    void*  m_pNetChan5A0; // +0x5A0
    uint8  m_pad5A8[0x208];
    int32  m_nSignon7B0;  // +0x7B0
    uint8  m_pad7B4[0x0C];
    int32  m_nTick7C0;    // +0x7C0
    uint8  m_pad7C4[0x1AC];
    uint8  m_bFake970;    // +0x970? wait check offsets
    uint8  m_pad971[0x49B4F];
};
static_assert(sizeof(ServerClientEntry4A4C0) == 0x4A4C0, "ServerClientEntry4A4C0");

struct NetSendTableSlot32
{
    int32 m_nVal0;     // +0x00
    int32 m_nVal4;     // +0x04
    int32 m_nVal8;     // +0x08
    int32 m_nValC;     // +0x0C
    struct Inner { uint64 q0; int32* pPair; }* m_pObj10; // +0x10
    void* m_pData18;   // +0x18
};
static_assert(sizeof(NetSendTableSlot32) == 0x20, "NetSendTableSlot32");

class IServerGameDLLNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void OnClaimPickup(uint16 slot, int32 a, int32 b, int32 c, int32 d) = 0; // +0x148
    virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0; virtual void v45() = 0;
    virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0; virtual void v49() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void OnSayText(int32 clientIdx, const char* text, uint8 teamOnly) = 0; // +0x1B8
};

class ISendTableSink
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void SubmitEntry(void* obj, void* data, int32 v8, int32 vC, bool flag) = 0; // +0x68
};

class IVoiceMgrNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0;
    virtual void OnVoiceInit(uint16 slot, void* data) = 0; // +0x50
};

class IVoiceAllowNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void SetAllowVoice(int32 v) = 0; // +0x80
};

class IServerDedCheck
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0;
    virtual bool IsDedicatedMap(const char* name, int32 flags) = 0; // +0x88
};

class ILocalizeFmtNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual void* FindToken(const char* key) = 0;                                         // +0x58
    virtual void v12() = 0; virtual void v13() = 0;
    virtual void ConvertToUTF8(char* dst, int32 maxBytes, void* wideBuf, int64 maxOut) = 0; // +0x70
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0;
    virtual void FormatWide(uint16* dst, int32 maxBytes, void* token, void* args) = 0;     // +0x98
};

class IVguiSchemeNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0;
    virtual void* GetBorder(const char* name) = 0;            // +0x10
    virtual uint32 GetFont(const char* name, bool prop) = 0;  // +0x18
};

class IVguiPanelScheme
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0;
    virtual bool IsProportional() = 0; // +0xD8
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0;
    virtual void SetBgColor(uint32 col) = 0; // +0x210
    virtual void v67() = 0; virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0;
    virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0;
    virtual void SetBorder(void* border) = 0; // +0x250
    virtual void v75() = 0; virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0;
    virtual void v79() = 0; virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0;
    virtual void v83() = 0; virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0;
    virtual void v87() = 0; virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0;
    virtual void v91() = 0; virtual void v92() = 0;
    virtual uint32* GetSchemeColor(uint32* out, const char* name, IVguiSchemeNet* scheme) = 0; // +0x2E8
};

struct NetRelayResetBlock
{
    uint8  m_pad00[0x20];
    uint64 m_nStartTime; // +0x20
    uint8  m_pad28[0x9990];
};
static_assert(sizeof(NetRelayResetBlock) == 0x99B8, "NetRelayResetBlock");

// ============================================================================
// External Imports & Globals
// ============================================================================

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int32 __stdcall setsockopt(uint64 sock, int32 level, int32 optname, const void* optval, int32 optlen);
extern "C" __declspec(dllimport) int32 __stdcall ioctlsocket(uint64 sock, int32 cmd, uint32* argp);

extern "C" NetSlotEntry4C8 g_NetSlots[20];
extern "C" void* __fastcall Origin_GetSDKHandle();
extern "C" void __fastcall Origin_QueryFriends(void* sdk, uint64* pId, int32 count, int32 timeout);
extern "C" void __fastcall Origin_RequestPresence(void* sdk, uint64* pId, int32 count, void* cb, uint64 zero, int32 timeout, uint64* outHandle);
extern "C" void __fastcall Origin_CleanupQuery(void* sdk, uint64* pId, int32 count);
extern "C" void __fastcall Origin_SendInvite(void* sdk, uint64 id, int32 timeout, void* cb, uint64 zero);
extern "C" void* g_pOriginPresenceCb;
extern "C" void* g_pOriginInviteCb;
extern "C" uint64 __fastcall _strtoui64(const char* s, char** endp, int32 base);
extern "C" void __fastcall BfRead_StartReading(BfReadUserMsg* buf, int32 pos);
extern "C" void __fastcall BfRead_ReadBits(void* src, void* dst, int32 nBits);
extern "C" IBaseClientUserMsg* g_pClientDLL;
extern "C" void __fastcall Error(const char* fmt, ...);

extern "C" uint8 g_NetRelayLock[40];
extern "C" int32 g_nNetRelayPeerCount;
extern "C" NetRelayInfoBlock* g_pNetRelayPeers[2048];
extern "C" uint8 g_NetRelayHeader[0xA4];
extern "C" NetRelayPeerEntry216 g_NetRelayPeerTable[0x800];
extern "C" const char* __fastcall KV_GetString(void* kv, const char* key, const char* defVal);
extern "C" int32 __fastcall V_atoi(const char* s);

extern "C" void* g_pCommonVPK;
extern "C" IFileSystemMount* g_pFileSystem;
extern "C" void __fastcall JT_HelpWithAnything(int32 flags);
extern "C" __m128 g_IdentityRow0, g_IdentityRow1, g_IdentityRow2, g_IdentityRow3;
extern "C" float g_GlobalMat[16];
extern "C" uint64 g_nCommonFlagA;
extern "C" uint8 g_bCommonFlagB;
extern "C" void (__fastcall* g_pfnCommonReset)();

extern "C" uint32 __fastcall Plat_MSTime();
extern "C" NetRelayResetBlock g_NetRelayResetBlock;
extern "C" uint8 g_NetRelayConnCS[40];
extern "C" uint64 g_pNetRelayConnHead;
extern "C" int32 g_nNetRelayFlagA;
extern "C" uint8 g_bNetRelayFlagB;
extern "C" int32 g_nNetRelayFlagC;
extern "C" uint16 g_wNetRelayFlags;
extern "C" void __fastcall NetRelay_ClearPeerTable();

extern "C" ILocalizeFmtNet* g_pLocalizeFmt;
extern "C" void __fastcall NetVec_Init1D1990(void* v);
extern "C" void __fastcall NetVec_Grow1D1BE0(void* v, int32 cur, int32 add);
extern "C" NetSendTableSlot32 g_NetSendTableSlots[64];
extern "C" void __fastcall NetSendTable_Prepare(void* obj);
extern "C" ISendTableSink* g_pSendTableSink;
extern "C" void __fastcall NetStream_ResetState(void* self, int32 a, int32 b, int32 c);
extern "C" int32 g_nEbisuSearchHandleA;
extern "C" int32 g_nEbisuSearchHandleB;
extern "C" void __fastcall Matchmaking_AbortSearchHandle(int32 h);
extern "C" uint8 g_bEbisuFlag1;
extern "C" uint8 g_EbisuZero16[16];
extern "C" uint16 g_wEbisuFlag2;
extern "C" uint8 g_bEbisuFlag3;
extern "C" uint8 g_bEbisuFlag4;
extern "C" uint32 g_nEbisuFlag5;
extern "C" uint64 g_NetRelayPeerTimes[2048 * 27]; // stride 0xD8
extern "C" IServerGameDLLNet* g_pServerGameDLL;
extern "C" void __fastcall Bvh_BuildCore(void* stackBuf, void* a, void* b, int32 c, int32 d);
extern "C" int32 (__fastcall* g_pfnNetSockRecv)(uint32 flags, uint16 port, void* buf, uint32 z, uint16 opt);
extern "C" uint8* __fastcall CSplitScreen_GetSlot(void* self, int32 a, int32 b);
extern "C" uint8 g_ServerClientsBase[128 * 0x4A4C0];
extern "C" void* __fastcall NetChan_GetPeer(void* ch, int32 flags);
extern "C" bool __fastcall NetRelay_CheckReady();
extern "C" uint8 g_bNetRelayActive;
extern "C" IVoiceMgrNet* g_pVoiceMgr;
extern "C" uint8 g_PDataGlobalBase[0x40000];
extern "C" int32 g_nServerSignonState;
extern "C" uint8 g_bServerPromoteFlag;
extern "C" uint8 g_bServerSignonDirty;
extern "C" uint8 g_ServerDedObj[16];
extern "C" uint8 g_bServerAllowVoice;
extern "C" IVoiceAllowNet* g_pVoiceAllowObj;
extern "C" int32 g_nServerMaxClients;
extern "C" void* g_pActiveClientPtr;
extern "C" void __fastcall Ebisu_InitHelperA();
extern "C" void __fastcall Ebisu_InitHelperB();
extern "C" void __fastcall CClient_ApplySkinFn(void* a, void* b);
extern "C" void __fastcall CRenderTexEd_BaseApplyScheme(void* self, IVguiSchemeNet* scheme);

// ============================================================================
// Verified Exact Matches (9 funcs, 1,516 B) + Fixed Net_UnmountCommonVPK (169 B)
// ============================================================================

// @decomp va=0x14031c3b0 symbol=NetSlots_ResetAllCounters status=cleaned name=NetSlots_ResetAllCounters subsys=network
extern "C" DECOMP_NOINLINE void NetSlots_ResetAllCounters()
{
    for (int32 i = 0; i < 20; ++i)
    {
        g_NetSlots[i].m_nB = 0;
        g_NetSlots[i].m_nA = 0;
    }
}

// @decomp va=0x140330bd0 symbol=Origin_QueryDefaultPresence status=cleaned name=Origin_QueryDefaultPresence subsys=network
extern "C" DECOMP_NOINLINE void Origin_QueryDefaultPresence()
{
    uint64 userId = 0x000000E8E3EA0F8Eull;
    uint64 reqHandle;
    Origin_QueryFriends(Origin_GetSDKHandle(), &userId, 1, 30000);
    Origin_RequestPresence(Origin_GetSDKHandle(), &userId, 1, &g_pOriginPresenceCb, 0, 10000, &reqHandle);
    Origin_CleanupQuery(Origin_GetSDKHandle(), &userId, 1);
}

// @decomp va=0x140330cc0 symbol=Origin_SendDefaultInvite status=cleaned name=Origin_SendDefaultInvite subsys=network
extern "C" DECOMP_NOINLINE void Origin_SendDefaultInvite()
{
    uint64 id = _strtoui64("1000256180110", NULL, 0);
    Origin_SendInvite(Origin_GetSDKHandle(), id, 30000, &g_pOriginInviteCb, 0);
}

// @decomp va=0x14028e890 symbol=CClientState_ProcessUserMessage status=cleaned name=CClientState::ProcessUserMessage subsys=network
extern "C" DECOMP_NOINLINE bool CClientState_ProcessUserMessage(const uint8* self, UserMessageMsg* msg)
{
    if (*reinterpret_cast<const int32*>(self + 0x88) < 2)
        return false;

    uint8 buf[0x1FF];
    memset(buf, 0, sizeof(buf));
    BfReadUserMsg reader;
    reader.m_pszDebugName = "UserMessage(read)";
    reader.m_nDataBytes = sizeof(buf);
    reader.m_nDataBits = sizeof(buf) * 8;
    reader.m_pCur = buf;
    reader.m_bOverflow = 0;
    reader.m_pData = buf;
    reader.m_pDataEnd = buf + sizeof(buf);
    BfRead_StartReading(&reader, 0);

    BfRead_ReadBits(msg->m_BitBuf, buf, msg->m_nDataBits);

    int64 bytes = (int64)(msg->m_nDataBits + 7) >> 3;
    reader.m_bOverflow = 0;
    reader.m_pCur = buf;
    reader.m_pData = buf;
    reader.m_nDataBytes = bytes;
    reader.m_nDataBits = bytes * 8;
    reader.m_pDataEnd = buf + bytes;
    BfRead_StartReading(&reader, 0);

    return g_pClientDLL->DispatchUserMessage(msg->m_nType, &reader) != false;
}

// @decomp va=0x1402d00f0 symbol=Net_GetSignonStateName status=cleaned name=Net_GetSignonStateName subsys=network
extern "C" DECOMP_NOINLINE const char* Net_GetSignonStateName(int32 state)
{
    switch (state)
    {
    case 0: return "SIGNONSTATE_NONE";
    case 1: return "SIGNONSTATE_CHALLENGE";
    case 2: return "SIGNONSTATE_CONNECTED";
    case 3: return "SIGNONSTATE_NEW";
    case 4: return "SIGNONSTATE_PRESPAWN";
    case 5: return "SIGNONSTATE_GETTINGDATA";
    case 6: return "SIGNONSTATE_SPAWN";
    case 7: return "SIGNONSTATE_FIRSTSNAP";
    case 8: return "SIGNONSTATE_FULL";
    case 9: return "SIGNONSTATE_CHANGELEVEL";
    default:
        Error("Invalid sign on state: %d\n", state);
        return "???";
    }
}

// @decomp va=0x14034c200 symbol=NetRelay_GetPeerInfo status=cleaned name=NetRelay_GetPeerInfo subsys=network
extern "C" DECOMP_NOINLINE bool NetRelay_GetPeerInfo(int32 idx, NetRelayInfoBlock* out)
{
    AcquireSRWLockExclusive(g_NetRelayLock);
    if (idx >= g_nNetRelayPeerCount)
    {
        ReleaseSRWLockExclusive(g_NetRelayLock);
        return false;
    }
    *out = *g_pNetRelayPeers[idx];
    ReleaseSRWLockExclusive(g_NetRelayLock);
    return true;
}

// @decomp va=0x1402ca510 symbol=TextureList_CompareSize status=cleaned name=TextureList_CompareSize subsys=network
extern "C" DECOMP_NOINLINE int32 TextureList_CompareSize(void* unused, void** a, void** b)
{
    const char* s1 = KV_GetString(*a, "Size", "");
    const char* s2 = KV_GetString(*b, "Size", "");
    int32 v1 = V_atoi(s1);
    int32 v2 = V_atoi(s2);
    if (v1 < v2)
        return 1;
    return (v1 <= v2) ? 0 : -1;
}

// @decomp va=0x14034bff0 symbol=NetRelay_ClearPeerTable status=cleaned name=NetRelay_ClearPeerTable subsys=network
extern "C" DECOMP_NOINLINE void NetRelay_ClearPeerTable()
{
    AcquireSRWLockExclusive(g_NetRelayLock);
    g_nNetRelayPeerCount = 0;
    memset(g_NetRelayHeader, 0, sizeof(g_NetRelayHeader));
    memset(g_NetRelayPeerTable, 0, sizeof(g_NetRelayPeerTable));
    for (uint32 i = 0; i < 0x800; ++i)
        g_NetRelayPeerTable[i].m_nIndex = i;
    ReleaseSRWLockExclusive(g_NetRelayLock);
}

// @decomp va=0x14035d7b0 symbol=PData_AllocItemDefs status=cleaned name=PData_AllocItemDefs subsys=network
extern "C" DECOMP_NOINLINE PDataItemDef48* PData_AllocItemDefs(PDataTableRaw* tbl, uint64 count)
{
    uint64 cur = tbl->m_nCount;
    if (cur + count > 2000)
    {
        Error("Hit PDATA_MAX_ITEMS_DEFS limit of %llu items.", 2000ull);
        cur = tbl->m_nCount;
    }
    tbl->m_nCount = cur + count;
    return &tbl->m_Items[cur];
}

// ============================================================================
// New Zero-Branch & Single-Branch Network Functions
// ============================================================================

// @decomp va=0x140314e80 symbol=CVEngineServer_GetClientNetChan status=cleaned name=CVEngineServer::GetClientNetChan subsys=network
extern "C" DECOMP_NOINLINE void* CVEngineServer_GetClientNetChan(void* self, int32 slot)
{
    uint8* ch = *reinterpret_cast<uint8**>(g_ServerClientsBase + (int64)slot * 0x4A4C0 - 0x4A4C0);
    return NetChan_GetPeer(ch + 0x1AB0, 0);
}

// @decomp va=0x1403081a0 symbol=CClient_ProcessVoiceInit status=cleaned name=CClient::ProcessVoiceInit subsys=network
extern "C" DECOMP_NOINLINE bool CClient_ProcessVoiceInit(uint8* self, uint8* msg)
{
    g_pVoiceMgr->OnVoiceInit(*reinterpret_cast<uint16*>(self + 0x0C), *reinterpret_cast<void**>(msg + 0x18));
    return true;
}

// @decomp va=0x140315f40 symbol=CVEngineServer_GetPDataTable status=cleaned name=CVEngineServer::GetPDataTable subsys=network
extern "C" DECOMP_NOINLINE void* CVEngineServer_GetPDataTable(void* self, void* unused, uint64 idx)
{
    uint8* entry = *reinterpret_cast<uint8**>(g_PDataGlobalBase + (idx << 5) + 0x22CB8);
    uint64 slot = *reinterpret_cast<uint64*>(entry + 0x28);
    return *reinterpret_cast<void**>(g_PDataGlobalBase + slot * 40 + 0x20728);
}

// @decomp va=0x1403154f0 symbol=CVEngineServer_SetAllowVoice status=cleaned name=CVEngineServer::SetAllowVoice subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_SetAllowVoice(void* self, uint8 bAllow)
{
    g_bServerAllowVoice = bAllow;
    if (bAllow)
        g_pVoiceAllowObj->SetAllowVoice(1);
}


// ============================================================================
// Batch A — High-Yield Network Call Chains, Comparators & Switches (subsys=network)
// ============================================================================

class IBaseFileSystemNetSnap
{
public:
    virtual void v0() = 0;
    virtual int32 Write(const void* buf, int64 size, void* fh) = 0;                                   // +0x08
    virtual void* Open(const char* name, const char* mode, const char* pathId, uint32 flags) = 0;     // +0x10
    virtual void Close(void* fh) = 0;                                                                 // +0x18
};

class IFullFileSystemNetSnap
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0;
    virtual void CreateDirHierarchy(const char* path, const char* pathId) = 0;                        // +0xB0
};

class IStringTableAddNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual int32 AddString(bool bIsServer, const char* value, int32 length, const void* userdata) = 0; // +0x40
};

class INetResMgr
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void* Load(const char* name) = 0;    // +0x40
    virtual void  AddRef(const char* name) = 0;  // +0x48
};

class INetNotifyObj
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual void OnChanged(int32 a, int32 b) = 0; // +0x58
};

struct NetStrEntry16
{
    uint32 m_nFlags;
    uint32 m_pad04;
    void*  m_pVal;
};
static_assert(sizeof(NetStrEntry16) == 16, "NetStrEntry16");

struct NetBufTableRaw
{
    uint8  m_pad00[0x235E0];
    void*  m_pChans[13];     // +0x235E0
    void*  m_pBanks[26];     // +0x23648
};

struct NetSrvSortEntry
{
    uint8  m_pad00[0x08];
    int32  m_nVal8;          // +0x08
    char   m_szName[0x85];   // +0x0C
    uint8  m_bFlag91;        // +0x91
    uint8  m_bFlag92;        // +0x92
    uint8  m_pad93[5];
    int32  m_nPrio;          // +0x98
    uint8  m_pad9C[0x0C];
    int64  m_nKeyA8;         // +0xA8
};

class IKeyValuesTile
{
public:
    virtual void v0() = 0; virtual void v1() = 0;
    virtual void* GetPtr10(const char* key) = 0;                   // +0x10
    virtual int32 GetInt18(const char* key, bool defVal) = 0;      // +0x18
};

class ITileViewPanelNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0;
    virtual bool IsFlagD8() = 0;                                   // +0xD8
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0;
    virtual void SetBgColor210(uint32 clr) = 0;                    // +0x210
    virtual void v67() = 0; virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0;
    virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0;
    virtual void SetBorder250(void* b) = 0;                        // +0x250
    virtual void v75() = 0; virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0;
    virtual void v79() = 0; virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0;
    virtual void v83() = 0; virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0;
    virtual void v87() = 0; virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0;
    virtual void v91() = 0; virtual void v92() = 0;
    virtual uint32* GetSchemeColor2E8(uint32* out, const char* name, IKeyValuesTile* kv) = 0; // +0x2E8
    virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0; virtual void v97() = 0;
    virtual void v98() = 0; virtual void v99() = 0; virtual void v100() = 0; virtual void v101() = 0;
    virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0; virtual void v105() = 0;
    virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0; virtual void v109() = 0;
    virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0; virtual void v113() = 0;
    virtual void v114() = 0; virtual void v115() = 0; virtual void v116() = 0; virtual void v117() = 0;
    virtual void v118() = 0; virtual void v119() = 0; virtual void v120() = 0; virtual void v121() = 0;
    virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0; virtual void v125() = 0;
    virtual void v126() = 0; virtual void v127() = 0; virtual void v128() = 0; virtual void v129() = 0;
    virtual void v130() = 0; virtual void v131() = 0; virtual void v132() = 0; virtual void v133() = 0;
    virtual void v134() = 0; virtual void v135() = 0; virtual void v136() = 0; virtual void v137() = 0;
    virtual void v138() = 0; virtual void v139() = 0; virtual void v140() = 0; virtual void v141() = 0;
    virtual void v142() = 0; virtual void v143() = 0; virtual void v144() = 0; virtual void v145() = 0;
    virtual void v146() = 0; virtual void v147() = 0; virtual void v148() = 0; virtual void v149() = 0;
    virtual void v150() = 0; virtual void v151() = 0; virtual void v152() = 0; virtual void v153() = 0;
    virtual void v154() = 0; virtual void v155() = 0; virtual void v156() = 0; virtual void v157() = 0;
    virtual void v158() = 0; virtual void v159() = 0; virtual void v160() = 0; virtual void v161() = 0;
    virtual void v162() = 0; virtual void v163() = 0; virtual void v164() = 0; virtual void v165() = 0;
    virtual void v166() = 0; virtual void v167() = 0; virtual void v168() = 0; virtual void v169() = 0;
    virtual void v170() = 0; virtual void v171() = 0; virtual void v172() = 0; virtual void v173() = 0;
    virtual void v174() = 0; virtual void v175() = 0; virtual void v176() = 0; virtual void v177() = 0;
    virtual void v178() = 0; virtual void v179() = 0; virtual void v180() = 0; virtual void v181() = 0;
    virtual void v182() = 0; virtual void v183() = 0; virtual void v184() = 0; virtual void v185() = 0;
    virtual void v186() = 0; virtual void v187() = 0; virtual void v188() = 0; virtual void v189() = 0;
    virtual void v190() = 0; virtual void v191() = 0; virtual void v192() = 0; virtual void v193() = 0;
    virtual void v194() = 0; virtual void v195() = 0; virtual void v196() = 0; virtual void v197() = 0;
    virtual void v198() = 0; virtual void v199() = 0; virtual void v200() = 0; virtual void v201() = 0;
    virtual void v202() = 0; virtual void v203() = 0; virtual void v204() = 0; virtual void v205() = 0;
    virtual void v206() = 0; virtual void v207() = 0; virtual void v208() = 0; virtual void v209() = 0;
    virtual void v210() = 0; virtual void v211() = 0; virtual void v212() = 0; virtual void v213() = 0;
    virtual void v214() = 0; virtual void v215() = 0; virtual void v216() = 0; virtual void v217() = 0;
    virtual void v218() = 0; virtual void v219() = 0; virtual void v220() = 0; virtual void v221() = 0;
    virtual void v222() = 0; virtual void v223() = 0; virtual void v224() = 0; virtual void v225() = 0;
    virtual void v226() = 0; virtual void v227() = 0; virtual void v228() = 0; virtual void v229() = 0;
    virtual void v230() = 0; virtual void v231() = 0; virtual void v232() = 0; virtual void v233() = 0;
    virtual void v234() = 0; virtual void v235() = 0; virtual void v236() = 0; virtual void v237() = 0;
    virtual void v238() = 0;
    virtual void SetPropVal778(int32 v) = 0;                       // +0x778
};

class IRenderTexEdPanelNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0;
    virtual bool IsFlagD8() = 0;                                   // +0xD8
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0;
    virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0;
    virtual void v144() = 0; virtual void v145() = 0; virtual void v146() = 0; virtual void v147() = 0;
    virtual void v148() = 0; virtual void v149() = 0; virtual void v150() = 0; virtual void v151() = 0;
    virtual void v152() = 0; virtual void v153() = 0; virtual void v154() = 0; virtual void v155() = 0;
    virtual void v156() = 0; virtual void v157() = 0; virtual void v158() = 0; virtual void v159() = 0;
    virtual void v160() = 0; virtual void v161() = 0; virtual void v162() = 0; virtual void v163() = 0;
    virtual void v164() = 0; virtual void v165() = 0; virtual void v166() = 0; virtual void v167() = 0;
    virtual void v168() = 0; virtual void v169() = 0; virtual void v170() = 0; virtual void v171() = 0;
    virtual void v172() = 0; virtual void v173() = 0; virtual void v174() = 0; virtual void v175() = 0;
    virtual void v176() = 0; virtual void v177() = 0; virtual void v178() = 0; virtual void v179() = 0;
    virtual void v180() = 0; virtual void v181() = 0; virtual void v182() = 0; virtual void v183() = 0;
    virtual void v184() = 0; virtual void v185() = 0; virtual void v186() = 0; virtual void v187() = 0;
    virtual void v188() = 0; virtual void v189() = 0; virtual void v190() = 0; virtual void v191() = 0;
    virtual void v192() = 0; virtual void v193() = 0; virtual void v194() = 0; virtual void v195() = 0;
    virtual void v196() = 0; virtual void v197() = 0; virtual void v198() = 0; virtual void v199() = 0;
    virtual void v200() = 0; virtual void v201() = 0; virtual void v202() = 0; virtual void v203() = 0;
    virtual void v204() = 0; virtual void v205() = 0; virtual void v206() = 0; virtual void v207() = 0;
    virtual void v208() = 0; virtual void v209() = 0; virtual void v210() = 0; virtual void v211() = 0;
    virtual void v212() = 0; virtual void v213() = 0; virtual void v214() = 0; virtual void v215() = 0;
    virtual void v216() = 0; virtual void v217() = 0; virtual void v218() = 0; virtual void v219() = 0;
    virtual void v220() = 0; virtual void v221() = 0; virtual void v222() = 0; virtual void v223() = 0;
    virtual void v224() = 0; virtual void v225() = 0; virtual void v226() = 0; virtual void v227() = 0;
    virtual void v228() = 0; virtual void v229() = 0; virtual void v230() = 0; virtual void v231() = 0;
    virtual void v232() = 0; virtual void v233() = 0; virtual void v234() = 0; virtual void v235() = 0;
    virtual void v236() = 0; virtual void v237() = 0; virtual void v238() = 0; virtual void v239() = 0;
    virtual void v240() = 0; virtual void v241() = 0; virtual void v242() = 0; virtual void v243() = 0;
    virtual void v244() = 0; virtual void v245() = 0; virtual void v246() = 0; virtual void v247() = 0;
    virtual void v248() = 0; virtual void v249() = 0; virtual void v250() = 0; virtual void v251() = 0;
    virtual void v252() = 0; virtual void v253() = 0; virtual void v254() = 0; virtual void v255() = 0;
    virtual void v256() = 0; virtual void v257() = 0; virtual void v258() = 0; virtual void v259() = 0;
    virtual void v260() = 0; virtual void v261() = 0; virtual void v262() = 0; virtual void v263() = 0;
    virtual void v264() = 0; virtual void v265() = 0; virtual void v266() = 0; virtual void v267() = 0;
    virtual void v268() = 0; virtual void v269() = 0; virtual void v270() = 0; virtual void v271() = 0;
    virtual void v272() = 0; virtual void v273() = 0; virtual void v274() = 0; virtual void v275() = 0;
    virtual void v276() = 0; virtual void v277() = 0; virtual void v278() = 0; virtual void v279() = 0;
    virtual void v280() = 0; virtual void v281() = 0; virtual void v282() = 0; virtual void v283() = 0;
    virtual void v284() = 0; virtual void v285() = 0; virtual void v286() = 0; virtual void v287() = 0;
    virtual void v288() = 0; virtual void v289() = 0; virtual void v290() = 0; virtual void v291() = 0;
    virtual void v292() = 0; virtual void v293() = 0; virtual void v294() = 0; virtual void v295() = 0;
    virtual void v296() = 0; virtual void v297() = 0; virtual void v298() = 0; virtual void v299() = 0;
    virtual void v300() = 0; virtual void v301() = 0; virtual void v302() = 0; virtual void v303() = 0;
    virtual void v304() = 0; virtual void v305() = 0; virtual void v306() = 0;
    virtual void SetPropVal998(int32 v) = 0;                       // +0x998
};

class IDemoRecCheck
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0;
    virtual bool IsRecording() = 0; // +0x90
};

class ISvcMsgNamed
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0;
    virtual const char* GetName() = 0; // +0x48
};

struct SvcPersistDefMsg
{
    ISvcMsgNamed* m_vtable_dummy;
    uint8  m_pad08[0x18];
    uint64 m_nDefHash;  // +0x20
    uint64 m_pad28;
    uint64 m_nSize;     // +0x30
};

struct PDataTypeInfoNet
{
    uint64 m_pad00;
    int32  m_nKind; // +0x08
};

struct PDataFieldDesc32
{
    PDataTypeInfoNet* m_pType;  // +0x00
    int64             m_nOff;   // +0x08
    uint64            m_pad10;
    uint64            m_pad18;
};
static_assert(sizeof(PDataFieldDesc32) == 32, "PDataFieldDesc32");

class IEngineVGuiReplay
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void SetEnabled(int32 v) = 0; // +0x80
};

class IReplayPanelNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0;
    virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0;
    virtual void v144() = 0; virtual void v145() = 0; virtual void v146() = 0; virtual void v147() = 0;
    virtual void v148() = 0; virtual void v149() = 0; virtual void v150() = 0; virtual void v151() = 0;
    virtual void v152() = 0; virtual void v153() = 0; virtual void v154() = 0; virtual void v155() = 0;
    virtual void v156() = 0; virtual void v157() = 0; virtual void v158() = 0; virtual void v159() = 0;
    virtual void v160() = 0; virtual void v161() = 0; virtual void v162() = 0; virtual void v163() = 0;
    virtual void v164() = 0; virtual void v165() = 0; virtual void v166() = 0; virtual void v167() = 0;
    virtual void v168() = 0; virtual void v169() = 0; virtual void v170() = 0; virtual void v171() = 0;
    virtual void v172() = 0; virtual void v173() = 0; virtual void v174() = 0; virtual void v175() = 0;
    virtual void v176() = 0; virtual void v177() = 0; virtual void v178() = 0; virtual void v179() = 0;
    virtual void v180() = 0; virtual void v181() = 0; virtual void v182() = 0; virtual void v183() = 0;
    virtual void v184() = 0; virtual void v185() = 0; virtual void v186() = 0; virtual void v187() = 0;
    virtual void v188() = 0; virtual void v189() = 0; virtual void v190() = 0; virtual void v191() = 0;
    virtual void v192() = 0; virtual void v193() = 0; virtual void v194() = 0; virtual void v195() = 0;
    virtual void v196() = 0; virtual void v197() = 0; virtual void v198() = 0; virtual void v199() = 0;
    virtual void v200() = 0; virtual void v201() = 0; virtual void v202() = 0; virtual void v203() = 0;
    virtual void v204() = 0; virtual void v205() = 0; virtual void v206() = 0; virtual void v207() = 0;
    virtual void v208() = 0; virtual void v209() = 0; virtual void v210() = 0; virtual void v211() = 0;
    virtual void v212() = 0; virtual void v213() = 0; virtual void v214() = 0; virtual void v215() = 0;
    virtual void v216() = 0; virtual void v217() = 0; virtual void v218() = 0; virtual void v219() = 0;
    virtual void v220() = 0; virtual void v221() = 0; virtual void v222() = 0; virtual void v223() = 0;
    virtual void v224() = 0; virtual void v225() = 0; virtual void v226() = 0; virtual void v227() = 0;
    virtual void v228() = 0; virtual void v229() = 0; virtual void v230() = 0; virtual void v231() = 0;
    virtual void v232() = 0; virtual void v233() = 0; virtual void v234() = 0; virtual void v235() = 0;
    virtual void v236() = 0; virtual void v237() = 0; virtual void v238() = 0; virtual void v239() = 0;
    virtual void v240() = 0; virtual void v241() = 0; virtual void v242() = 0; virtual void v243() = 0;
    virtual void v244() = 0; virtual void v245() = 0; virtual void v246() = 0; virtual void v247() = 0;
    virtual void v248() = 0; virtual void v249() = 0; virtual void v250() = 0; virtual void v251() = 0;
    virtual void v252() = 0; virtual void v253() = 0; virtual void v254() = 0; virtual void v255() = 0;
    virtual void v256() = 0; virtual void v257() = 0; virtual void v258() = 0; virtual void v259() = 0;
    virtual void v260() = 0; virtual void v261() = 0; virtual void v262() = 0;
    virtual void Clear838() = 0; // +0x838
    virtual void v264() = 0; virtual void v265() = 0; virtual void v266() = 0; virtual void v267() = 0;
    virtual void v268() = 0; virtual void v269() = 0; virtual void v270() = 0;
    virtual void Reset878() = 0; // +0x878
};

struct ReplaySubRootNet
{
    uint8            m_pad00[0x2C8];
    IReplayPanelNet* m_pPanel2; // +0x2C8
};

struct ReplayRootNet
{
    uint8             m_pad00[0x3B8];
    IReplayPanelNet*  m_pPanel1; // +0x3B8
    ReplaySubRootNet* m_pSub;    // +0x3C0
};

struct NetFlushStreamObj
{
    uint8 m_pad00[0x258];
    void (__fastcall* m_pfnFlush0)(NetFlushStreamObj*); // +0x258
    void (__fastcall* m_pfnFlush1)(NetFlushStreamObj*); // +0x260
    void (__fastcall* m_pfnFlush2)(NetFlushStreamObj*); // +0x268
    void (__fastcall* m_pfnFlush3)(NetFlushStreamObj*); // +0x270
    uint8  m_pad278[0x74];
    uint32 m_nCnt0; // +0x2EC
    uint32 m_nCnt1; // +0x2F0
    uint32 m_nCnt2; // +0x2F4
    uint32 m_nCnt3; // +0x2F8
};

extern "C" bool __fastcall NetSnap_IsReady();
extern "C" void __fastcall NetSnap_Warn(const char* fmt, const char* arg);
extern "C" int32 g_nNetSnapBits;
extern "C" void* g_pNetSnapBitsData;
extern "C" int32 g_nNetSnapProtocol;
extern "C" IFullFileSystemNetSnap* g_pFullFsNetSnap;
extern "C" void __fastcall NetSchema_EmitLeaf(void* out);
extern "C" uint8 g_NetResMgrObjRaw[16];
extern "C" uint8 g_NetNotifyObjRaw[16];
extern "C" void __fastcall NetBuf_Prepare(uint16 ch, uint8 bank);
extern "C" void __fastcall NetBuf_Sync();
extern "C" NetBufTableRaw g_NetBufTable;
extern "C" uint32 (__fastcall* g_pfnNetBufGetSize)(uint16 ch, uint8 bank);
extern "C" void (__fastcall* g_pfnNetBufSend)(void* chan, int32 cmd, uint32 sz);
extern "C" void __fastcall NetBuf_Commit(uint16 ch, void* ptr, uint32 z, uint16 count);
extern "C" void __fastcall NetBuf_Finish(uint16 ch);
extern "C" int32 __fastcall V_stricmp_net(const char* a, const char* b);
extern "C" void __fastcall TileViewBase_ApplySettings(ITileViewPanelNet* self, IKeyValuesTile* kv);
extern "C" void __fastcall RenderTexEdBase_ApplySettings(IRenderTexEdPanelNet* self, IKeyValuesTile* kv);
extern "C" IDemoRecCheck* g_pDemoRecorder;
extern "C" uint8 g_bDemoPaused;
extern "C" struct { uint8 pad[0x6C]; int32 m_nInt; }* g_pDemoRateCvar;
extern "C" int32 __fastcall Net_GetDemoInterval();
extern "C" int32 g_nDemoTickCount;
extern "C" float g_flDemoTickInterval;
extern "C" double g_dDemoNextTime;
extern "C" double g_dDemoTime;
extern "C" double g_dDemoLimit;
extern "C" int32 __fastcall V_snprintf_net(char* dst, int64 maxLen, const char* fmt, ...);
extern "C" char g_szSvcMsgToStringBuf[0x1000];
extern "C" PDataFieldDesc32 g_PDataFieldDescs[256];
extern "C" const char* __fastcall V_strrchr_net(const char* s, int32 c);
extern "C" char* __fastcall V_strncpy_net(char* dst, const char* src, int64 n);
extern "C" char* __fastcall V_strchr_net(char* s, int32 c);
extern "C" void* g_pPlaylistObj;
extern "C" void* g_pPlaylistCtx;
extern "C" const char* __fastcall Playlist_GetVarNet(void* pl, void* ctx, const char* name, bool defVal);
extern "C" IEngineVGuiReplay* g_pEngineVGuiReplay;
extern "C" uint8 g_bReplayDisabled;
extern "C" ReplayRootNet* g_pReplayRoot;
extern "C" int32 g_nReplayState;
extern "C" int32 g_nReplayFlag;
extern "C" void __fastcall ReplayPanel_ResetState(IReplayPanelNet* p, int32 a, int32 b);

// @decomp va=0x1402c3e20 symbol=TileViewPanelEx_ApplySettings status=cleaned name=vgui::TileViewPanelEx::ApplySettings subsys=network
extern "C" DECOMP_NOINLINE void TileViewPanelEx_ApplySettings(ITileViewPanelNet* self, IKeyValuesTile* kv)
{
    TileViewBase_ApplySettings(self, kv);
    {
        uint32 clrTmp;
        self->SetBgColor210(*self->GetSchemeColor2E8(&clrTmp, "ListPanel.BgColor", kv));
    }
    self->SetBorder250(kv->GetPtr10("ButtonDepressedBorder"));
    self->SetPropVal778(kv->GetInt18("Default", self->IsFlagD8()));
}

// @decomp va=0x1402cdb20 symbol=Net_ResetReplayUI status=cleaned name=Net_ResetReplayUI subsys=network
extern "C" DECOMP_NOINLINE void Net_ResetReplayUI()
{
    g_pEngineVGuiReplay->SetEnabled(1);
    ReplayRootNet* root = g_pReplayRoot;
    g_nReplayState = 1;
    if (!g_bReplayDisabled)
    {
        IReplayPanelNet* p1 = root->m_pPanel1;
        if (p1)
            p1->Reset878();
        IReplayPanelNet* p2 = root->m_pSub->m_pPanel2;
        if (p2)
        {
            p2->Clear838();
            ReplayPanel_ResetState(p2, 0, 0);
        }
    }
    g_nReplayFlag = 0;
}

// @decomp va=0x1402c7e20 symbol=CRenderTextureEditor_ApplySettings status=cleaned name=CRenderTextureEditor::ApplySettings subsys=network
extern "C" DECOMP_NOINLINE void CRenderTextureEditor_ApplySettings(IRenderTexEdPanelNet* self, IKeyValuesTile* kv)
{
    RenderTexEdBase_ApplySettings(self, kv);
    self->SetPropVal998(kv->GetInt18("Default", self->IsFlagD8()));
}


// ============================================================================
// Batch E — Zero-Saved-Reg Network Getters, Helpers & Thunks (subsys=network)
// ============================================================================

struct BatchE_SplitSlot
{
    uint8 m_bActive;
    uint8 m_pad01[0x34A27];
};
static_assert(sizeof(BatchE_SplitSlot) == 0x34A28, "BatchE_SplitSlot");

class IBatchE_VCall48
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0;
    virtual int32 GetId48() = 0; // +0x48
};

class IBatchE_ClientV15
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void Send148(uint16 cl, int32 a, int32 b, int32 c, int32 d) = 0; // +0x148
    virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0; virtual void v45() = 0;
    virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0; virtual void v49() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void OnCmd1B8(int32 cl, const char* cmd, bool bFlag) = 0;        // +0x1B8
};

class IBatchE_CvarSinkE8
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void SetFlagE8(int32 mask) = 0; // +0xE8
};

class IBatchE_SvCheck88
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0;
    virtual bool Check88(const char* name, int32 zero) = 0; // +0x88
};

extern "C" uint8 g_BatchE_ClientsBase[128 * 0x4A4C0];
extern "C" char g_szBatchE_MapName[0x40];
extern "C" int32 g_nBatchE_MapState;
extern "C" uint8 g_bBatchE_MapFlag;
extern "C" int32 g_nBatchE_DemoMode;
extern "C" struct { uint8 pad[0x68]; float m_flVal; }* g_pBatchE_DemoCvarA;
extern "C" struct { uint8 pad[0x68]; float m_flVal; }* g_pBatchE_DemoCvarB;
extern "C" float g_flBatchE_TickInterval;
extern "C" int64 g_BatchE_PDataOffs[256 * 4];
extern "C" int32 g_nBatchE_MaxClients;
extern "C" void* g_BatchE_BotFlags[256];
extern "C" void __fastcall BatchE_WriteDeltaSnap(void* self, void* frame, void* snap, int32 z);
extern "C" uint64 g_nBatchE_EntHandle;
extern "C" uint64 g_BatchE_EntTable[4096 * 8];
extern "C" void __fastcall BatchE_DestroyEnt(uint64 handle, int32 z, int64 neg1);
extern "C" struct { uint8 pad[0x6C]; int32 m_nVal; }* g_pBatchE_DeltaCvar;
extern "C" uint32 __fastcall BatchE_Strtoul(const char* s, char** endp, int32 base);
extern "C" int32 g_nBatchE_SvState;
extern "C" uint8 g_bBatchE_SvFlagA;
extern "C" uint8 g_bBatchE_SvFlagB;
extern "C" void __fastcall BatchE_HandleClientCustom(void* a, void* b);
extern "C" IBatchE_VCall48* g_pBatchE_VCallObj;
extern "C" uint8 g_BatchE_EntPoolA[0x201 * 0x578];
extern "C" uint8 g_BatchE_EntPoolB[0x201 * 0x10];
extern "C" int32 g_nBatchE_MatchActive;
extern "C" uint8 g_bBatchE_MatchReady;
extern "C" uint8 g_BatchE_MatchObj[0x100];
extern "C" void __fastcall BatchE_MatchStop(void* obj, int32 z);
extern "C" int32 g_nBatchE_MatchFlag;
extern "C" int32 g_nBatchE_SplitMax;
extern "C" IBatchE_ClientV15* g_pBatchE_ClientV15;
extern "C" uint8 g_BatchE_FallbackCvar[0x80];
extern "C" IBatchE_CvarSinkE8* g_pBatchE_CvarSink;
extern "C" void __fastcall BatchE_ClientDisconnect(void* cl, int32 code);
extern "C" int32 __fastcall BatchE_Atoi(const char* s);
extern "C" void __fastcall BatchE_ExecCmdA(int32 id);
extern "C" void __fastcall BatchE_ExecCmdB(int32 id);
extern "C" float __cdecl BatchE_Floorf(float x);
extern "C" void __fastcall BatchE_SchemaProcess(void* buf, void* a, void* b, int32 c, void* d, int32 e);
extern "C" int32 (__fastcall* g_pfnBatchE_ModLoad)(int32 flags, uint16 port, void* arg, int32 z, uint16 opt);
extern "C" char g_szBatchE_HostName[64];
extern "C" int32 g_nBatchE_HostPort;
extern "C" void __fastcall BatchE_SendPacket(void* pkt);
extern "C" void* g_pBatchE_SvCmdCtx;
extern "C" void __fastcall BatchE_SvCmdFinish(int32 cmpRes, void* ctx);
extern "C" uint8* __fastcall BatchE_SplitGetSlot(void* self, int32 a, int32 b);
extern "C" bool __fastcall BatchE_CheckFlagFn();
extern "C" uint8 g_bBatchE_RelayToggle;
extern "C" int32 g_nBatchE_HostState;
extern "C" uint8 g_bBatchE_HostActive;
extern "C" uint8 g_bBatchE_HostDirty;
extern "C" uint8 g_BatchE_SvCheckObj[16];
extern "C" void __fastcall BatchE_ReadServerTick(void* buf, void* dst);
extern "C" int32 g_nBatchE_CurrentTick;
extern "C" void* g_pBatchE_ActiveClient;
extern "C" void __fastcall BatchE_Forward116(uint16 a, int32 b, void* c);
extern "C" void __fastcall BatchE_ClientStateDtor(uint8* self, int32 flags);
extern "C" void __fastcall BatchE_ClientDtor(uint8* self, int32 flags);

// @decomp va=0x140315540 symbol=CVEngineServer_CountHumanClients status=cleaned name=CVEngineServer::CountHumanClients subsys=network
extern "C" DECOMP_NOINLINE int32 CVEngineServer_CountHumanClients()
{
    int32 total = g_nBatchE_MaxClients;
    int32 count = 0;
    if (total > 0)
    {
        uint8* p = g_BatchE_ClientsBase;
        uint64 n = static_cast<uint32>(total);
        do
        {
            if (*reinterpret_cast<int32*>(p + 0x39C) >= 2 && g_BatchE_BotFlags[*reinterpret_cast<int16*>(p)] == NULL)
                ++count;
            p += 0x4A4C0;
        } while (--n);
    }
    return count;
}



// ============================================================================
// Batch I — High-Yield Network, Engine & Server Handlers (subsys=network)
// ============================================================================

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

class IBatchI_BaseFS
{
public:
    virtual void v0() = 0;
    virtual int64 Write08(const void* buf, int64 size, void* file) = 0;                       // +0x08
    virtual void* Open10(const char* name, const char* mode, const char* path, int32 z) = 0;  // +0x10
    virtual void Close18(void* file) = 0;                                                     // +0x18
};

class IBatchI_FullFS
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0;
    virtual void CreateDirB0(const char* dir, const char* path) = 0; // +0xB0
};

class IBatchI_EngineState
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void SetState18(int32 s) = 0; // +0x18
    virtual int32 GetState20() = 0;       // +0x20
};

class IBatchI_WinSize180
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual int32* GetBounds180() = 0; // +0x180
};

class IBatchI_VGui450
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0;
    virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void v136() = 0; virtual void v137() = 0;
    virtual void SetBounds450(int32 w, int32 h) = 0; // +0x450
};

class IBatchI_ClientResume98
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0;
    virtual void OnResume98() = 0; // +0x98
};

class IBatchI_InputFocus68
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void SetActive68(void* hwnd, bool bActive) = 0; // +0x68
};

class IBatchI_CheckBtn8F8
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0;
    virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0;
    virtual void v144() = 0; virtual void v145() = 0; virtual void v146() = 0; virtual void v147() = 0;
    virtual void v148() = 0; virtual void v149() = 0; virtual void v150() = 0; virtual void v151() = 0;
    virtual void v152() = 0; virtual void v153() = 0; virtual void v154() = 0; virtual void v155() = 0;
    virtual void v156() = 0; virtual void v157() = 0; virtual void v158() = 0; virtual void v159() = 0;
    virtual void v160() = 0; virtual void v161() = 0; virtual void v162() = 0; virtual void v163() = 0;
    virtual void v164() = 0; virtual void v165() = 0; virtual void v166() = 0; virtual void v167() = 0;
    virtual void v168() = 0; virtual void v169() = 0; virtual void v170() = 0; virtual void v171() = 0;
    virtual void v172() = 0; virtual void v173() = 0; virtual void v174() = 0; virtual void v175() = 0;
    virtual void v176() = 0; virtual void v177() = 0; virtual void v178() = 0; virtual void v179() = 0;
    virtual void v180() = 0; virtual void v181() = 0; virtual void v182() = 0; virtual void v183() = 0;
    virtual void v184() = 0; virtual void v185() = 0; virtual void v186() = 0; virtual void v187() = 0;
    virtual void v188() = 0; virtual void v189() = 0; virtual void v190() = 0; virtual void v191() = 0;
    virtual void v192() = 0; virtual void v193() = 0; virtual void v194() = 0; virtual void v195() = 0;
    virtual void v196() = 0; virtual void v197() = 0; virtual void v198() = 0; virtual void v199() = 0;
    virtual void v200() = 0; virtual void v201() = 0; virtual void v202() = 0; virtual void v203() = 0;
    virtual void v204() = 0; virtual void v205() = 0; virtual void v206() = 0; virtual void v207() = 0;
    virtual void v208() = 0; virtual void v209() = 0; virtual void v210() = 0; virtual void v211() = 0;
    virtual void v212() = 0; virtual void v213() = 0; virtual void v214() = 0; virtual void v215() = 0;
    virtual void v216() = 0; virtual void v217() = 0; virtual void v218() = 0; virtual void v219() = 0;
    virtual void v220() = 0; virtual void v221() = 0; virtual void v222() = 0; virtual void v223() = 0;
    virtual void v224() = 0; virtual void v225() = 0; virtual void v226() = 0; virtual void v227() = 0;
    virtual void v228() = 0; virtual void v229() = 0; virtual void v230() = 0; virtual void v231() = 0;
    virtual void v232() = 0; virtual void v233() = 0; virtual void v234() = 0; virtual void v235() = 0;
    virtual void v236() = 0; virtual void v237() = 0; virtual void v238() = 0; virtual void v239() = 0;
    virtual void v240() = 0; virtual void v241() = 0; virtual void v242() = 0; virtual void v243() = 0;
    virtual void v244() = 0; virtual void v245() = 0; virtual void v246() = 0; virtual void v247() = 0;
    virtual void v248() = 0; virtual void v249() = 0; virtual void v250() = 0; virtual void v251() = 0;
    virtual void v252() = 0; virtual void v253() = 0; virtual void v254() = 0; virtual void v255() = 0;
    virtual void v256() = 0; virtual void v257() = 0; virtual void v258() = 0; virtual void v259() = 0;
    virtual void v260() = 0; virtual void v261() = 0; virtual void v262() = 0; virtual void v263() = 0;
    virtual void v264() = 0; virtual void v265() = 0; virtual void v266() = 0; virtual void v267() = 0;
    virtual void v268() = 0; virtual void v269() = 0; virtual void v270() = 0; virtual void v271() = 0;
    virtual void v272() = 0; virtual void v273() = 0; virtual void v274() = 0; virtual void v275() = 0;
    virtual void v276() = 0; virtual void v277() = 0; virtual void v278() = 0; virtual void v279() = 0;
    virtual void v280() = 0; virtual void v281() = 0; virtual void v282() = 0; virtual void v283() = 0;
    virtual void v284() = 0; virtual void v285() = 0; virtual void v286() = 0;
    virtual bool IsSelected8F8() = 0; // +0x8F8
};

class IBatchI_TexView28
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Refresh28() = 0; // +0x28
};

class IBatchI_TexPanel240
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void Repaint240(int32 a, int32 b) = 0; // +0x240
};

class IBatchI_UserMsgA0
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual bool GetUserMessageInfoA0(int32 type, char* name, int32 maxLen, int32* pSize) = 0; // +0xA0
};

struct BatchI_SnapReader
{
    void* m_pBase;
    int32 m_nMax;
    int32 m_nOff;
};

struct BatchI_CCommand
{
    int32  m_nMaxLen;
    int32  m_nArgc;
    uint64 m_nArgv0Size;
    uint8  m_Buf[0x600];
};

struct BatchI_RingState
{
    uint8  m_Buf[0x5140];
    int32  m_nMeta;
    int32  m_nPos;
};

extern "C" bool __fastcall BatchI_InitSendTable();
extern "C" void __fastcall BatchI_Warning(const char* fmt, const char* arg);
extern "C" int32 g_nBatchI_STBits;
extern "C" void* g_pBatchI_STData;
extern "C" int32 g_nBatchI_STCrc;
extern "C" uint8* g_pBatchI_FS;
extern "C" void __fastcall BatchI_FnPtrA();
extern "C" void __fastcall BatchI_FnPtrB();
extern "C" uint8 g_BatchI_EntPoolBase[0x100];
extern "C" int32 __fastcall BatchI_DecodeEntity(
    void* fromFrame, int32 toTick, int32 entNum, BatchI_SnapReader* reader,
    void* pCtx, uint8 bFlag, int32* outA, int32 neg1, int64* outHandle, uint8* outChanged, uint8* outB);
extern "C" uint8 g_BatchI_EngineStateRaw[16];
extern "C" void __fastcall BatchI_OnEnterPause();
extern "C" void __fastcall BatchI_OnLeavePause();
extern "C" uint8 g_bBatchI_PauseActive;
extern "C" uint8 g_BatchI_FocusPair[2];
extern "C" uint8 g_bBatchI_ClientLive;
extern "C" IBatchI_WinSize180* g_pBatchI_WinObj;
extern "C" IBatchI_VGui450* g_pBatchI_VGuiObj;
extern "C" void (__fastcall* g_pfnBatchI_ResumeTick)();
extern "C" uint32 __fastcall BatchI_PlatMSTime();
extern "C" uint32 g_nBatchI_ResumeTime;
extern "C" IBatchI_ClientResume98* g_pBatchI_ClientDLL;
extern "C" void __fastcall BatchI_PostResume();
extern "C" IBatchI_InputFocus68* g_pBatchI_InputFocus;
extern "C" void* g_pBatchI_Hwnd;
extern "C" void __fastcall BatchI_BaseOnCommand(void* self, const char* cmd);
extern "C" uint8 g_bBatchI_ThumbWarn;
extern "C" void __fastcall BatchI_CopyPanel(void* p);
extern "C" void __fastcall BatchI_ResetTexList();
extern "C" uint8 g_bBatchI_MsgActive;
extern "C" void __fastcall BatchI_SysError(const char* msg);
extern "C" void* g_pBatchI_ActiveMsg;
extern "C" uint8 g_BatchI_UserMsgObj[0x100];
extern "C" IBatchI_UserMsgA0* g_pBatchI_UserMsgs;
extern "C" int32 g_nBatchI_MsgType;
extern "C" int32 g_nBatchI_MsgBits;
extern "C" void* g_pBatchI_MsgFilter;
extern "C" uint8 g_bBatchI_MsgReliable;
extern "C" int32 g_nBatchI_MsgState;
extern "C" uint64 g_pBatchI_MsgPtr2;
extern "C" int32 g_nBatchI_MsgCount;
extern "C" uint8 g_BatchI_ServerObj[0x100];
extern "C" void __fastcall BatchI_SendFiltered(int32 nBytes, void* msg, void* filter);
extern "C" void __fastcall BatchI_SendAll(void* srv, void* msg, bool bForce, uint8 bReliable);
extern "C" int32 g_nBatchI_RelayState;
extern "C" uint8 g_bBatchI_HbArg;
extern "C" uint64 g_nBatchI_LastHbTime;
extern "C" struct { uint8 pad[0x6C]; int32 m_nVal; }* g_pBatchI_HbCvar;
extern "C" BatchI_RingState g_BatchI_Ring;
extern "C" uint8 g_BatchI_RingCS[40];
extern "C" void __fastcall BatchI_RingFlush();
extern "C" int32 g_nBatchI_DemoIdx;
extern "C" uint8 g_bBatchI_DemoPlaying;
extern "C" char g_BatchI_DemoQueue[32][32];
extern "C" uint8 g_bBatchI_DemoLoop;
extern "C" void __fastcall BatchI_StopDemo(int32 z);
extern "C" uint8 g_BatchI_CmdCS[40];
extern "C" uint8 g_BatchI_CmdBuf[0x100];
extern "C" void __fastcall BatchI_CmdAppend(void* buf, const char* text, int32 z, int32 neg1);
extern "C" int32 g_nBatchI_ServerState;
extern "C" uint8 g_bBatchI_BreakInit;
extern "C" uint8 g_BatchI_BreakTable[256];
extern "C" bool __fastcall BatchI_Tokenize(BatchI_CCommand* cmd, const char* str);
extern "C" void __fastcall BatchI_ClientMarker(int32 slot, int32 tag);
extern "C" void __fastcall BatchI_ClientExec(int32 slot, const char* str, int32 z);
extern "C" int32 g_nBatchI_MaxClients;
extern "C" uint8 g_BatchI_ClientPool[128 * 0x4A4C0];
extern "C" struct { uint8 pad[0x6C]; int32 m_nVal; }* g_pBatchI_NotifyCvar;
extern "C" void __fastcall BatchI_NotifyClient(uint8* cl, int32 level, const char* msg);

// @decomp va=0x1402cc5e0 symbol=CTextureListPanel_OnCommandFilter status=cleaned name=CTextureListPanel::OnCommandFilter subsys=network
extern "C" DECOMP_NOINLINE void CTextureListPanel_OnCommandFilter(uint8* self)
{
    if (V_stricmp_net("FilteringTxt", "Close") == 0)
    {
        BatchI_BaseOnCommand(self, "FilteringTxt");
        return;
    }
    if (V_stricmp_net("FilteringTxt", "Collapse") != 0)
    {
        if (V_stricmp_net("FilteringTxt", "ShowAlpha") == 0)
        {
            bool sel = (*reinterpret_cast<IBatchI_CheckBtn8F8**>(self + 0x3F8))->IsSelected8F8();
            uint8* view = *reinterpret_cast<uint8**>(self + 0x3C0);
            view[0x2D0] = sel;
            reinterpret_cast<IBatchI_TexView28*>(view)->Refresh28();
            return;
        }
        if (V_stricmp_net("FilteringTxt", "ThumbWarnings") == 0)
        {
            g_bBatchI_ThumbWarn = (*reinterpret_cast<IBatchI_CheckBtn8F8**>(self + 0x400))->IsSelected8F8();
            return;
        }
        if (V_stricmp_net("FilteringTxt", "ViewThumbnails") != 0)
        {
            if (V_stricmp_net("FilteringTxt", "CopyToClipboard") == 0)
            {
                BatchI_CopyPanel(*reinterpret_cast<void**>(self + 0x3B8));
                return;
            }
            BatchI_ResetTexList();
        }
    }
    reinterpret_cast<IBatchI_TexPanel240*>(self)->Repaint240(0, 0);
}

// @decomp va=0x14034de00 symbol=NetRelay_SendHeartbeat status=cleaned name=NetRelay_SendHeartbeat subsys=network
extern "C" DECOMP_NOINLINE void NetRelay_SendHeartbeat(uint8 arg)
{
    g_bBatchI_HbArg = arg;
    if (g_nBatchI_RelayState < 2)
        return;
    uint32 now = BatchI_PlatMSTime();
    if (static_cast<int64>(now - g_nBatchI_LastHbTime) < g_pBatchI_HbCvar->m_nVal)
        return;
    g_nBatchI_LastHbTime = now;
    if (g_BatchI_Ring.m_nPos + 0x67 >= 0x4DE)
    {
        AcquireSRWLockExclusive(g_BatchI_RingCS);
        BatchI_RingFlush();
        g_BatchI_Ring.m_nMeta = 0;
        g_BatchI_Ring.m_nPos = 0;
        ReleaseSRWLockExclusive(g_BatchI_RingCS);
    }
    AcquireSRWLockExclusive(g_BatchI_RingCS);
    if (g_BatchI_Ring.m_nPos + 1 < 0x5140)
    {
        g_BatchI_Ring.m_Buf[g_BatchI_Ring.m_nPos] = 0xFF;
        ++g_BatchI_Ring.m_nPos;
    }
    if (g_BatchI_Ring.m_nPos + 1 < 0x5140)
    {
        g_BatchI_Ring.m_Buf[g_BatchI_Ring.m_nPos] = 0x3C;
        ++g_BatchI_Ring.m_nPos;
    }
    if (g_BatchI_Ring.m_nPos + 1 < 0x5140)
    {
        g_BatchI_Ring.m_Buf[g_BatchI_Ring.m_nPos] = arg;
        ++g_BatchI_Ring.m_nPos;
    }
    ReleaseSRWLockExclusive(g_BatchI_RingCS);
}

// @decomp va=0x1402bf650 symbol=Net_AdvanceDemoQueue status=cleaned name=Net_AdvanceDemoQueue subsys=network
extern "C" DECOMP_NOINLINE void Net_AdvanceDemoQueue()
{
    if (g_nBatchI_DemoIdx == -1)
        return;
    if (!g_bBatchI_DemoPlaying)
        BatchI_StopDemo(0);
    int32 idx = g_nBatchI_DemoIdx;
    if (g_BatchI_DemoQueue[idx][0] == '\0' || idx == 32)
    {
        g_nBatchI_DemoIdx = 0;
        if (g_BatchI_DemoQueue[0][0] == '\0')
        {
            g_bBatchI_DemoLoop = 0;
            g_nBatchI_DemoIdx = -1;
            return;
        }
        idx = 0;
    }
    char cmd[0x400];
    V_snprintf_net(cmd, 0x400, "playdemo %s", g_BatchI_DemoQueue[idx]);
    EnterCriticalSection(g_BatchI_CmdCS);
    BatchI_CmdAppend(g_BatchI_CmdBuf, cmd, 0, -1);
    LeaveCriticalSection(g_BatchI_CmdCS);
    ++g_nBatchI_DemoIdx;
}

// @decomp va=0x140313a50 symbol=SV_NotifyClients status=cleaned name=SV_NotifyClients subsys=network
extern "C" DECOMP_NOINLINE void SV_NotifyClients()
{
    for (int32 i = 0; i < g_nBatchI_MaxClients; ++i)
    {
        uint8* cl = g_BatchI_ClientPool + static_cast<int64>(i) * 0x4A4C0;
        if (*reinterpret_cast<int32*>(cl + 0x3B0) >= 2)
        {
            int32 level = (g_pBatchI_NotifyCvar->m_nVal != 0) ? 2 : 1;
            BatchI_NotifyClient(cl, level, "#DISCONNECT_GAMESHUTTINGDOWN");
        }
    }
}
