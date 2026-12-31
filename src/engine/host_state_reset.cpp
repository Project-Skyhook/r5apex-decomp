#include "tier0/pointer_bits.h"
#include <string.h>
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct HostState
{
    int current, next;
    void* mapGroup;
    void* mapId;
    void* levelData;
    char levelName[0x40];
    char landmark[0x100];
    char destination[0x100];
    float progress, elapsed;
    bool loading, clearMemory;
    int frame;
};
struct Game
{
    struct Methods
    {
        void* reserved[125];
        void (*LevelShutdown)(Game*, bool);
    }* methods;
};
struct Setting
{
    byte reserved[0x6c];
    int value;
};
extern "C" Game* g_Game_14B37C3C0;
extern "C" Setting* g_RestartMode_14173DD78;
extern "C" void GameShutdown_14023EDA0(HostState*);
}

// @decomp va=0x14023e7d0 symbol=ResetHostState_14023E7D0 status=cleaned name=ResetHostState subsys=engine_core
extern "C" DECOMP_NOINLINE void ResetHostState_14023E7D0(HostState* host)
{
    if (host->next != 6)
    {
        if (host->next == 5)
            GameShutdown_14023EDA0(host);
        else
        {
            if (g_Game_14B37C3C0)
                g_Game_14B37C3C0->methods->LevelShutdown(g_Game_14B37C3C0, false);
            host->current = 4;
            if (host->next != 6 || !g_RestartMode_14173DD78->value)
                host->next = 4;
        }
    }
    PointerOps::ThroughCarry(host)->progress = 1.0f;
    memset(&PointerOps::ThroughSimd(host)->elapsed, 0, sizeof(host->elapsed));
    host->levelName[0] = 0;
    host->destination[0] = 0;
    host->landmark[0] = 0;
    PointerOps::ThroughCarry(host)->loading = false;
    host->clearMemory = true;
    host->mapGroup = nullptr;
    host->mapId = nullptr;
    host->levelData = nullptr;
    host->frame = 0;
}
