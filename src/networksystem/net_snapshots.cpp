// Source Engine networksystem: snapshot/relay helpers, CVEngineServer queries, movie capture, and presence updates.
#include "tier0/platform.h"

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);


#include <cstring>
#include <cstdarg>
#include <intrin.h>

#pragma function(memset)
#pragma function(memcpy)
#pragma intrinsic(strlen)


static __forceinline int32 NetInlineStrcmp(const char* a, const char* b)
{
    int32 d;
    while (true)
    {
        uint8 ca = static_cast<uint8>(*a);
        uint8 cb = static_cast<uint8>(*b);
        d = static_cast<int32>(ca) - static_cast<int32>(cb);
        if (d != 0)
            break;
        ++a;
        ++b;
        if (cb == 0)
            break;
    }
    return d;
}

static __forceinline bool NetInlineStrncmpNeq(const char* a, const char* b, int64 n)
{
    while (n > 0)
    {
        uint8 ca = static_cast<uint8>(*a);
        --n;
        if (ca != static_cast<uint8>(*b))
            return true;
        if (ca == 0)
            return false;
        ++a;
        ++b;
    }
    return false;
}

// ============================================================================
// Network Snapshots, BitBuf, DataBlock, BVH & Engine Helpers (network)
// ============================================================================

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

struct NetRelayQueueInfo
{
    int32  m_nReady;
    int32  m_nMode;
    char   m_szHost[0x80];
    char   m_szTag[0x40];
    char   m_szExtra[0x40];
    char   m_szToken[0x200];
    uint16 m_nPort;
};

class IServerDedNet
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void* Lookup40(const char* name) = 0; // +0x40
};

class INetMemAlloc
{
public:
    virtual void v0() = 0;
    virtual void* Alloc08(size_t sz) = 0; // +0x08
};

class IServerEdictReset
{
public:
    virtual void v0() = 0; virtual void v1() = 0;
    virtual void OnFreeEdict10() = 0; // +0x10
};

class ITileScrollBar
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0;
    virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0;
    virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0;
    virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0;
    virtual void v37() = 0; virtual void v38() = 0;
    virtual bool IsVisible138() = 0; // +0x138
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
    virtual void v236() = 0; virtual void v237() = 0; virtual void v238() = 0;
    virtual void SetValue778(int32 v) = 0; // +0x778
    virtual int32 GetValue780() = 0;       // +0x780
};

class IClientEntNotify
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0;
    virtual void OnNotifyB0() = 0; // +0xB0
};

class IClientEntList
{
public:
    virtual void v0() = 0;
    virtual IClientEntNotify* GetEnt08(int32 idx) = 0; // +0x08
};

class IClientEntLock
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
    virtual void v52() = 0;
    virtual void Lock1A8() = 0;   // +0x1A8
    virtual void Unlock1B0() = 0; // +0x1B0
};

// ============================================================================
// External Globals & Functions
// ============================================================================

extern "C" NetRelayQueueInfo g_NetRelayQueue;
extern "C" uint8 g_ServerDedGlobal[16];
extern "C" uint8 g_ServerClientsBase2[128 * 0x4A4C0];
extern "C" int32 g_nMaxClientSlots;
extern "C" void __fastcall NetVM_AspectWide(void* self);
extern "C" void __fastcall NetVM_AspectTall(void* self);
extern "C" uint8 g_bNetDebugFlag;
extern "C" struct { uint8 pad[0x6C]; int32 val; }* g_pCvarNetA;
extern "C" struct { uint8 pad[0x6C]; int32 val; }* g_pCvarNetB;

// Batch 3 externs
extern "C" void __fastcall NetBuf_ClearFmt(void* buf, int32 a);
extern "C" int32 __cdecl V_snprintf_net(char* dst, int32 maxLen, const char* fmt, ...);
extern "C" void __cdecl NetBuf_Printf(void* buf, const char* fmt, ...);
extern "C" const char* __fastcall Net_GetBuildTag();
extern "C" void __fastcall NetBuf_AppendField(void* buf, const char* key, const char* val);
extern "C" void __fastcall MD5_Update(void* ctx, const void* data, uint32 len);
extern "C" void __fastcall MD5_Transform(void* ctx, const void* block);
extern "C" void __fastcall NetBvh_Rebalance(void* self);
extern "C" uint32 __fastcall NetBvh_PopFreeId(void* self);
extern "C" void __fastcall NetBvh_GrowPool(void* self, uint32 newCap, uint8 bFlag);
extern "C" void* __fastcall Net_LookupMsgA(void* a, void* b, void* c);
extern "C" int32 __fastcall Net_DispatchFinal(void* a, void* b, void* c, void* d, void* fn);
extern "C" void __fastcall Net_DefaultCallback();
extern "C" __m128 g_NetMatchConstA;
extern "C" __m128 g_NetMatchConstB;
extern "C" void __fastcall NetMatch_SubmitReq(void* a, void* b, void* c, void* d, void* e, ...);
extern "C" uint64 __fastcall NetHash_FnAligned(void* p);
extern "C" uint64 __fastcall NetHash_FnUnaligned(void* p);
extern "C" void* g_NetHashBuckets[32];
extern "C" void* g_NetSignonMsgVtbl;
extern "C" void __fastcall NetSignon_FillState(int32 zero, void* msg);
extern "C" void __fastcall NetClient_SendMsgRaw(void* client, void* msg, bool a, bool b, bool c);
extern "C" uint8* __fastcall NetTable_GetPage(void* self, int32 pageIdx);
extern "C" int32 g_nSvState;
extern "C" uint8 g_SvServerObj[0x200];
extern "C" void* g_SvPauseMsgVtbl;
extern "C" void __fastcall Sv_BroadcastMsg(void* sv, void* msg, bool a, bool b);
extern "C" uint8 g_bSvDirtyPause;
extern "C" void __fastcall Sv_UpdatePause(void* sv, int32 a);
extern "C" int32 __fastcall NetOverlay_FindSlot(int32 id);
extern "C" uint8 g_NetOverlaySlots[64 * 0x50];
extern "C" uint32 g_nNetOverlayMask;
extern "C" void __fastcall NetList_Reserve(void* list, int32 n);
extern "C" void __fastcall NetList_Grow(void* list, int64 n);
extern "C" uint8 __fastcall Net_SetQuietFlag(void* self, uint8 val);
extern "C" uint8* __fastcall Sv_CreateFakeClient(void* self, const char* name, int32 team);
extern "C" int32 g_nSvLowestFreeEdict;
extern "C" IServerEdictReset* g_pSvEdictNotifier;
extern "C" uint8 g_SvEdictTable[0x3000000];
extern "C" IClientEntLock* g_pClEntLock;
extern "C" IClientEntList* g_pClEntList;
extern "C" char g_szSvMapName[0x40];
extern "C" int32 g_nSvMapState;
extern "C" uint8 g_bSvMapFlag;
extern "C" INetMemAlloc* g_pNetMemAlloc;
extern "C" INetMemAlloc* __fastcall NetMem_GetAlloc();
extern "C" void __fastcall BfWrite_UBitLong(void* buf, uint32 val, int32 bits);
extern "C" bool __fastcall BfWrite_Bits(void* buf, const void* data, int64 numBits);
extern "C" void __fastcall Sv_WriteDeltaSnap(void* sv, void* frame, void* snap, int32 zero);
extern "C" uint8 g_bSvAllowClientMsg;
extern "C" uint8 g_bSvGlobalAllow;
extern "C" void __fastcall Sv_HandleClientCustomMsg(void* a, void* b);
extern "C" uint8 g_NetEntTableA[0x201 * 0x578];
extern "C" uint8 g_NetEntTableB[0x201 * 0x10];
extern "C" int32 g_nSplitScreenMax;
extern "C" void __fastcall CClient_DisconnectCode(void* cl, int32 code);
extern "C" int32 __fastcall crt_atoi(const char* s);
extern "C" void __fastcall NetCmd_ExecA(int32 id);
extern "C" void __fastcall NetCmd_ExecB(int32 id);
extern "C" int32 __fastcall V_stricmp_net(const char* a, const char* b);
extern "C" char g_szSvHostName[128];
extern "C" int32 g_nSvHostPort;
extern "C" void __fastcall NetMatch_SendPacket(void* pkt);
extern "C" void* g_pNetCmdCtx;
extern "C" void __fastcall NetCmd_Finish(int32 cmpRes, void* ctx);
extern "C" void __fastcall BfRead_ServerTick(void* buf, void* dst);

