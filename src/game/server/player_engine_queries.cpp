// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct ServerEngine;
struct ServerMethods
{
    void* pad00[3];
    int (*Query)(ServerEngine*);
    void* pad20[(0x1b0 - 0x20) / 8];
    float (*GetPlayerValue)(ServerEngine*, int);
    bool (*GetPlayerFlag)(ServerEngine*, int);
};
struct ServerEngine { ServerMethods* methods; };
extern "C" ServerEngine* g_Engine_14D4EC388;

struct Player
{
    byte pad[0x58];
    s16 edict;

    int Index() const
    {
        return edict != -1 ? edict : 0;
    }
};
}

// @decomp va=0x140dd75c0 size=115 symbol=Player_HasUnflaggedValue_140DD75C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Player_HasUnflaggedValue_140DD75C0(const Player* player)
{
    int index = player->Index();
    if (g_Engine_14D4EC388->methods->GetPlayerValue(g_Engine_14D4EC388, index) != 0.0f &&
        g_Engine_14D4EC388->methods->GetPlayerFlag(g_Engine_14D4EC388, player->Index()) == false)
        return true;
    return false;
}

// @decomp va=0x140dd7640 size=113 symbol=Player_HasFlaggedValue_140DD7640 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Player_HasFlaggedValue_140DD7640(const Player* player)
{
    int index = player->Index();
    if (g_Engine_14D4EC388->methods->GetPlayerValue(g_Engine_14D4EC388, index) != 0.0f &&
        g_Engine_14D4EC388->methods->GetPlayerFlag(g_Engine_14D4EC388, player->Index()) == true)
        return true;
    return false;
}

// @decomp va=0x140e0a1e0 size=14 symbol=QueryServerEngine_140E0A1E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int QueryServerEngine_140E0A1E0()
{
    return g_Engine_14D4EC388->methods->Query(g_Engine_14D4EC388);
}
