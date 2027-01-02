// Host_Init_PostVideo (0x140237b00, 2109 B)
// @decomp-ltcg
// @decomp va=0x140237b00 symbol=Host_Init_PostVideo status=cleaned

#include "startup_trace.h"

#include <cstdint>
#include <xmmintrin.h>

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

struct Iface {
    void** vtbl;
};

struct ConVar {
    u8 pad[0x6c];
    i32 intValue;
};

struct SlotObj {
    u32 pad0;
    u32 handle;
    u8 pad8[0x498];
    u8 subObj[0xd8];
};

struct StudioLog {
    u8 pad[9];
    char text[0x110];
};

struct MapList {
    u32 pad0;
    i32 index;
    u64 pad8;
    const char* items;
};

struct StateBytes88 {
    u8 b0;
    u8 b1;
};

struct NetPair {
    void* obj;
    void* handle;
};

extern "C" {
void LoadTitles_140281490();
void ScrInit_14032EEA0();
void InitMaterialSystem_14024B390();
void InitSub_14022FFE0();
void AddCommand_14046EDF0(void* cbuf, const char* cmd, i32 flags, i32 tick);
void InitSub2_14020DA30();
void SetupCPU_1402359A0();
void HostState_Init_14023EDA0(i32* pState);
double Plat_FloatTime();
void MapListLoad_14020ABC0(MapList* list);
void StudioLog_CtorFormat(StudioLog* log, const char* fmt, const char* mapName);
void NetInit_1411059A0(i32 mode);
void* NetAlloc_141103820();
void PostNetInit_140249430();
u32 Plat_MSTime();
void InitializeSession_14034D660();
void Sys_Error(const char* fmt, ...);

void NetCB0_140329F50();
void NetCB1_140273020();
void NetCB2_140248170();
void NetCB3_1402473C0();
void NetCB4_14035CCF0();
void NetCB5_14035C900();
void NetCB6_14033BFB0();
void NetCB7_140316FB0();
void NetCB8_14032F400();
void NetCB9_14032F4F0();
u32 __stdcall WorkerThread_14034C650(void* param);
void ClientPostVideoCB_140295850();

__declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
__declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
__declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);
__declspec(dllimport) void __stdcall InitializeSRWLock(void* lock);
__declspec(dllimport) void* __stdcall CreateThread(
    void* sec, u64 stackSize, u32(__stdcall* start)(void*), void* param, u32 flags, u32* threadId);

extern Iface g_EngineVGui_141741310;
extern u8 g_bScrInited_14B37CA61;
extern Iface g_ModelLoader_14173B210;
extern Iface g_StaticPropMgr_141744E70;
extern i32 g_StudioFlag_14180A128;

struct alignas(8) CriticalSection { u8 storage[40]; };
extern CriticalSection g_CBufLock_15FA75EB8;
extern u8 g_CBuf_15FA82B10;
extern Iface* g_pFileSystem_14171A598;

extern u8 g_bCmdLineInit_167208B0D;
extern Iface g_CmdLine_141F07600;
extern i32 g_bSwapCores_14B37C4E0;
extern Iface* g_pThreadPool_14D40B320;
extern u8 g_bPostVideo_14B37D969;
extern u8 g_bHeapCheck_14B37C973;

struct alignas(16) HostState {
    i32 currentState;        // +0x000 (0x141736120)
    i32 nextState;           // +0x004 (0x141736124)
    float vecLocation[3];    // +0x008 (0x141736128)
    float angLocation[3];    // +0x014 (0x141736134)
    char levelName[0x40];    // +0x020 (0x141736140)
    char landmarkName[0x100];// +0x060 (0x141736180)
    char saveName[0x100];    // +0x160 (0x141736280)
    float flShortFrameTime;  // +0x260 (0x141736380)
    i32 activeGame;          // +0x264 (0x141736384)
    u8 bRememberLocation;    // +0x268 (0x141736388)
    u8 bWaitingForConn;      // +0x269 (0x141736389)
    u8 pad26a[2];
    i32 splitScreenConnect;  // +0x26c (0x14173638c)
};