// ============================================================================
// Verified Exact Matches (9 funcs = 676 B)
// ============================================================================

// @decomp va=0x1402b91c0 symbol=Net_BlendRGB888 status=cleaned name=Net_BlendRGB888 subsys=network
extern "C" DECOMP_NOINLINE void Net_BlendRGB888(int32 c0, int32 c1, uint8 alpha, uint32* outColor)
{
    int32 a = alpha;
    int32 inv = 255 - a;
    int32 r = ((int32)(uint8)(c0 >> 16) * inv + (int32)(uint8)(c1 >> 16) * a + 127) / 255;
    int32 g = ((int32)(uint8)(c0 >> 8) * inv + (int32)(uint8)(c1 >> 8) * a + 127) / 255;
    int32 b = ((int32)(uint8)c0 * inv + (int32)(uint8)c1 * a + 127) / 255;
    *outColor = (uint32)((((r << 8) | g) << 8) | b);
}

// @decomp va=0x14034cde0 symbol=NetRelay_QueueConnect status=cleaned name=NetRelay_QueueConnect subsys=network
extern "C" DECOMP_NOINLINE void NetRelay_QueueConnect(
    const char* host, uint16 port, const char* tag, int32 mode, const char* extra, const char* token)
{
    g_NetRelayQueue.m_nPort = port;
    g_NetRelayQueue.m_nMode = mode;
    strncpy(g_NetRelayQueue.m_szHost, host, sizeof(g_NetRelayQueue.m_szHost));
    g_NetRelayQueue.m_szHost[sizeof(g_NetRelayQueue.m_szHost) - 1] = '\0';
    strncpy(g_NetRelayQueue.m_szTag, tag, sizeof(g_NetRelayQueue.m_szTag));
    g_NetRelayQueue.m_szTag[sizeof(g_NetRelayQueue.m_szTag) - 1] = '\0';
    strncpy(g_NetRelayQueue.m_szExtra, extra, sizeof(g_NetRelayQueue.m_szExtra));
    g_NetRelayQueue.m_szExtra[sizeof(g_NetRelayQueue.m_szExtra) - 1] = '\0';
    strncpy(g_NetRelayQueue.m_szToken, token, sizeof(g_NetRelayQueue.m_szToken));
    g_NetRelayQueue.m_szToken[sizeof(g_NetRelayQueue.m_szToken) - 1] = '\0';
    g_NetRelayQueue.m_nReady = 1;
}

// @decomp va=0x1402d9d90 symbol=NetClient_BindAssetSlot status=cleaned name=NetClient_BindAssetSlot subsys=network
extern "C" DECOMP_NOINLINE void NetClient_BindAssetSlot(uint8* self, int32 idx, const char* name)
{
    uint8* slot = self + (int64)idx * 16;
    void* res = reinterpret_cast<IServerDedNet*>(g_ServerDedGlobal)->Lookup40(name);
    uint32 flags = (*reinterpret_cast<uint32*>(slot + 0x24A18) & ~6u) | 1u;
    *reinterpret_cast<void**>(slot + 0x24A20) = res;
    *reinterpret_cast<uint32*>(slot + 0x24A18) = flags;
    if (res)
        *reinterpret_cast<uint32*>(slot + 0x24A18) = flags & 7u;
}

// @decomp va=0x14033de30 symbol=NetTable_LookupRemap status=cleaned name=NetTable_LookupRemap subsys=network
extern "C" DECOMP_NOINLINE int32 NetTable_LookupRemap(const uint8* self, int32 tableIdx, int32 elemIdx)
{
    const uint8* remote = *reinterpret_cast<const uint8* const*>(self + 0x10);
    if (!remote)
        return elemIdx;
    if (elemIdx == -1)
        return elemIdx;
    const uint8* mapA = *reinterpret_cast<const uint8* const*>(remote + 8);
    int32 pageIdx = *reinterpret_cast<const int32*>(mapA + (int64)tableIdx * 24);
    const uint8* pages = *reinterpret_cast<const uint8* const*>(remote + 0x68);
    const int32* remap = *reinterpret_cast<const int32* const*>(pages + (int64)pageIdx * 0xF0 + 0x90);
    return remap[elemIdx];
}

