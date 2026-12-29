#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::ShouldDrawLocalPlayer.
// ---------------------------------------------------------------------------

namespace
{
struct ClientPlayer
{
    byte reserved[0x38];
    int index;
};

struct EngineClient
{
    struct Methods
    {
        void* slots[18];
        bool (*IsLocalPlayer)(EngineClient*, int);
    }* methods;
};

extern "C" EngineClient* g_EngineClient_14D412780;
extern "C" bool ShouldDrawPlayer_140674A50(ClientPlayer*);
}

// @decomp va=0x1405cce40 symbol=ShouldDrawLocalPlayer_1405CCE40 status=cleaned name=ClientModeShared::ShouldDrawLocalPlayer subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldDrawLocalPlayer_1405CCE40(void*, ClientPlayer* player)
{
    EngineClient* engine = g_EngineClient_14D412780;
    if (engine->methods->IsLocalPlayer(engine, player->index))
    {
        if (!ShouldDrawPlayer_140674A50(player))
            return false;
    }
    return true;
}
