#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Globals
{
    byte pad[16];
    float curtime;
    byte pad2[0x40 - 20];
    int tick;
    float interval;
};
struct Engine
{
    struct Methods
    {
        void* slots[63];
        double (*Time)(Engine*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[395];
        void (*RunAI)(NPC*);
    }* methods;
    byte pad[0x8c - 8];
    int lastThinkTick;
    byte pad2[0x59c7 - 0x90];
    bool usingStandardThinkTime;
    float lastRealThinkTime;
    float lastThinkDuration;
    int tickBlocked;
    byte pad3[0x5bfc - 0x59d4];
    unsigned flags;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Engine* g_Engine_14D4EC388;
extern "C" int g_Tick_142851DF0;
extern "C" double g_StartTime_169583038;
extern "C" int g_Count_14D4ECF80;
extern "C" double g_TimeSpent_14D4ECFA0;
extern "C" void PrepareThink_140E8BCD0(NPC*);
extern "C" void SetNextThink_140B5CEC0(NPC*, float, void*);
extern "C" bool Check_140ED66E0(NPC*);
extern "C" void SetFlag_140E813C0(NPC*, unsigned, bool);
}

// @decomp va=0x140e8c560 symbol=NPCThink_140E8C560 status=cleaned name=NPCThink subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NPCThink_140E8C560(NPC* npc)
{
    PrepareThink_140E8BCD0(npc);
    Globals* globals = gpGlobals_14D4EC368;
    npc->usingStandardThinkTime = false;
    g_StartTime_169583038 = 0;
    g_Count_14D4ECF80 = 0;
    int tick = globals->tick;
    if (npc->tickBlocked == tick)
        goto blocked;
    if (tick != g_Tick_142851DF0)
    {
        g_TimeSpent_14D4ECFA0 = 0;
        g_Tick_142851DF0 = tick;
    }
    else if (g_TimeSpent_14D4ECFA0 > 0.01 &&
             globals->curtime - npc->lastRealThinkTime <= 0.25f)
    {
        npc->tickBlocked = tick;
blocked:
        SetNextThink_140B5CEC0(npc, globals->curtime, nullptr);
        return;
    }
    g_StartTime_169583038 = g_Engine_14D4EC388->methods->Time(g_Engine_14D4EC388);
    globals = gpGlobals_14D4EC368;
    npc->tickBlocked = -1;
    npc->lastThinkTick = int(npc->lastRealThinkTime / globals->interval + 0.5f);
    npc->methods->RunAI(npc);
    globals = gpGlobals_14D4EC368;
    npc->lastThinkDuration = _mm_cvtss_f32(_mm_set_ss(globals->curtime - npc->lastRealThinkTime));
    const double start = g_StartTime_169583038;
    npc->lastRealThinkTime = globals->curtime;
    if (start != 0)
        g_TimeSpent_14D4ECFA0 += g_Engine_14D4EC388->methods->Time(g_Engine_14D4EC388) - g_StartTime_169583038;
    bool active;
    if (npc->flags & 0xc00)
        active = false;
    else
        active = Check_140ED66E0(npc);
    SetFlag_140E813C0(npc, 0x80, active);
}