// @decomp va=0x140314d30 symbol=CVEngineServer_CountInactiveClients status=cleaned name=CVEngineServer::CountInactiveClients subsys=network
extern "C" DECOMP_NOINLINE int32 CVEngineServer_CountInactiveClients()
{
    int32 total = g_nMaxClientSlots;
    int32 active = 0;
    if (total > 0)
    {
        uint8* p = g_ServerClientsBase2;
        uint64 n = (uint32)total;
        do
        {
            if (*reinterpret_cast<int32*>(p) >= 2)
                ++active;
            p += 0x4A4C0;
        } while (--n);
    }
    return total - active;
}

// @decomp va=0x1402f2630 symbol=NetVM_DispatchAspect status=cleaned name=NetVM_DispatchAspect subsys=network
extern "C" DECOMP_NOINLINE void NetVM_DispatchAspect(uint8* self)
{
    const uint8* exec = *reinterpret_cast<const uint8**>(self + 0x18);
    const uint8* prog = *reinterpret_cast<const uint8**>(self + 0x00);
    float a = *reinterpret_cast<const float*>(exec + 0x64A0) * *reinterpret_cast<const float*>(prog + 0x1C);
    float b = *reinterpret_cast<const float*>(exec + 0x64A4) * *reinterpret_cast<const float*>(prog + 0x18);
    void (*fn)(void*) = (a > b) ? NetVM_AspectTall : NetVM_AspectWide;
    fn(self);
}

// @decomp va=0x1402c23c0 symbol=Net_ToggleDebugFlag status=cleaned name=Net_ToggleDebugFlag subsys=network
extern "C" DECOMP_NOINLINE void Net_ToggleDebugFlag()
{
    g_bNetDebugFlag = (g_bNetDebugFlag == 0);
}

// @decomp va=0x140315280 symbol=CVEngineServer_IsCvarA status=cleaned name=CVEngineServer::IsCvarA subsys=network
extern "C" DECOMP_NOINLINE bool CVEngineServer_IsCvarA()
{
    return g_pCvarNetA->val != 0;
}

// @decomp va=0x140315820 symbol=CVEngineServer_IsCvarB status=cleaned name=CVEngineServer::IsCvarB subsys=network
extern "C" DECOMP_NOINLINE bool CVEngineServer_IsCvarB()
{
    return g_pCvarNetB->val != 0;
}

// ============================================================================
// Batch 3 Clean network Functions
// ============================================================================


// ============================================================================
// Batch C — Clean Loop-Free Network Call Chains (subsys=network)
// ============================================================================

extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hMod, const char* name);
extern "C" __declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(uint64* ft);
extern "C" __declspec(dllimport) int32 __stdcall FileTimeToLocalFileTime(const uint64* ftIn, uint64* ftOut);
extern "C" __declspec(dllimport) int32 __stdcall RegQueryValueExA(void* hKey, const char* valName, uint32* res, uint32* type, uint8* data, uint32* cbData);

class IBatchC_ObjA
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void Release68() = 0;              // +0x68
    virtual void v14() = 0;
    virtual void Wait78(int32 timeout) = 0;    // +0x78
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0;
    virtual void DestroyF0() = 0;              // +0xF0
    virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
    virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0;
    virtual void v39() = 0; virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0;
    virtual void v43() = 0;
    virtual bool IsReady160() = 0;             // +0x160
};

class IBatchC_Mgr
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
    virtual void v100() = 0;
    virtual IBatchC_ObjA* Create328(void* a, int32 z, void* b) = 0;                                             // +0x328
    virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0; virtual void v105() = 0;
    virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0; virtual void v109() = 0;
    virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0;
    virtual IBatchC_ObjA* Create388(void* a, int32 b, int32 c, int32 d, int32 e, int32 f) = 0;                  // +0x388
};

class IBatchC_Localize
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual void* Find58(const char* name) = 0;                                       // +0x58
    virtual void v12() = 0; virtual void v13() = 0;
    virtual void Convert70(void* wbuf, void* dst, int64 dstLen) = 0;                  // +0x70
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0;
    virtual void Format98(void* wbuf, int32 maxBytes, void* token, void* z) = 0;      // +0x98
};

class IBatchC_ClientDisc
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
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
    virtual void OnDisc118() = 0; // +0x118
    virtual void OnDisc120() = 0; // +0x120
};

class IBatchC_KeyBindSys
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0;
    virtual const char* CodeToStrC8(int32 code) = 0;  // +0xC8
    virtual int32 StrToCodeD0(const char* name) = 0;  // +0xD0
};

class IBatchC_ScrollBar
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
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0;
    virtual bool IsVisible138() = 0; // +0x138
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
    virtual void v236() = 0; virtual void v237() = 0; virtual void v238() = 0;
    virtual void SetVal778(int32 v) = 0; // +0x778
    virtual int32 GetVal780() = 0;       // +0x780
};

class IBatchC_SnapSink
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void Send68(void* a, void* b, int32 c, int32 d, bool e) = 0; // +0x68
};

class IBatchC_VoiceNotify
{
public:
    virtual void v0() = 0; virtual void v1() = 0;
    virtual void OnClear10() = 0; // +0x10
};

class IBatchC_ServerReset
{
public:
    virtual void Notify00(int32* a, int32* b, int32* c) = 0; // +0x00
};

