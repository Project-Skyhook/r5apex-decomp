// Server CServerGameClients helper: set client info.
#include <intrin.h>
namespace GameClients
{
struct Edicts { char pad[0x40]; short flags[65536]; char gap[0x1c000]; void* entities[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x5ee8 - 0x5a];
    unsigned __int64 id;
    bool active;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern char g_BaseEntity_142895798, g_Player_142899260;
extern Player* Cast_14119FA5C(void*, int, void*, void*, int);
}
using namespace GameClients;

// @decomp va=0x140d5fad0 symbol=SetClientInfo status=cleaned name=CServerGameClients::vfunc_12 subsys=server_and_world
extern "C" void SetClientInfo(void*, short index, bool active, unsigned __int64 id)
{
    void* entity = index == -1 ? nullptr : gpGlobals_14D4EC368->edicts->entities[index];
    Player* player = Cast_14119FA5C(entity, 0, &g_BaseEntity_142895798, &g_Player_142899260, 0);
    if (player->id != id)
    {
        player->Changed();
        player->id = id;
    }
    if (player->active != active)
    {
        player->Changed();
        player->active = active;
    }
}