extern HostState g_HostState_141736120;
extern Iface* g_pClient_14B37C3C0;
extern ConVar* g_pDedVar_14173DD78;

extern i32 g_ResListSrc_16068667C;
extern i32 g_ResListDst_160686610;
extern i32 g_ResListZero_160686608;
extern i32 g_ResListDur_160686678;
extern float g_ResListTime_16068660C;

extern MapList g_DevShotMaps_16066FAC0;

extern void* g_pNetInst_167105F18;
extern u32 g_NetGen_14C05F53C;
extern SlotObj g_NetSlots_14C064490[0x200];
extern NetPair g_NetTblA_14C115490[0x200];
extern NetPair g_NetTblB_14C113490[0x200];
extern u32 g_NetCbCount_1670FD9A4;
extern void (*g_NetCbs_167105F20[64])();
extern u8 g_bNetInited_16709DDDD;
extern void* g_NetLock_163597600;

extern u8 g_bFlag_14B37D97B;
extern u8 g_bTarget_1666ED405;
extern u8 g_bSessionInited_1671061C4;
extern void* g_SessionLock_14C063640;
extern u8 g_SessionByte_141845EA1;
extern u8 g_SessionFlag_141845E60;
extern i32 g_SessionZero_141846CCC;
extern i32 g_SessionOne_141846D78;
extern void* g_hWorkerThread_14C18E018;

extern u64 g_qZeroA_160697B88;
extern u64 g_qZeroB_160697B90;
extern u8 g_bReady_14B3836A5;
extern u8 g_ClientState_141809DA0;
extern Iface* g_pServer_141732048;
extern ConVar* g_pPreloadVar_141739818;

extern u8* g_pCleanupGate_14B383388;
extern u8 g_bCleanupFlag_1666ED025;
extern Iface* g_pCleanup0_1666EDE80;
extern Iface* g_pCleanup1_16709BBE0;
extern Iface* g_pCleanup2_1666EDE30;
extern Iface* g_pCleanup3_16705B978;
extern Iface* g_pCleanup4_16705B860;
extern Iface* g_pMatSys_14D40B378;
}

static inline Iface* GetCmdLine() {
    return !g_bCmdLineInit_167208B0D ? nullptr : &g_CmdLine_141F07600;
}

static void ExecCmd(const char* cmd) {
    EnterCriticalSection(&g_CBufLock_15FA75EB8);
    AddCommand_14046EDF0(&g_CBuf_15FA82B10, cmd, 0, -1);
    LeaveCriticalSection(&g_CBufLock_15FA75EB8);
}

