// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Player
{
    byte pad[0x234];
    unsigned flags;
    byte pad2[0x6300 - 0x238];
    int state;
};
struct Entities
{
    byte pad[0x3c040];
    Player* players[32768];
};
struct Globals
{
    byte pad[0x34];
    int playerCount;
    int maxClients;
    byte pad2[0x78 - 0x3c];
    Entities* entities;
};
struct Engine
{
    struct Methods
    {
        void* pad[3];
        bool (*IsMultiplayer)(Engine*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[421];
        void (*Wake)(NPC*, bool);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions;
    byte pad2[0x5a6c - 0x5a38];
    int state;
    byte pad3[0x5a9c - 0x5a70];
    float wakeRadius;
    int reserved;
    int sleepState;
    unsigned sleepFlags;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Engine* g_Engine_14D4EC388;
extern "C" const Vector* Entity_AbsOrigin(void*);
static DECOMP_NOINLINE Player* PlayerByIndex_140E372E0(int index)
{
    Player* player = nullptr;
    if (index > 0 && index <= gpGlobals_14D4EC368->playerCount)
    {
        if (short(index) == -1)
            return nullptr;
        player = gpGlobals_14D4EC368->entities->players[short(index)];
        if (!player || player->state == 2)
            return nullptr;
    }
    return player;
}

extern "C" __declspec(dllexport) Player* KeepPlayerByIndex(int index)
{
    return PlayerByIndex_140E372E0(index);
}
extern "C" bool Visible_140CD4190(Player*, NPC*, unsigned, void*);
extern "C" void Sleep_140E8FB80(NPC*);

__forceinline bool InWakeRadius(NPC* npc, Player* player)
{
    const Vector& from = *Entity_AbsOrigin(npc);
    const Vector& to = *Entity_AbsOrigin(player);
    float x = to.x - from.x;
    float y = to.y - from.y;
    float z = to.z - from.z;
    return x*x + y*y + z*z <= npc->wakeRadius * npc->wakeRadius;
}
}

// @decomp va=0x140e8ba10 symbol=UpdateSleepState_140E8BA10 status=cleaned name=UpdateSleepState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateSleepState_140E8BA10(NPC* npc, bool inPVS)
{
    if (npc->sleepState > 0)
    {
        bool multiplayer = g_Engine_14D4EC388->methods->IsMultiplayer(g_Engine_14D4EC388);
        Globals* globals = gpGlobals_14D4EC368;
        Player* local;
        if (multiplayer)
            goto unavailable;
        local = nullptr;
        if (globals->playerCount >= 1)
        {
            local = globals->entities->players[1];
            if (!local || local->state == 2)
                goto unavailable;
        }
        if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(local))))
        {
unavailable:
            if (globals->maxClients > 1)
                npc->methods->Wake(npc, true);
            return;
        }
        if (npc->wakeRadius > _mm_cvtsd_f64(_mm_set_pd(0.1f, 0.1)) && !(local->flags & 0x8000))
        {
            if (InWakeRadius(npc, local))
            {
                npc->methods->Wake(npc, true);
                return;
            }
            globals = gpGlobals_14D4EC368;
        }
        if (npc->sleepState == 2)
        {
            if (inPVS)
                npc->methods->Wake(npc, true);
        }
        else if (npc->sleepState == 1)
        {
            if (npc->conditions & 0x18000)
                npc->methods->Wake(npc, true);
            else if (inPVS)
            {
                for (int i = 1; i <= globals->maxClients; ++i)
                {
                    Player* player = PlayerByIndex_140E372E0(i);
                    if (player && !(player->flags & 0x8000))
                    {
                        if (Visible_140CD4190(player, npc, 0x84081, nullptr))
                            npc->methods->Wake(npc, true);
                        globals = gpGlobals_14D4EC368;
                    }
                }
            }
        }
    }
    else if (npc->state != 6)
    {
        if ((npc->sleepFlags & 1) && !(static_cast<byte>(npc->conditions >> 1) & 1))
        {
            npc->sleepState = 2;
            Sleep_140E8FB80(npc);
        }
        _ReadWriteBarrier();
        if ((static_cast<byte>(npc->sleepFlags >> 1) & 1) && (static_cast<byte>(npc->conditions >> 1) & 1))
            npc->sleepFlags = (npc->sleepFlags & ~2u) | 1;
    }
}