typedef void (__fastcall* SnapDecodeFn)(void* a, void* b, void* c, void* d, int32 e, void* f);
extern "C" void __fastcall SnapDec_0(void*, void*, void*, void*, int32, void*);
extern "C" void __fastcall SnapDec_1(void*, void*, void*, void*, int32, void*);
extern "C" void __fastcall SnapDec_2(void*, void*, void*, void*, int32, void*);
extern "C" void __fastcall SnapDec_3(void*, void*, void*, void*, int32, void*);
extern "C" void __fastcall SnapDec_4(void*, void*, void*, void*, int32, void*);
extern "C" void __fastcall SnapDec_5(void*, void*, void*, void*, int32, void*);
extern "C" void __fastcall SnapDec_6(void*, void*, void*, void*, int32, void*);
extern "C" void __fastcall SnapDec_7(void*, void*, void*, void*, int32, void*);
extern "C" void __fastcall SnapDec_8(void*, void*, void*, void*, int32, void*);
extern "C" void __fastcall SnapDec_9(void*, void*, void*, void*, int32, void*);
extern "C" IBatchC_Mgr* g_pBatchC_Mgr;
extern "C" uint8 g_BatchC_RingCS[40];
extern "C" uint8 g_BatchC_RingBuf[0x5140];
extern "C" int32 g_nBatchC_RingPos;
extern "C" void __fastcall BatchC_RingFlush();
extern "C" uint64 g_nBatchC_RingReset;
extern "C" uint32 __fastcall BatchC_PlatMSTime();
extern "C" uint8 g_BatchC_RelayBlock[0x99B8];
extern "C" uint8 g_BatchC_ConnCS[40];
extern "C" uint64 g_pBatchC_ConnHead;
extern "C" uint8 g_BatchC_FlagCS[40];
extern "C" int32 g_nBatchC_FlagA;
extern "C" uint8 g_bBatchC_FlagB;
extern "C" int32 g_nBatchC_FlagC;
extern "C" uint8 g_BatchC_FlagPair[2];
extern "C" void __fastcall BatchC_ClearPeerTable();
extern "C" IBatchC_Localize* g_pBatchC_Localize;
extern "C" uint8 g_BatchC_DiscObj[16];
extern "C" uint8 g_bBatchC_DiscA;
extern "C" uint8 g_bBatchC_DiscB;
extern "C" uint8 g_bBatchC_DiscClear;
extern "C" void __fastcall BatchC_LogMsg(int32 lvl, const char* fmt, const char* arg);
extern "C" void __fastcall BatchC_FinishDisc(bool b);
extern "C" uint8 g_BatchC_ModTable[512 * 0xB8];
extern "C" const char* __fastcall BatchC_FormatSym(char* buf, const char* fmt, const char* sym);
extern "C" uint8 g_BatchC_RefNullSentinel;
extern "C" uint8 g_BatchC_RefTableA[0x40];
extern "C" uint8 g_BatchC_RefTableB[0x40];
extern "C" uint8 g_BatchC_RefCSA[40];
extern "C" uint8 g_BatchC_RefCSB[40];
extern "C" uint16 __fastcall BatchC_FindRefIdx(void* tbl, void* key);
extern "C" uint8 g_BatchC_StatCS[40];
extern "C" void* g_pBatchC_StatObj;
extern "C" int32 __fastcall BatchC_SubmitStat(void* obj, void* info);
extern "C" uint16 __fastcall BatchC_TreeUnlink(void* self, uint16 idx);
extern "C" void __fastcall BatchC_TreeFree(void* self, uint16 idx);
extern "C" uint8* __fastcall BatchC_GetTablePage(void* self, int32 pageIdx);
extern "C" IBatchC_ServerReset* g_pBatchC_SrvReset;
extern "C" int32 g_nBatchC_SrvState;
extern "C" uint8 g_BatchC_SrvInst[0x100];
extern "C" const char* __fastcall BatchC_GetHostStr(void* p);
extern "C" void __fastcall BatchC_SetServerHost(void* srv, const char* host);
extern "C" void* g_BatchC_PauseMsgVtbl;
extern "C" void __fastcall BatchC_BroadcastMsg(void* srv, void* msg, bool a, bool b);
extern "C" uint8 g_bBatchC_PauseDirty;
extern "C" void __fastcall BatchC_PauseUpdate(void* srv, int32 z);
extern "C" char g_szBatchC_RegBuf[0x200];
extern "C" bool __fastcall BatchC_LookupKeyBind(const char* name, int32* outCode, int32* outDummy, int32 slot, int32 z, int32 neg1);
extern "C" IBatchC_KeyBindSys* g_pBatchC_KeyBindSys;
extern "C" void __fastcall BatchC_VecInit(void* v);
extern "C" void __fastcall BatchC_VecGrow(void* v, int32 cur, int32 add);
extern "C" uint8 g_BatchC_SnapSlots[64 * 32];
extern "C" void __fastcall BatchC_SnapPrepare(void* p);
extern "C" IBatchC_SnapSink* g_pBatchC_SnapSink;
extern "C" void __fastcall BatchC_ObjInitFinal(void* self, int32 z1, int32 z2, int32 z3);
extern "C" void __fastcall BatchC_IterExec(void* iter);
extern "C" uint8* g_BatchC_ClientPtrs[128];
extern "C" uint32 g_BatchC_ClientPairs[128 * 2];
extern "C" uint8* g_pBatchC_FrameCtx;
extern "C" void __fastcall BatchC_SendFrameA(uint8* cl, uint8* ctx, uint32 a, uint32 b);
extern "C" void __fastcall BatchC_SendFrameB(uint8* cl, int32 tick);
extern "C" int32 g_nBatchC_LowestEdict;
extern "C" IBatchC_VoiceNotify* g_pBatchC_EdictNotify;
extern "C" uint8 g_BatchC_EdictState[0x2E00000];
extern "C" int32 g_nBatchC_SearchA;
extern "C" int32 g_nBatchC_SearchB;
extern "C" void __fastcall BatchC_AbortSearch(int32 h);
extern "C" uint8 g_bBatchC_Clear1;
extern "C" uint8 g_BatchC_Zero16[16];
extern "C" uint16 g_wBatchC_Clear2;
extern "C" uint8 g_bBatchC_Clear3;
extern "C" uint8 g_bBatchC_Clear4;
extern "C" uint32 g_nBatchC_Clear5;
extern "C" int32 __fastcall BatchC_Vsnprintf(char* dst, int64 maxLen, const char* fmt, va_list ap);
extern "C" int32 __fastcall BatchC_FixTrunc(char* dst, int64 maxLen);
extern "C" void* __fastcall BatchC_Realloc(void* ptr, size_t sz);
extern "C" void __fastcall BatchC_WarnOOM(const char* fmt, size_t sz);
extern "C" struct { uint8 pad[0x6C]; int32 val; }* g_pBatchC_OomCvar;
extern "C" void __fastcall BatchC_NetSignonFill(int32 zero, void* msg);
extern "C" void __fastcall BatchC_SendNetMsg(void* cl, void* msg, bool a, bool b, bool c);
extern "C" void* g_BatchC_SignonVtbl;

