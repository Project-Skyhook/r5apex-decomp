// @decomp-flags /fp:precise
#include <intrin.h>
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}


namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

struct Player
{
    byte pad[0x58];
    short slot;
    byte gap[0x234 - 0x5a];
    unsigned flags;
    byte gap2[0x6300 - 0x238];
    int state;
};
struct Players { byte pad[0x3c040]; Player* list[65536]; };
struct Game
{
    byte pad[0x34];
    int maxPlayers;
    int unused;
    int mode;
    byte pad2[0x38];
    Players* players;
};
struct Engine
{
    struct Methods
    {
        byte pad[0x50];
        float (*Latency)(Engine*, int, int);
        float (*Loss)(Engine*, int, int);
        byte gap[0x1f0 - 0x60];
        bool (*IsLocal)(Engine*, int);
    }* methods;
};
extern "C" Game* g_Game_14D4EC368;
extern "C" Engine* g_Engine_14D4EC388;
extern "C" ConVar* g_UseRaw_1427BAA98;

static FORCEINLINE Player* GetPlayer(int slot)
{

    Game* game;
    if (slot > 0 && slot <= (game = g_Game_14D4EC368)->maxPlayers)
    {
        _ReadWriteBarrier();
        if (short(slot) == -1)
            return nullptr;
        Player* player = game->players->list[short(slot)];
        if (!player || player->state == 2)
            return nullptr;
        return player;
    }
    return nullptr;
}

static FORCEINLINE float Rate(ConVarRef& mp, ConVarRef& sp)
{
    return g_Game_14D4EC368->mode == 3 ? sp.variable->number : mp.variable->number;
}
}

// @decomp va=0x140e37470 symbol=ConnectionStats_140E37470 status=cleaned name=GetConnectionStats subsys=server_and_world
extern "C" DECOMP_NOINLINE void ConnectionStats_140E37470(int slot, int& ping, int& loss)
{
    Player* player = GetPlayer(slot);
    if (player &&
        !(_mm_cvtsi128_si32(_mm_cvtsi32_si128(player->flags >> 7)) & 1) && !g_Engine_14D4EC388->methods->IsLocal(g_Engine_14D4EC388, player->slot - 1))
    {
        static ConVarRef mp("sv_updaterate_mp");
        static ConVarRef sp("sv_updaterate_sp");
        float rate = 1.0f > Rate(mp, sp) ? 1.0f : Rate(mp, sp);
        float adjust = g_UseRaw_1427BAA98->value ? 0.0f : 1000.0f / rate;
        float latency = 1000.0f * g_Engine_14D4EC388->methods->Latency(g_Engine_14D4EC388, slot, 0) - adjust;
        float result;
        if (1.0f > latency)
            result = 1.0f;
        else
        {
            float high = 1000.0f;
            result = latency > high ? high : latency;
        }
        ping = int(result);
        loss = int(100.0f * g_Engine_14D4EC388->methods->Loss(g_Engine_14D4EC388, slot, 1));
        loss = loss < 0 ? 0 : loss > 100 ? 100 : loss;
    }
    else
    {
        ping = 0;
        loss = 0;
    }
}