extern "C" void Host_Init_PostVideo(bool bDedicated) {
    using VoidFn = void(__fastcall*)(Iface*);
    using CheckParmFn = i32(__fastcall*)(Iface*, const char*);
    using ExistsFn = bool(__fastcall*)(Iface*, const char*, const char*);
    using InitClientFn = i32(__fastcall*)(Iface*, void*, void*);
    using SetModeFn = void(__fastcall*)(Iface*, i32, i32);

    if (!bDedicated) {
        TraceInit_14029A1D0(nullptr, "EngineVGui()->Init()", "EngineVGui()->Shutdown()");
        reinterpret_cast<VoidFn>(g_EngineVGui_141741310.vtbl[0x70 / 8])(&g_EngineVGui_141741310);
        reinterpret_cast<VoidFn>(g_EngineVGui_141741310.vtbl[0x78 / 8])(&g_EngineVGui_141741310);
        TraceInit_14029A1D0(nullptr, "TextMessageInit()", "TextMessageShutdown()");
        LoadTitles_140281490();
        TraceInit_14029A1D0(nullptr, "SCR_Init()", "SCR_Shutdown()");
        g_bScrInited_14B37CA61 = 1;
        ScrInit_14032EEA0();
    } else {
        TraceInit_14029A1D0(nullptr, "InitMaterialSystem()", "ShutdownMaterialSystem()");
        InitMaterialSystem_14024B390();
        TraceInit_14029A1D0(nullptr, "modelloader->InitModelLoader()", "modelloader->ShutdownModelLoader()");
        reinterpret_cast<VoidFn>(g_ModelLoader_14173B210.vtbl[0])(&g_ModelLoader_14173B210);
        TraceInit_14029A1D0(nullptr, "StaticPropMgr()->Init()", "StaticPropMgr()->Shutdown()");
        reinterpret_cast<VoidFn>(g_StaticPropMgr_141744E70.vtbl[0])(&g_StaticPropMgr_141744E70);
        TraceInit_14029A1D0(nullptr, "InitStudioRender()", "ShutdownStudioRender()");
        g_StudioFlag_14180A128 = 0;
    }

    InitSub_14022FFE0();
    ExecCmd("exec startup_retail.cfg\n");
    InitSub2_14020DA30();

    Iface* fs = reinterpret_cast<Iface*>(reinterpret_cast<u8*>(g_pFileSystem_14171A598) + 8);
    if (reinterpret_cast<ExistsFn>(fs->vtbl[0x50 / 8])(fs, "//mod/cfg/modsettings.cfg", nullptr)) {
        ExecCmd("exec modsettings.cfg mod\n");
    }

    SetupCPU_1402359A0();
    if (reinterpret_cast<CheckParmFn>(GetCmdLine()->vtbl[0x58 / 8])(GetCmdLine(), "-swapcores"))
        g_bSwapCores_14B37C4E0 = 1;
    using PoolFn = void(__fastcall*)(Iface*, i32, i32);
    reinterpret_cast<PoolFn>(g_pThreadPool_14D40B320->vtbl[0x460 / 8])(g_pThreadPool_14D40B320, 0, g_bSwapCores_14B37C4E0);

    g_bPostVideo_14B37D969 = 1;
    g_bHeapCheck_14B37C973 = reinterpret_cast<CheckParmFn>(GetCmdLine()->vtbl[0x58 / 8])(GetCmdLine(), "-heapcheck") != 0;

    i32 next = g_HostState_141736120.nextState;
    if (next != 6) {
        if (next == 5) {
            HostState_Init_14023EDA0(&g_HostState_141736120.currentState);
        } else {
            if (g_pClient_14B37C3C0) {
                using EvFn = void(__fastcall*)(Iface*, i32);
                reinterpret_cast<EvFn>(g_pClient_14B37C3C0->vtbl[0x3e8 / 8])(g_pClient_14B37C3C0, 0);
                next = g_HostState_141736120.nextState;
            }
            g_HostState_141736120.currentState = 4;
            if (next != 6 || g_pDedVar_14173DD78->intValue == 0)
                g_HostState_141736120.nextState = 4;
        }
    }

    g_HostState_141736120.flShortFrameTime = 1.0f;
    g_HostState_141736120.activeGame = 0;
    g_HostState_141736120.levelName[0] = 0;
    g_HostState_141736120.saveName[0] = 0;
    g_HostState_141736120.landmarkName[0] = 0;
    g_HostState_141736120.bRememberLocation = 0;
    g_HostState_141736120.bWaitingForConn = 1;
    g_HostState_141736120.vecLocation[0] = 0.0f;
    g_HostState_141736120.vecLocation[1] = 0.0f;
    g_HostState_141736120.vecLocation[2] = 0.0f;
    g_HostState_141736120.angLocation[0] = 0.0f;
    g_HostState_141736120.angLocation[1] = 0.0f;
    g_HostState_141736120.angLocation[2] = 0.0f;
    g_HostState_141736120.splitScreenConnect = 0;

    if (reinterpret_cast<CheckParmFn>(GetCmdLine()->vtbl[0x58 / 8])(GetCmdLine(), "-makereslists")) {
        g_ResListDst_160686610 = g_ResListSrc_16068667C;
        g_ResListZero_160686608 = 0;
        g_ResListTime_16068660C = static_cast<float>(Plat_FloatTime() + static_cast<double>(g_ResListDur_160686678));
    }

    if (reinterpret_cast<CheckParmFn>(GetCmdLine()->vtbl[0x58 / 8])(GetCmdLine(), "-makedevshots")) {
        MapListLoad_14020ABC0(&g_DevShotMaps_16066FAC0);
        StudioLog log;
        StudioLog_CtorFormat(&log, "map %s\n", g_DevShotMaps_16066FAC0.items + (static_cast<i64>(g_DevShotMaps_16066FAC0.index) << 6));
        ExecCmd(log.text);
        g_DevShotMaps_16066FAC0.index++;
    }

    if (!g_pNetInst_167105F18) {
        NetInit_1411059A0(3);
        g_pNetInst_167105F18 = NetAlloc_141103820();
        u32 gen = g_NetGen_14C05F53C;
        uintptr_t cursor = reinterpret_cast<uintptr_t>(&g_NetSlots_14C064490[0].handle);
        for (u32 i = 0; i < 0x200; ++i) {
            ++gen;
            u64 idx = static_cast<u64>(i);
            u8* pSub = g_NetSlots_14C064490[idx].subObj;
            g_NetTblA_14C115490[idx].handle = pSub;
            g_NetTblB_14C113490[idx].handle = pSub;
            *reinterpret_cast<u32*>(cursor) = (gen << 16) | i;
            void* pObj = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(pSub) - offsetof(SlotObj, subObj));
            cursor += sizeof(SlotObj);
            g_NetTblA_14C115490[idx].obj = pObj;
            g_NetTblB_14C113490[idx].obj = pObj;
        }
        g_NetGen_14C05F53C = gen;
        g_bNetInited_16709DDDD = 1;

        u32 cnt = g_NetCbCount_1670FD9A4;
        g_NetCbs_167105F20[cnt++] = NetCB0_140329F50;
        g_NetCbs_167105F20[cnt++] = NetCB1_140273020;
        g_NetCbs_167105F20[cnt++] = NetCB2_140248170;
        g_NetCbs_167105F20[cnt++] = NetCB3_1402473C0;
        g_NetCbCount_1670FD9A4 = cnt;

        AcquireSRWLockExclusive(&g_NetLock_163597600);
        cnt = g_NetCbCount_1670FD9A4;
        g_NetCbs_167105F20[cnt++] = NetCB4_14035CCF0;
        g_NetCbs_167105F20[cnt++] = NetCB5_14035C900;
        g_NetCbCount_1670FD9A4 = cnt;
        ReleaseSRWLockExclusive(&g_NetLock_163597600);

        cnt = g_NetCbCount_1670FD9A4;
        g_NetCbs_167105F20[cnt++] = NetCB6_14033BFB0;
        g_NetCbs_167105F20[cnt++] = NetCB7_140316FB0;
        g_NetCbs_167105F20[cnt++] = NetCB8_14032F400;
        g_NetCbs_167105F20[cnt++] = NetCB9_14032F4F0;
        g_NetCbCount_1670FD9A4 = cnt;
    }

    PostNetInit_140249430();
    if (!g_bFlag_14B37D97B)
        g_bTarget_1666ED405 = 1;

    if (!g_bSessionInited_1671061C4) {
        g_bSessionInited_1671061C4 = 1;
        Plat_MSTime();
        InitializeSession_14034D660();
        InitializeSRWLock(&g_SessionLock_14C063640);
        g_SessionByte_141845EA1 = (g_SessionByte_141845EA1 & 0xfb) | 1;
        g_SessionFlag_141845E60 = 0;
        g_SessionZero_141846CCC = 0;
        g_SessionOne_141846D78 = 1;
        g_hWorkerThread_14C18E018 = CreateThread(nullptr, 0x14000, WorkerThread_14034C650, nullptr, 0, nullptr);
    }

    g_qZeroA_160697B88 = 0;
    g_qZeroB_160697B90 = 0;
    g_bReady_14B3836A5 = 1;
    reinterpret_cast<SetModeFn>(g_EngineVGui_141741310.vtbl[0x58 / 8])(&g_EngineVGui_141741310, -1, 0);

    if (g_pClient_14B37C3C0) {
        if (!reinterpret_cast<InitClientFn>(g_pClient_14B37C3C0->vtbl[0x20 / 8])(
                g_pClient_14B37C3C0, reinterpret_cast<void*>(ClientPostVideoCB_140295850), &g_ClientState_141809DA0)) {
            Sys_Error("Client.dll Init_PostVideo() in library client failed.");
        }
    }

    if (g_pServer_141732048)
        reinterpret_cast<VoidFn>(g_pServer_141732048->vtbl[0xb0 / 8])(g_pServer_141732048);

    if (g_pClient_14B37C3C0)
        reinterpret_cast<VoidFn>(g_pClient_14B37C3C0->vtbl[0x28 / 8])(g_pClient_14B37C3C0);

    reinterpret_cast<VoidFn>(g_EngineVGui_141741310.vtbl[0xc0 / 8])(&g_EngineVGui_141741310);

    if (g_pServer_141732048)
        reinterpret_cast<VoidFn>(g_pServer_141732048->vtbl[0xc0 / 8])(g_pServer_141732048);

    if (reinterpret_cast<CheckParmFn>(GetCmdLine()->vtbl[0x58 / 8])(GetCmdLine(), "-profileinit"))
        ExecCmd("quit\n");

    if (g_pPreloadVar_141739818->intValue != 0) {
        const char* names[2] = { "basic_vs40", "basic_ps50" };
        i32 indices[8] = { 2880, 27456, -1, -1, 9, 1545, 585, 6153 };
        i32* pIdx = indices;
        for (size_t n = 0; n < 2; ++n) {
            const char* name = names[n];
            for (i32 j = 0; j < 4; ++j, ++pIdx) {
                if (*pIdx >= 0) {
                    using PreloadFn = void(__fastcall*)(Iface*, const char*, i32);
                    reinterpret_cast<PreloadFn>(g_pMatSys_14D40B378->vtbl[0x2a8 / 8])(g_pMatSys_14D40B378, name, *pIdx);
                }
                reinterpret_cast<SetModeFn>(g_EngineVGui_141741310.vtbl[0x58 / 8])(&g_EngineVGui_141741310, -1, 0);
            }
        }
    }

    if (g_pCleanupGate_14B383388 && g_bCleanupFlag_1666ED025) {
        g_bCleanupFlag_1666ED025 = 0;
        reinterpret_cast<VoidFn>(g_pCleanup0_1666EDE80->vtbl[0x68 / 8])(g_pCleanup0_1666EDE80);
        reinterpret_cast<VoidFn>(g_pCleanup1_16709BBE0->vtbl[0x68 / 8])(g_pCleanup1_16709BBE0);
        reinterpret_cast<VoidFn>(g_pCleanup2_1666EDE30->vtbl[0x68 / 8])(g_pCleanup2_1666EDE30);
        reinterpret_cast<VoidFn>(g_pCleanup3_16705B978->vtbl[0x68 / 8])(g_pCleanup3_16705B978);
        reinterpret_cast<VoidFn>(g_pCleanup4_16705B860->vtbl[0x68 / 8])(g_pCleanup4_16705B860);
        g_pCleanup0_1666EDE80 = nullptr;
        g_pCleanup1_16709BBE0 = nullptr;
        g_pCleanup2_1666EDE30 = nullptr;
        g_pCleanup3_16705B978 = nullptr;
        g_pCleanup4_16705B860 = nullptr;
    }
}
