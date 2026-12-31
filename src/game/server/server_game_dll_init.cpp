// @decomp-ltcg
// Source Engine server_and_world: Initializes the server game DLL interfaces, ConVars, game systems, and camo skin data.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
#include <string.h>

namespace ServerDllInit
{
struct ICvar
{
    struct VTable
    {
        void* pad00[0x40 / 8];
        int (*AllocateDLLIdentifier)(ICvar*);           // 0x40
        void* pad48;
        void (*RegisterConCommand)(ICvar*, void*, int); // 0x50
        void* pad58[0x28 / 8];
        void* (*FindVar)(ICvar*, const char*);          // 0x80
        void* pad88[0xb8 / 8];
        void (*ProcessQueuedMaterialThreadConVarSets)(ICvar*); // 0x140
    }* vtbl;
};

struct IEngineServer
{
    struct VTable
    {
        void* pad00[0x18 / 8];
        bool (*IsDedicatedServer)(IEngineServer*);      // 0x18
    }* vtbl;
};

struct ICVarCallbacks
{
    struct VTable
    {
        void* pad00[0x48 / 8];
        void (*InstallGlobalChangeCallback)(ICVarCallbacks*, void*); // 0x48
    }* vtbl;
};

struct ConCommandBase
{
    struct VTable
    {
        void* pad00[0x18 / 8];
        void (*AddFlags)(ConCommandBase*, int flags);   // 0x18
        void* pad20[0x48 / 8];
        void (*Init)(ConCommandBase*);                  // 0x68
    }* vtbl;
    ConCommandBase* next;                               // 0x08
};

struct IGameSystem
{
    struct VTable
    {
        void* pad00;
        bool (*Init)(IGameSystem*);                     // 0x08
    }* vtbl;
    IGameSystem* next;                                  // 0x08
};

struct CUtlVectorGS
{
    IGameSystem** data;                                 // 0x00
    s64 capacity;                                       // 0x08
    s64 growSize;                                       // 0x10
    int count;                                          // 0x18
    int pad1c;                                          // 0x1c
};

struct Pair
{
    int a, b;
};

struct SlotBucket
{
    Pair pairs[64];                                     // 0x000
    u8 rest[0x84];                                      // 0x200
};
static_assert(sizeof(SlotBucket) == 0x284, "SlotBucket size");

struct WriteLock
{
    volatile long value;
    unsigned owner;
};

struct CUtlMemoryRaw
{
    void* ptr;                                          // 0x00
    u64 allocCount;                                     // 0x08
    u32 growSize;                                       // 0x10
    u32 pad14;                                          // 0x14
    void* alloc;                                        // 0x18
};

struct SkinTable
{
    u8 pad00[0x10];
    u64 count;                                          // 0x10
};

struct ServerLog
{
    u8 pad00[0x29a];
    u8 flag29a;                                         // 0x29a
};

struct FloatSink
{
    struct VTable
    {
        void (*Set)(FloatSink*, u32);
    }* vtbl;
};

struct FloatStore
{
    float value;
    u8 pad04[4];
    u8 cs[0x28];
};

struct GlobalInterfacePtrs
{
    void* a;
    void* b;
    void* c;
};

extern "C"
{
    extern ICvar* g_pCVar_14D40B300;
    extern ICvar* g_pCVarAlt_14D40B2F8;
    extern ICvar* g_pCVarSrv_14D40B348;
    extern u8 g_EngineCVar_141F0EC60[];
    extern int g_CVarInitCount_14D40B2D4;
    extern u8 g_CVarRegistered_168590DFE;
    extern void* g_ServerConVars_14D4EB6C0[4];

    extern void* g_pMDLCache_14D40B328;
    extern void* g_pSrvEngine_14D4ECC40;
    extern u8 g_SrvEngineImpl_141731D58[];
    extern IEngineServer* g_pEngineServer_14D4EC388;
    extern u8 g_EngineServerImpl_141732B48[];
    extern void* g_pSrvSound_14D4ECBA0;
    extern u8 g_SrvSoundImpl_14173EAD0[];
    extern void* g_pSrvTrace_14D4EC4D0;
    extern u8 g_SrvTraceImpl_141744E78[];
    extern void* g_pSrvEvents_14D4EC4C0;
    extern u8 g_SrvEventsImpl_141732148[];
    extern void* g_pServerEntList_14D4EC360;
    extern u8 g_ServerEntListImpl_141731448[];
    extern void* g_pSrvPhys_14D4EC380;
    extern u8 g_SrvPhysImpl_141730738[];
    extern void* g_pSrvGlobal_14D4ECC48;
    extern u8 g_SrvGlobalImpl_1635A3C90[];
    extern void* g_pDedServer_14D4EC358;
    extern u8 g_DedServerImpl_141741310[];

    extern FloatSink g_FloatSink_14241D000;
    extern FloatStore g_StartTime_142394240;
    extern SlotBucket g_Buckets_16952B364[100];

    extern u8 g_SkipGlobalInit_14D403A2A;
    extern void* g_pGlobals_14D4EC368;
    extern GlobalInterfacePtrs g_Factories_16953AEA8;

    extern u8 g_ConCmdInitDone_14D40BB0A;
    extern int g_ConCmdFlag_14D40BB0C;
    extern ConCommandBase* g_pConCmdHead_14D40E7C0;
    extern int g_ConCmdDllId_14171C19C;
    extern void* g_pConCmdAccessor_14D40E7C8;
    extern u8 g_ConCmdAccessorImpl_14239FCC8[];

    extern void* g_pDevVar_14D4ECBE8;
    extern void* g_pCheatsVar_14D4EC390;
    extern void* g_pCommentaryVar_14D4ECBB8;
    extern ICVarCallbacks* g_pCVarCallbacks_1423948C0;
    extern u8 g_Cb0_1427B7930[];
    extern u8 g_Cb1_14238E340[];
    extern u8 g_Cb2_1427B05B0[];
    extern u8 g_Cb3_142392EE0[];
    extern u8 g_Cb4_142391228[];
    extern u8 g_Cb5_1427B69E8[];

    extern ServerLog* g_pServerLog_14D4ECFE0;
    extern u8 g_ServerSRW_169583080[];
    extern IGameSystem g_GS0_1657893A0;
    extern IGameSystem g_GS1_1423CAE70;
    extern IGameSystem g_GS2_1423889F8;
    extern IGameSystem* g_pPendingGS_14D4E6F30;
    extern IGameSystem* g_pPendingGS2_14D4E6F20;
    extern CUtlVectorGS g_GameSystems_142371A98;
    extern u8 g_GSInited_14D4E6D4D;
    extern int g_GSFlag0_14D4E6F1C;
    extern int g_GSFlag1_14D4E6F44;

    extern u16 g_SkinSyms_142371A50[];
    extern const char* g_SkinNames_14131AE50[35];
    extern WriteLock g_SymLock_1634F4388;
    extern u8 g_SymTable_1634F4328[];

    extern u8 g_MemAlloc_14171C180[];
    extern CUtlMemoryRaw g_CamoBufA_16953AE80;
    extern CUtlMemoryRaw g_CamoBufB_16952B2C0;
    extern SkinTable* g_pCamoSkins_14D4EE8A8;

    __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
    __declspec(dllimport) void __stdcall InitializeSRWLock(void*);
    __declspec(dllimport) unsigned __stdcall GetCurrentThreadId();

    double Plat_FloatTime_140466C00();
    void InitGlobalTables_14042FE00();
    bool InitServerSub_140F4F280();
    void AddGameSystem_140BBF1B0(IGameSystem* gs);
    void SetModuleTag_14049DB10(const char* tag);
    void InitGameSystemsPre_140BCBF90();
    bool InitExtraSub_14103DDF0();
    void InitSubA_140B38FC0();
    void InitSubB_140B881E0();
    void WaitForWrite_1404630A0(volatile long*);
    void InsertSym_140480280(void*, u16*, const char*);
    void InitSubC_140FB2F10();
    u64 HashAligned_14046CD60(const char*);
    u64 HashUnaligned_14046CD70(const char*);
    SkinTable* LookupSkinTable_140442170(u64 hash);
    void Warning_1401EAF50(int level, const char* fmt, ...);
    void InitSubD_140C9DAB0();
    void InitSubE_140C12A10();
}

static FORCEINLINE bool InitAllGameSystems()
{
    for (int i = 0; i < g_GameSystems_142371A98.count; ++i)
    {
        if (!g_GameSystems_142371A98.data[i]->vtbl->Init(g_GameSystems_142371A98.data[i]))
            return false;
    }
    return true;
}

static FORCEINLINE int FindGS(IGameSystem* gs)
{
    for (int i = 0; i < g_GameSystems_142371A98.count; ++i)
    {
        if (g_GameSystems_142371A98.data[i] == gs)
            return i;
    }
    return -1;
}

static FORCEINLINE void AddGSIfMissing(IGameSystem* gs)
{
    if (FindGS(gs) == -1)
        AddGameSystem_140BBF1B0(gs);
}
} // namespace ServerDllInit

