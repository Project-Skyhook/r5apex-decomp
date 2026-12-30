#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct EntityTable
{
    u8 pad[0x3c040];
    u8* entities[32768];
};
struct Globals
{
    u8 pad[0x34];
    int maxClients;
    u8 gap[0x40];
    EntityTable* table;
};
extern "C" Globals* g_pGlobals_14D4EC368;
extern "C" void Script_DispatchPlayer_140B38440(VM*, u8*);

static FORCEINLINE u8* FindPlayer(int idx)
{
    u8* player = nullptr;
    if (idx > 0 && idx <= g_pGlobals_14D4EC368->maxClients)
    {
        const s16 slot = static_cast<s16>(idx);
        if (slot == -1)
            return nullptr;
        player = g_pGlobals_14D4EC368->table->entities[slot];
        if (!player || *reinterpret_cast<int*>(player + 0x6300) == 2)
            return nullptr;
    }
    return player;
}
}

// @decomp va=0x140bc7300 symbol=SQ_GetPlayerByIndexAndDispatch_140BC7300 status=cleaned subsys=particles
extern "C" int SQ_GetPlayerByIndexAndDispatch_140BC7300(VM* vm)
{
    const Value& arg = vm->args[1];
    int idx = arg.type == 0x5000002 ? arg.integer : static_cast<int>(arg.number);
    Script_DispatchPlayer_140B38440(vm, FindPlayer(idx + 1));
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
