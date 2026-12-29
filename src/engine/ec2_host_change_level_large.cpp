// Source Engine engine: HostState_ChangeLevelMP implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct State
{
    int next;
    byte reserved[24];
    char level[64];
    char landmark[256];
};
struct ClientState
{
    byte reserved[0x108ac0];
    unsigned job;
};
struct Engine
{
    struct Methods
    {
        void* reserved[80];
        bool (*IsDedicated)(Engine*);
    }* methods;
};
struct Game
{
    struct Methods
    {
        void* reserved[125];
        void (*LevelShutdown)(Game*, bool);
    }* methods;
};
struct Loader
{
    struct Methods
    {
        void* reserved;
        int (*IsValid)(Loader*, const char*);
    }* methods;
};
struct ConVar
{
    byte reserved[0x58];
    const char* text;
};
extern "C" unsigned g_PendingJob_14C05F538;
extern "C" ClientState* g_Client_1634DE408;
extern "C" Engine* g_Engine_14D40B390;
extern "C" Loader g_Loader_141732B48;
extern "C" Game* g_Game_14B37C3C0;
extern "C" State g_State_141736124;
extern "C" bool g_LevelLocked_14B37C844;
extern "C" unsigned g_LevelFlags_141737578;
extern "C" ConVar* g_Level_141737588;
extern "C" void Wait_14045BF20(unsigned, int, size_t);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void WaitForJob(unsigned& job)
{
    if (job)
    {
        Wait_14045BF20(job, 0, size_t(-1));
        job = 0;
    }
}
static FORCEINLINE const char* Level()
{
    if (g_LevelFlags_141737578 & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    const char* text = g_Level_141737588->text;
    return text ? text : "";
}
}

// @decomp va=0x14023e680 symbol=ChangeLevelMP_14023E680 status=cleaned name=HostState_ChangeLevelMP subsys=engine_core
extern "C" DECOMP_NOINLINE void ChangeLevelMP_14023E680(const char* level, const char* landmark)
{
    WaitForJob(g_PendingJob_14C05F538);
    WaitForJob(g_Client_1634DE408->job);
    if (!g_Engine_14D40B390->methods->IsDedicated(g_Engine_14D40B390) &&
        !g_Loader_141732B48.methods->IsValid(&g_Loader_141732B48, level))
        return;
    if (g_LevelLocked_14B37C844 && strcmp(Level(), level))
        return;
    Copy_1411BD6D0(g_State_141736124.level, level, 64);
    g_State_141736124.level[63] = 0;
    Copy_1411BD6D0(g_State_141736124.landmark, landmark, 256);
    g_State_141736124.landmark[255] = 0;
    if (g_Game_14B37C3C0)
        g_Game_14B37C3C0->methods->LevelShutdown(g_Game_14B37C3C0, true);
    g_State_141736124.next = 3;
}