// @decomp va=0x140d550a0 symbol=CServerGameDLL_DLLInit_140D550A0 status=cleaned name=CServerGameDLL__DLLInit subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CServerGameDLL_DLLInit_140D550A0(
    void* self, void* engineFactory, void* physicsFactory, void* fileSystemFactory, void* pGlobals)
{
    using namespace ServerDllInit;

    ICvar* cvar = g_pCVar_14D40B300 ? g_pCVar_14D40B300 : reinterpret_cast<ICvar*>(g_EngineCVar_141F0EC60);
    g_pCVar_14D40B300 = cvar;
    ++g_CVarInitCount_14D40B2D4;

    if (g_pCVarAlt_14D40B2F8 && !g_CVarRegistered_168590DFE)
    {
        for (int i = 0; i < 4; ++i)
            g_pCVarAlt_14D40B2F8->vtbl->RegisterConCommand(g_pCVarAlt_14D40B2F8, g_ServerConVars_14D4EB6C0[i], i);
        cvar = g_pCVar_14D40B300;
        g_CVarRegistered_168590DFE = 1;
    }

    if (!cvar)
        return false;

    g_pSrvEngine_14D4ECC40 = g_SrvEngineImpl_141731D58;
    g_pEngineServer_14D4EC388 = reinterpret_cast<IEngineServer*>(g_EngineServerImpl_141732B48);
    g_pSrvSound_14D4ECBA0 = g_SrvSoundImpl_14173EAD0;
    g_pSrvTrace_14D4EC4D0 = g_SrvTraceImpl_141744E78;
    g_pSrvEvents_14D4EC4C0 = g_SrvEventsImpl_141732148;
    g_pServerEntList_14D4EC360 = g_ServerEntListImpl_141731448;
    g_pSrvPhys_14D4EC380 = g_SrvPhysImpl_141730738;
    g_pSrvGlobal_14D4ECC48 = g_SrvGlobalImpl_1635A3C90;

    if (!g_pMDLCache_14D40B328)
        return false;

    IEngineServer* es = reinterpret_cast<IEngineServer*>(g_EngineServerImpl_141732B48);
    g_pDedServer_14D4EC358 = es->vtbl->IsDedicatedServer(es) ? g_pDedServer_14D4EC358 : g_DedServerImpl_141741310;

    float now = static_cast<float>(Plat_FloatTime_140466C00());
    u32 absBits;
    memcpy(&absBits, &now, 4);
    absBits &= 0x7fffffffu;
    g_FloatSink_14241D000.vtbl->Set(&g_FloatSink_14241D000, absBits);
    EnterCriticalSection(g_StartTime_142394240.cs);
    memcpy(&g_StartTime_142394240.value, &absBits, 4);
    LeaveCriticalSection(g_StartTime_142394240.cs);

    SlotBucket* b = g_Buckets_16952B364;
    for (int n = 0; n < 100; ++n, ++b)
    {
        for (u64 i = 0; i < 64; ++i)
        {
            b->pairs[i].a = -1;
            b->pairs[i].b = -1;
        }
    }

    g_pGlobals_14D4EC368 = pGlobals;
    if (!g_SkipGlobalInit_14D403A2A)
        InitGlobalTables_14042FE00();

    GlobalInterfacePtrs factories;
    factories.a = engineFactory;
    factories.b = physicsFactory;
    factories.c = fileSystemFactory;
    g_Factories_16953AEA8 = factories;

    if (g_pCVarSrv_14D40B348 && !g_ConCmdInitDone_14D40BB0A)
    {
        g_ConCmdInitDone_14D40BB0A = 1;
        g_ConCmdFlag_14D40BB0C = 4;
        g_ConCmdDllId_14171C19C = g_pCVarSrv_14D40B348->vtbl->AllocateDLLIdentifier(g_pCVarSrv_14D40B348);
        g_pConCmdAccessor_14D40E7C8 = g_ConCmdAccessorImpl_14239FCC8;
        ConCommandBase* cur = g_pConCmdHead_14D40E7C0;
        while (cur)
        {
            ConCommandBase* next = cur->next;
            PointerOps::ThroughSimd(cur->vtbl)->AddFlags(cur, g_ConCmdFlag_14D40BB0C);
            cur->vtbl->Init(cur);
            cur = next;
        }
        g_pCVarSrv_14D40B348->vtbl->ProcessQueuedMaterialThreadConVarSets(g_pCVarSrv_14D40B348);
        g_pConCmdHead_14D40E7C0 = nullptr;
    }

    g_pDevVar_14D4ECBE8 = g_pCVar_14D40B300->vtbl->FindVar(g_pCVar_14D40B300, "developer");
    if (!InitServerSub_140F4F280())
        return false;

    g_pCheatsVar_14D4EC390 = g_pCVarSrv_14D40B348->vtbl->FindVar(g_pCVarSrv_14D40B348, "sv_cheats");
    if (!g_pCheatsVar_14D4EC390)
        return false;

    g_pCommentaryVar_14D4ECBB8 = g_pCVarSrv_14D40B348->vtbl->FindVar(g_pCVarSrv_14D40B348, "commentary");
    g_pCVarSrv_14D40B348->vtbl->FindVar(g_pCVarSrv_14D40B348, "host_thread_mode");

    ICVarCallbacks* cbs = reinterpret_cast<ICVarCallbacks*>(&g_pCVarCallbacks_1423948C0);
    cbs->vtbl->InstallGlobalChangeCallback(cbs, g_Cb0_1427B7930);
    cbs->vtbl->InstallGlobalChangeCallback(cbs, g_Cb1_14238E340);
    cbs->vtbl->InstallGlobalChangeCallback(cbs, g_Cb2_1427B05B0);
    cbs->vtbl->InstallGlobalChangeCallback(cbs, g_Cb3_142392EE0);
    cbs->vtbl->InstallGlobalChangeCallback(cbs, g_Cb4_142391228);
    cbs->vtbl->InstallGlobalChangeCallback(cbs, g_Cb5_1427B69E8);

    g_pServerLog_14D4ECFE0->flag29a = 0;
    InitializeSRWLock(g_ServerSRW_169583080);

    AddGameSystem_140BBF1B0(&g_GS0_1657893A0);
    AddGameSystem_140BBF1B0(&g_GS1_1423CAE70);
    AddGameSystem_140BBF1B0(&g_GS2_1423889F8);

    if (g_pDedServer_14D4EC358)
        SetModuleTag_14049DB10("GAMEDLL");

    InitGameSystemsPre_140BCBF90();

    for (IGameSystem* cur = g_pPendingGS_14D4E6F30; cur; cur = cur->next)
        AddGSIfMissing(cur);
    g_pPendingGS_14D4E6F30 = nullptr;

    for (IGameSystem* cur = g_pPendingGS2_14D4E6F20; cur; cur = cur->next)
        AddGSIfMissing(cur);
    g_pPendingGS_14D4E6F30 = nullptr;
    g_GSInited_14D4E6D4D = 1;

    bool allOk = InitAllGameSystems();
    bool ok = allOk;
    if (!InitExtraSub_14103DDF0())
        ok = false;
    g_GSFlag0_14D4E6F1C = 0;
    InitSubA_140B38FC0();
    g_GSFlag1_14D4E6F44 = 0;
    InitSubB_140B881E0();

    u16* symOut = g_SkinSyms_142371A50;
    for (int i = 0; i < 35; ++i, ++symOut)
    {
        const char* name = g_SkinNames_14131AE50[i];
        if (!(g_SymLock_1634F4388.value & 0x10000) && !_InterlockedCompareExchange(&g_SymLock_1634F4388.value, 0x10000, 0))
            g_SymLock_1634F4388.owner = GetCurrentThreadId();
        else
            WaitForWrite_1404630A0(&g_SymLock_1634F4388.value);
        u16 sym;
        InsertSym_140480280(g_SymTable_1634F4328, &sym, name);
        *symOut = sym;
        *reinterpret_cast<volatile u64*>(&g_SymLock_1634F4388) = 0;
    }

    InitSubC_140FB2F10();

    g_CamoBufA_16953AE80.ptr = nullptr;
    g_CamoBufA_16953AE80.allocCount = 0;
    g_CamoBufA_16953AE80.growSize = 8;
    g_CamoBufA_16953AE80.pad14 = 0x400;
    g_CamoBufA_16953AE80.alloc = g_MemAlloc_14171C180;

    g_CamoBufB_16952B2C0.ptr = nullptr;
    g_CamoBufB_16952B2C0.allocCount = 0;
    g_CamoBufB_16952B2C0.growSize = 8;
    g_CamoBufB_16952B2C0.pad14 = 0x400;
    g_CamoBufB_16952B2C0.alloc = g_MemAlloc_14171C180;

    const char* camoPath = "texture_list/camo_skins.rpak";
    u64 (*hashFn)(const char*) = (reinterpret_cast<u64>(camoPath) & 3) ? HashUnaligned_14046CD70 : HashAligned_14046CD60;
    u64 hash = hashFn(camoPath);
    SkinTable* tbl = hash ? LookupSkinTable_140442170(hash) : nullptr;
    g_pCamoSkins_14D4EE8A8 = tbl;
    if (tbl->count > 0x200)
        Warning_1401EAF50(5, "Too many skins in '%s' max is %d\n", camoPath, 0x200);

    InitSubD_140C9DAB0();
    InitSubE_140C12A10();
    return ok;
}
