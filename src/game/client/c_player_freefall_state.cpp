#include <intrin.h>
#include "vscript/script_instance.h"

namespace ClientFreefall
{
struct Player
{
    byte data[0x4098];
    int state;
    int reserved;
    int freefallEndTick;
    int startTick, endTick;
};

struct Globals { byte pad[0x10]; int tick; };
struct ScriptArgument { void* instance; unsigned data; u16 flags, type; };
extern "C" Globals* g_Globals_14171F448;
extern "C" void* g_ClientVM_14D4D9700;
extern "C" void* g_Callback_141723198;
extern "C" void* GetScriptInstance_1407D9330(Player*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);

static FORCEINLINE bool Notify(Player* player, void* callback)
{
    if (!callback)
        return false;
    ScriptArgument argument;
    void* instance = GetScriptInstance_1407D9330(player);
    argument.flags = 0;
    argument.type = 0x23;
    argument.instance = instance;
    CallScript_141055BF0(g_ClientVM_14D4D9700, callback, &argument, 1, nullptr, nullptr);
    return true;
}

// @decomp va=0x140870ed0 symbol=SetFreefallStartTick_140870ED0 status=cleaned name=SetFreefallStartTick subsys=client_entities
extern "C" DECOMP_NOINLINE void SetFreefallStartTick_140870ED0(Player* player)
{
    if (!player->state)
        ScriptBinding::SQ_ReportError_1408DDB70("Player is not currently in freefall");
    Globals* globals = g_Globals_14171F448;
    player->state = 2;
    const int tick = globals->tick;
    _ReadBarrier();
    player->startTick = tick;
    Notify(player, g_Callback_141723198);
}

extern "C" void* g_OnTransition_1417231B8;
extern "C" void* g_OnEnd_141723158;
extern "C" void Update_1407C31C0(Player*);

// @decomp va=0x140870d70 symbol=EndFreefall_140870D70 status=cleaned name=EndFreefall subsys=client_entities
extern "C" DECOMP_NOINLINE void EndFreefall_140870D70(Player* player)
{
    if (!player->state)
        ScriptBinding::SQ_ReportError_1408DDB70("Player is not currently in freefall");
    Update_1407C31C0(player);
    if (!player->state)
        ScriptBinding::SQ_ReportError_1408DDB70("Player is not currently in freefall");

    Globals* globals = g_Globals_14171F448;
    player->state = 1;
    player->endTick = globals->tick;
    if (Notify(player, g_OnTransition_1417231B8))
        globals = g_Globals_14171F448;

    player->state = 0;
    player->freefallEndTick = globals->tick;
    Notify(player, g_OnEnd_141723158);
}
}