// @decomp va=0x14034c070 symbol=NetRelay_ResetAllState status=cleaned name=NetRelay_ResetAllState subsys=network
extern "C" DECOMP_NOINLINE void NetRelay_ResetAllState()
{
    uint32 t = BatchC_PlatMSTime();
    memset(g_BatchC_RelayBlock, 0, sizeof(g_BatchC_RelayBlock));
    *reinterpret_cast<uint64*>(g_BatchC_RelayBlock + 0x20) = t;
    AcquireSRWLockExclusive(g_BatchC_ConnCS);
    g_pBatchC_ConnHead = 0;
    ReleaseSRWLockExclusive(g_BatchC_ConnCS);
    AcquireSRWLockExclusive(g_BatchC_FlagCS);
    g_nBatchC_FlagA = 0;
    g_bBatchC_FlagB = 0;
    g_nBatchC_FlagC = 0;
    g_BatchC_FlagPair[0] = 2;
    g_BatchC_FlagPair[1] = 2;
    ReleaseSRWLockExclusive(g_BatchC_FlagCS);
    BatchC_ClearPeerTable();
}

// @decomp va=0x1402d66b0 symbol=CClientState_Disconnect status=cleaned name=CClientState::Disconnect subsys=network
extern "C" DECOMP_NOINLINE void CClientState_Disconnect(uint8* self, const char* reason)
{
    if (*reinterpret_cast<int32*>(self + 0x98) <= 0)
        return;

    BatchC_LogMsg(1, "Disconnect: %s.\n", reason);
    if (g_bBatchC_DiscA)
    {
        g_bBatchC_DiscClear = 0;
        reinterpret_cast<IBatchC_ClientDisc*>(g_BatchC_DiscObj)->OnDisc120();
    }
    else if (g_bBatchC_DiscB)
    {
        reinterpret_cast<IBatchC_ClientDisc*>(g_BatchC_DiscObj)->OnDisc118();
    }
    BatchC_FinishDisc(true);
}

class IBatchC_ClientEnt
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0;
    virtual void OnClearB0() = 0; // +0xB0
};

class IBatchC_ClientEntList
{
public:
    virtual void v0() = 0;
    virtual IBatchC_ClientEnt* GetEntity08(int32 idx) = 0; // +0x08
};

extern "C" IBatchC_ClientEntList* g_pBatchC_ClEntList;


// ============================================================================
// Batch G — Network String-Table, Command & Loop Handlers (subsys=network)
// ============================================================================

class IBatchG_StrTblContainer
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void* FindTable18(const char* name) = 0; // +0x18
};

class IBatchG_ClientDLL180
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
    virtual void OnTable180(const char* name) = 0; // +0x180
};

class IBatchG_CacheLoader68
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void* Load68(uint16 id, int32 zero) = 0; // +0x68
};

class IBatchG_StrTbl70
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0;
    virtual void SetUserData70(int32 idx, int32 len, const char* data) = 0; // +0x70
};

class IBatchG_TileLayout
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
    virtual void v244() = 0;
    virtual void LayoutItem7A8(int32 idx, int32 x, int32 y) = 0; // +0x7A8
    virtual void v246() = 0;
    virtual bool NeedsLayout7B8() = 0;                           // +0x7B8
};

struct BatchG_SlotF840
{
    uint8  m_bActive;       // +0x000 (-0x170 from +0x170)
    uint8  m_bFlag1;        // +0x001 (-0x16f)
    uint8  m_pad02[0x66];
    uint8  m_bValid;        // +0x068 (-0x108)
    uint8  m_pad69[0x107];
    uint64 m_nOwnerId;      // +0x170
    uint8  m_pad178[0xEB98];
    int32  m_nSearchHandle; // +0xED10 (+0xeba0 from +0x170)
    uint8  m_padED14[0xB2C];
};
static_assert(sizeof(BatchG_SlotF840) == 0xF840, "BatchG_SlotF840");

extern "C" IBatchG_ClientDLL180* g_pBatchG_ClientDLL;
extern "C" uint8 g_BatchG_OptCtx0, g_BatchG_OptCtx1, g_BatchG_OptCtx2, g_BatchG_OptCtx3;
extern "C" uint8 g_bBatchG_OptFlag0, g_bBatchG_OptFlag1, g_bBatchG_OptFlag2, g_bBatchG_OptFlag3;
extern "C" uint8 g_bBatchG_MovieA, g_bBatchG_MovieB, g_bBatchG_MovieC, g_bBatchG_MovieD;
extern "C" char g_szBatchG_MoviePath[0x104];
extern "C" uint8 g_bBatchG_MovieE;
extern "C" int32 g_nBatchG_MovieFlags;
extern "C" struct { uint8 pad[0x58]; const char* m_pszVal; }* g_pBatchG_MovieCvar;
extern "C" char* __fastcall BatchG_Strncpy(char* dst, const char* src, size_t n);
extern "C" int32 __cdecl BatchG_Snprintf(char* dst, int64 maxLen, const char* fmt, ...);
extern "C" IBatchG_CacheLoader68* g_pBatchG_CacheLoader;
extern "C" int32 g_nBatchG_CacheErrCount;
extern "C" uint8 g_BatchG_PresCS[40];
extern "C" char g_szBatchG_PresStr[0x200];
extern "C" int32 g_nBatchG_PresVer;
extern "C" uint8 g_bBatchG_PresFlagA;
extern "C" uint8 g_bBatchG_PresFlagB;
extern "C" uint8 g_bBatchG_PresPair[2];
extern "C" void* __fastcall BatchG_RelayRecv(void* a, void* buf);
extern "C" int32 g_nBatchG_RelayOutLen;
extern "C" uint8 g_BatchG_RelayOutBuf[0x5140];
extern "C" void __fastcall BatchG_RelaySend(void* buf);
extern "C" uint8 g_bBatchG_VoiceInit;
extern "C" int32 g_nBatchG_VoiceErr;
extern "C" int32 g_nBatchG_VoiceRegA;
extern "C" int32 g_nBatchG_VoiceRegB;
extern "C" void __fastcall BatchG_VoiceCbA();
extern "C" void __fastcall BatchG_VoiceCbB();
extern "C" void __fastcall BatchG_VoiceRegister(int32 id, void (*cb)(), int32* pOut);
extern "C" char g_szBatchG_VoiceName[0x100];
extern "C" uint8 g_bBatchG_VoiceDirty;
extern "C" void __fastcall BatchG_GetClientUid(void* outBuf, void* cli);
extern "C" BatchG_SlotF840 g_BatchG_SearchSlots[0x82];
extern "C" void __fastcall BatchG_CmdError(const char* msg);
extern "C" uint8 g_BatchG_CmdCSA[40];
extern "C" uint8 g_BatchG_CmdCSB[40];
extern "C" uint8 g_BatchG_CmdBuf[0x100];
extern "C" void __fastcall BatchG_CmdAppend(void* buf, const char* text, int32 zero, int32 neg1);
extern "C" uint8 g_BatchG_PoolCS[40];
extern "C" int32 g_nBatchG_PoolGlobalCount;
extern "C" IBatchG_StrTbl70* g_pBatchG_InfoTable;
extern "C" IBatchG_StrTblContainer* g_pBatchG_TableMgr;

