#include "tier0/platform.h"

namespace
{
struct EngineServer;
struct EngineMethods { void* earlier[3]; bool (*Query)(EngineServer*); };
struct EngineServer { EngineMethods* methods; };
struct EventManager;
struct EventMethods { void* earlier; void (*Dispatch)(EventManager*, s32); };
struct EventManager { EventMethods* methods; };
extern "C" s32 g_nGameSystemCount_142371AB0;
extern "C" u8** g_ppGameSystems_142371A98;
extern "C" void DispatchGameSystem_1403CC3B0(u8*);
extern "C" EngineServer* g_pEngineServer_14D4EC388;
extern "C" EventManager* g_pGameEventMgr_14D4EC358;
}

// @decomp va=0x140d559a0 size=121 symbol=CServerGameDLL_GameShutdown_140D559A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_GameShutdown_140D559A0(u8* self)
{
    (void)self;
    const s64 count = g_nGameSystemCount_142371AB0;
    if (count > 0)
    {
        s64 i = 0;
        do
        {
            DispatchGameSystem_1403CC3B0(g_ppGameSystems_142371A98[i]);
            ++i;
        } while (i < count);
    }
    if (g_pEngineServer_14D4EC388 && !g_pEngineServer_14D4EC388->methods->Query(g_pEngineServer_14D4EC388))
    {
        if (g_pGameEventMgr_14D4EC358)
            g_pGameEventMgr_14D4EC358->methods->Dispatch(g_pGameEventMgr_14D4EC358, 5);
    }
}
