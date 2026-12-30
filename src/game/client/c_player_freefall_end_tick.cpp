#include <cstring>
#include <intrin.h>
#include "vscript/script_instance.h"

namespace ClientFreefall
{
struct Player
{
    byte data[0x4098];
    int state;
    byte reserved[8];
    float startTick, endTick;
};

struct Globals { byte pad[0x10]; float tick; };
struct ScriptArgument { void* instance; unsigned data; u16 flags, type; };
extern "C" Globals* g_Globals_14171F448;
extern "C" void* g_ClientVM_14D4D9700;
extern "C" void* g_Callback_1417231B8;
extern "C" void* GetScriptInstance_1407D9330(Player*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);

static FORCEINLINE void Notify(Player* player, void* callback)
{
    if (!callback)
        return;
    ScriptArgument argument;
    void* instance = GetScriptInstance_1407D9330(player);
    argument.flags = 0;
    argument.type = 0x23;
    argument.instance = instance;
    CallScript_141055BF0(g_ClientVM_14D4D9700, callback, &argument, 1, nullptr, nullptr);
}

// @decomp va=0x140870f60 symbol=SetFreefallEndTick_140870F60 status=cleaned name=SetFreefallEndTick subsys=client_entities
extern "C" DECOMP_NOINLINE void SetFreefallEndTick_140870F60(Player* player)
{
    if (!player->state)
        ScriptBinding::SQ_ReportError_1408DDB70("Player is not currently in freefall");
    Globals* globals = g_Globals_14171F448;
    player->state = 1;
    u32 bits;
    std::memcpy(&bits, &globals->tick, sizeof(bits));
    u32 copy;
    _addcarry_u32(0, bits, 0, &copy);
    std::memcpy(&player->endTick, &copy, sizeof(copy));
    Notify(player, g_Callback_1417231B8);
}
}