// @decomp va=0x14032ede0 symbol=NetMatch_OnConfigOption status=cleaned name=NetMatch_OnConfigOption subsys=network
extern "C" DECOMP_NOINLINE int32 NetMatch_OnConfigOption(void* ctx, const char** pVal, void* unused, int32 err)
{
    (void)unused;
    if (err != 0)
        return err;
    if (ctx == &g_BatchG_OptCtx0)
    {
        g_bBatchG_OptFlag0 = (V_stricmp_net(*pVal, "true") == 0);
        return 0;
    }
    if (ctx == &g_BatchG_OptCtx1)
    {
        g_bBatchG_OptFlag1 = (V_stricmp_net(*pVal, "true") == 0);
        return 0;
    }
    if (ctx == &g_BatchG_OptCtx2)
    {
        g_bBatchG_OptFlag2 = (V_stricmp_net(*pVal, "true") == 0);
        return 0;
    }
    if (ctx == &g_BatchG_OptCtx3)
    {
        g_bBatchG_OptFlag3 = (V_stricmp_net(*pVal, "true") == 0);
        return 0;
    }
    return 0;
}

// @decomp va=0x1402bf720 symbol=Net_StartMovieCapture status=cleaned name=Net_StartMovieCapture subsys=network
extern "C" DECOMP_NOINLINE void Net_StartMovieCapture(const char* path)
{
    g_bBatchG_MovieA = 1;
    g_bBatchG_MovieB = 0;
    g_bBatchG_MovieC = 0;
    g_bBatchG_MovieD = 0;
    if (path)
    {
        BatchG_Strncpy(g_szBatchG_MoviePath, path, 0x104);
        g_szBatchG_MoviePath[0x103] = '\0';
        g_bBatchG_MovieE = 0;
        return;
    }
    g_szBatchG_MoviePath[0] = '\0';
    int32 flags = g_nBatchG_MovieFlags & 0x1000;
    const char* s = flags ? "FCVAR_NEVER_AS_STRING" : (g_pBatchG_MovieCvar->m_pszVal ? g_pBatchG_MovieCvar->m_pszVal : "");
    if (static_cast<int64>(strlen(s)) > 0)
    {
        const char* s2 = flags ? "FCVAR_NEVER_AS_STRING" : (g_pBatchG_MovieCvar->m_pszVal ? g_pBatchG_MovieCvar->m_pszVal : "");
        BatchG_Snprintf(g_szBatchG_MoviePath, 0x104, "%s", s2);
    }
    g_bBatchG_MovieE = 0;
}

// @decomp va=0x140321d00 symbol=NetPres_SetStatusString status=cleaned name=NetPres_SetStatusString subsys=network
extern "C" DECOMP_NOINLINE void NetPres_SetStatusString(const char* str)
{
    AcquireSRWLockExclusive(g_BatchG_PresCS);
    if (NetInlineStrncmpNeq(g_szBatchG_PresStr, str, 0x200))
    {
        BatchG_Strncpy(g_szBatchG_PresStr, str, 0x200);
        uint8 val = g_bBatchG_PresFlagA;
        ++g_nBatchG_PresVer;
        g_bBatchG_PresPair[0] = 0;
        g_bBatchG_PresPair[1] = 1;
        if (g_bBatchG_PresFlagB)
            val = 1;
        g_bBatchG_PresFlagA = val;
    }
    ReleaseSRWLockExclusive(g_BatchG_PresCS);
}

// @decomp va=0x1402d0070 symbol=NetPool_ClearList status=cleaned name=NetPool_ClearList subsys=network
extern "C" DECOMP_NOINLINE void NetPool_ClearList(uint8* self)
{
    EnterCriticalSection(g_BatchG_PoolCS);
    uint8* node = *reinterpret_cast<uint8**>(self + 8);
    if (node)
    {
        int32 gcnt = g_nBatchG_PoolGlobalCount;
        do
        {
            if (node[0x27] == 0)
                break;
            uint8* cur = node;
            node = *reinterpret_cast<uint8**>(node + 0x48);
            --gcnt;
            *reinterpret_cast<uint64*>(cur + 0x48) = 0;
            cur[0] = 0;
            --(*reinterpret_cast<int32*>(self + 0x1C));
            *reinterpret_cast<uint8**>(cur) = *reinterpret_cast<uint8**>(self + 0x30);
            *reinterpret_cast<uint8**>(self + 0x30) = cur;
        } while (node);
        g_nBatchG_PoolGlobalCount = gcnt;
    }
    *reinterpret_cast<uint8**>(self + 8) = node;
    LeaveCriticalSection(g_BatchG_PoolCS);
}



// ============================================================================
// Batch J — Zero/Low-Saved-Reg Network Straight-Line Ops (subsys=network)
// ============================================================================

extern "C" __declspec(dllimport) int32 __stdcall FreeLibrary(void* hMod);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hMod, const char* name);

struct BatchJ_RingState
{
    uint8  m_Buf[0x5140];
    int32  m_nMeta;
    int32  m_nPos;
};

struct BatchJ_PDataField32
{
    uint8* m_pType;
    int64  m_nOff;
    uint64 m_pad10;
    uint64 m_pad18;
};
static_assert(sizeof(BatchJ_PDataField32) == 32, "BatchJ_PDataField32");

struct BatchJ_EnumEntry40
{
    uint8  m_pad00[0x20738];
};

class IBatchJ_OriginObj18
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void SetName18(const char* name) = 0; // +0x18
};

class IBatchJ_ComRel08
{
public:
    virtual void v0() = 0;
    virtual void Release08() = 0; // +0x08
};

class IBatchJ_SrvReset00
{
public:
    virtual void Reset00(int32* a, int32* b, int32* c) = 0; // +0x00
};

struct BatchJ_SearchSlot578
{
    uint32 m_nHandle;
    uint8  m_pad04[0x574];
};
static_assert(sizeof(BatchJ_SearchSlot578) == 0x578, "BatchJ_SearchSlot578");

struct BatchJ_SearchNode16
{
    uint8* m_pObj;
    uint64 m_pad08;
};
static_assert(sizeof(BatchJ_SearchNode16) == 16, "BatchJ_SearchNode16");

extern "C" uint8 g_BatchJ_RingCS[40];
extern "C" BatchJ_RingState g_BatchJ_Ring;
extern "C" struct { uint8 pad[0x6C]; int32 m_nVal; }* g_pBatchJ_DeltaCvar;
extern "C" uint8 g_BatchJ_Clients[128 * 0x4A4C0];
extern "C" BatchJ_PDataField32 g_BatchJ_PDataFields[256];
extern "C" uint8 g_BatchJ_EnumBase[0x30000];
extern "C" uint8 g_bBatchJ_OriginBusy;
extern "C" int32 g_nBatchJ_OriginErr;
extern "C" uint8 g_bBatchJ_OriginReadyA;
extern "C" uint64 g_nBatchJ_OriginUid;
extern "C" uint8 g_bBatchJ_OriginReadyB;
extern "C" int32 g_nBatchJ_OriginMode;
extern "C" uint8 g_bBatchJ_OriginTagA;
extern "C" uint8 g_bBatchJ_OriginTagB;
extern "C" char g_szBatchJ_OriginName[0x40];
extern "C" void __fastcall BatchJ_OriginRefresh();
extern "C" int32 g_nBatchJ_RelayState;
extern "C" void __fastcall BatchJ_ClearPeers();
extern "C" void* g_hBatchJ_MovieLib;
extern "C" IBatchJ_ComRel08* g_pBatchJ_MovieA;
extern "C" IBatchJ_ComRel08* g_pBatchJ_MovieB;
extern "C" IBatchJ_SrvReset00* g_pBatchJ_SrvReset;
extern "C" int32 g_nBatchJ_SrvState;
extern "C" uint8 g_BatchJ_SrvObj[0x100];
extern "C" int64 __fastcall BatchJ_Atoi64(const char* s);
extern "C" void __fastcall BatchJ_SrvSetTick(void* srv, int64 tick);
extern "C" BatchJ_SearchSlot578 g_BatchJ_SearchSlots[0x201];
extern "C" BatchJ_SearchNode16 g_BatchJ_SearchNodes[0x201];
extern "C" long g_nBatchJ_SearchSeq;
extern "C" int32 __fastcall BatchJ_CmdOverflow(uint8* self, void* a, void* b);
extern "C" void __fastcall BatchJ_HttpSend(
    void* a, void* b, void* c, void* d, const char* method, void* z0, void* hdr,
    int32 z1, void* z2, void* data, int32 dataLen, int32 one, void* cb, void* z3, void* z4, int32 timeout, int32 z5, int32 flags);
extern "C" uint8 g_BatchJ_ModSlots[512 * 0xB8];
extern "C" const char* __fastcall BatchJ_FmtHidden(char* buf, const char* fmt, const char* sym);
extern "C" struct { uint8 pad[0x6C]; int32 m_nVal; }* g_pBatchJ_MovieFpsCvar;
extern "C" void __fastcall BatchJ_StartMovieImpl(const char* name, int32 fps);
extern "C" uint8 g_bBatchJ_MovieRecA;
extern "C" uint8 g_bBatchJ_MovieRecB;
extern "C" uint8 g_bBatchJ_MovieRecC;
extern "C" char g_szBatchJ_MovieOut[0x100];
extern "C" int32 g_nBatchJ_MovieRate;

// @decomp va=0x14034dfa0 symbol=NetRelay_SendPacket3E status=cleaned name=NetRelay_SendPacket3E subsys=network
extern "C" DECOMP_NOINLINE void NetRelay_SendPacket3E(uint64 payload)
{
    AcquireSRWLockExclusive(g_BatchJ_RingCS);
    if (g_BatchJ_Ring.m_nPos + 1 < 0x5140)
    {
        g_BatchJ_Ring.m_Buf[g_BatchJ_Ring.m_nPos] = 0xFF;
        ++g_BatchJ_Ring.m_nPos;
    }
    if (g_BatchJ_Ring.m_nPos + 1 < 0x5140)
    {
        g_BatchJ_Ring.m_Buf[g_BatchJ_Ring.m_nPos] = 0x3E;
        ++g_BatchJ_Ring.m_nPos;
    }
    if (g_BatchJ_Ring.m_nPos + 8 < 0x5140)
    {
        *reinterpret_cast<uint64*>(&g_BatchJ_Ring.m_Buf[g_BatchJ_Ring.m_nPos]) = payload;
        g_BatchJ_Ring.m_nPos += 8;
    }
    ReleaseSRWLockExclusive(g_BatchJ_RingCS);
}

// @decomp va=0x14034df10 symbol=NetRelay_SendPacket3D status=cleaned name=NetRelay_SendPacket3D subsys=network
extern "C" DECOMP_NOINLINE void NetRelay_SendPacket3D(uint64 payload)
{
    AcquireSRWLockExclusive(g_BatchJ_RingCS);
    if (g_BatchJ_Ring.m_nPos + 1 < 0x5140)
    {
        g_BatchJ_Ring.m_Buf[g_BatchJ_Ring.m_nPos] = 0xFF;
        ++g_BatchJ_Ring.m_nPos;
    }
    if (g_BatchJ_Ring.m_nPos + 1 < 0x5140)
    {
        g_BatchJ_Ring.m_Buf[g_BatchJ_Ring.m_nPos] = 0x3D;
        ++g_BatchJ_Ring.m_nPos;
    }
    if (g_BatchJ_Ring.m_nPos + 8 < 0x5140)
    {
        *reinterpret_cast<uint64*>(&g_BatchJ_Ring.m_Buf[g_BatchJ_Ring.m_nPos]) = payload;
        g_BatchJ_Ring.m_nPos += 8;
    }
    ReleaseSRWLockExclusive(g_BatchJ_RingCS);
}

// @decomp va=0x1402d9df0 symbol=Net_RefreshOriginState status=cleaned name=Net_RefreshOriginState subsys=network
extern "C" DECOMP_NOINLINE void Net_RefreshOriginState(IBatchJ_OriginObj18* obj)
{
    if (!g_bBatchJ_OriginBusy)
    {
        g_bBatchJ_OriginBusy = 1;
        if (g_nBatchJ_OriginErr == 0
            && g_bBatchJ_OriginReadyA != 0
            && g_nBatchJ_OriginUid != 0
            && g_bBatchJ_OriginReadyB != 0
            && (g_nBatchJ_OriginMode != 1 || (g_bBatchJ_OriginTagA != 0 && g_bBatchJ_OriginTagB != 0)))
        {
            obj->SetName18(g_szBatchJ_OriginName);
        }
        g_bBatchJ_OriginBusy = 0;
    }
    BatchJ_OriginRefresh();
    if (g_nBatchJ_RelayState > 1)
    {
        g_nBatchJ_RelayState = 1;
        BatchJ_ClearPeers();
    }
}

// @decomp va=0x1402baec0 symbol=Net_ShutdownMovieCapture status=cleaned name=Net_ShutdownMovieCapture subsys=network
extern "C" DECOMP_NOINLINE void Net_ShutdownMovieCapture()
{
    if (!g_hBatchJ_MovieLib)
        return;
    if (g_pBatchJ_MovieA)
    {
        g_pBatchJ_MovieA->Release08();
        g_pBatchJ_MovieA = NULL;
    }
    if (g_pBatchJ_MovieB)
    {
        g_pBatchJ_MovieB->Release08();
        g_pBatchJ_MovieB = NULL;
    }
    if (g_hBatchJ_MovieLib)
        FreeLibrary(g_hBatchJ_MovieLib);
    g_hBatchJ_MovieLib = NULL;
}



// ============================================================================
// Batch K — Final Clean Network Straight-Line Helpers (subsys=network)
// ============================================================================

struct BatchK_StreamFlushObj
{
    uint8 m_pad00[0x258];
    void (__fastcall* m_pfn0)(BatchK_StreamFlushObj*); // +0x258
    void (__fastcall* m_pfn1)(BatchK_StreamFlushObj*); // +0x260
    void (__fastcall* m_pfn2)(BatchK_StreamFlushObj*); // +0x268
    void (__fastcall* m_pfn3)(BatchK_StreamFlushObj*); // +0x270
    uint8  m_pad278[0x74];
    uint32 m_nCnt0; // +0x2EC
    uint32 m_nCnt1; // +0x2F0
    uint32 m_nCnt2; // +0x2F4
    uint32 m_nCnt3; // +0x2F8
};

struct BatchK_SnapSlot32
{
    int32  m_nA;
    int32  m_nB;
    int32  m_nC;
    int32  m_nD;
    uint8* m_pObj;
    void*  m_pExtra;
};
static_assert(sizeof(BatchK_SnapSlot32) == 32, "BatchK_SnapSlot32");

class IBatchK_EdictNotify10
{
public:
    virtual void v0() = 0; virtual void v1() = 0;
    virtual void OnReset10() = 0; // +0x10
};

extern "C" void __fastcall BatchK_RingFlush();
extern "C" BatchK_SnapSlot32 g_BatchK_SnapSlots[64];
extern "C" void __fastcall BatchK_PrepareSnap(void* obj);
extern "C" IBatchC_SnapSink* g_pBatchK_SnapSink;
extern "C" uint8 g_BatchK_ServerBase[0x3000000];
extern "C" char g_szBatchK_MapDesc[0x40];
extern "C" int32 g_nBatchK_MapMode;
extern "C" uint8 g_bBatchK_MapDirty;
extern "C" int32 g_nBatchK_MinEdict;
extern "C" IBatchK_EdictNotify10* g_pBatchK_EdictNotify;
extern "C" void __fastcall BatchK_FrameFinish(void* self, void* found, void* extra, int32 z);

// @decomp va=0x14034db20 symbol=NetRelay_SendFlush34 status=cleaned name=NetRelay_SendFlush34 subsys=network
extern "C" DECOMP_NOINLINE void NetRelay_SendFlush34()
{
    if (g_BatchJ_Ring.m_nPos + 1 < 0x5140)
    {
        g_BatchJ_Ring.m_Buf[g_BatchJ_Ring.m_nPos] = 0xFF;
        ++g_BatchJ_Ring.m_nPos;
    }
    if (g_BatchJ_Ring.m_nPos + 1 < 0x5140)
    {
        g_BatchJ_Ring.m_Buf[g_BatchJ_Ring.m_nPos] = 0x34;
        ++g_BatchJ_Ring.m_nPos;
    }
    AcquireSRWLockExclusive(g_BatchJ_RingCS);
    BatchK_RingFlush();
    g_BatchJ_Ring.m_nMeta = 0;
    g_BatchJ_Ring.m_nPos = 0;
    ReleaseSRWLockExclusive(g_BatchJ_RingCS);
}

// @decomp va=0x140315720 symbol=CVEngineServer_SetMapDesc status=cleaned name=CVEngineServer::SetMapDesc subsys=network
extern "C" DECOMP_NOINLINE void CVEngineServer_SetMapDesc(void* self, void* unused, const char* desc)
{
    (void)self; (void)unused;
    BatchG_Strncpy(g_szBatchK_MapDesc, desc, 0x40);
    int32 prevMode = g_nBatchK_MapMode;
    g_szBatchK_MapDesc[0x3F] = '\0';
    g_nBatchK_MapMode = 1;
    if (prevMode != 1)
    {
        uint8 cur = g_bBatchK_MapDirty;
        if (!cur)
            cur = 1;
        g_bBatchK_MapDirty = cur;
    }
}

