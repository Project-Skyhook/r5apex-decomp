// Server CServerGameClients helper: update client connection.
#include <intrin.h>
namespace ClientConnection
{
struct Edicts { char pad[0x40]; short flags[65536]; char gap[0x1c000]; void* entities[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x594 - 0x5a];
    int state;
    char gap2[0x6d24 - 0x598];
    bool pending;
};
struct Engine
{
    struct Methods
    {
        void* pad[62];
        void (*Notify)(Engine*, int);
        void* gap[77];
        void (*Restore)(Engine*, short, int);
    };
    Methods* methods;
};
extern Engine* engine_14D4EC388;
extern char g_BaseEntity_142895798, g_Player_142899260;
extern Player* Cast_14119FA5C(void*, int, void*, void*, int);
extern void Init_140DC0080(Player*);
extern void Update_140E39180(Player*);
extern void Reset_140DC7F40(Player*, int, int, int);
extern void Finish_140BEDD40(Player*);
extern void Notify_140D55D30();
}
using namespace ClientConnection;

// @decomp va=0x140d5ee50 symbol=UpdateClientConnection status=cleaned name=CServerGameClients::vfunc_2 subsys=server_and_world
extern "C" void UpdateClientConnection(void*, short index, bool restore)
{
    void* entity = index == -1 ? nullptr : gpGlobals_14D4EC368->edicts->entities[index];
    Player* player = Cast_14119FA5C(entity, 0, &g_BaseEntity_142895798, &g_Player_142899260, 0);
    if (restore)
        engine_14D4EC388->methods->Restore(engine_14D4EC388, index, player->state);
    else
    {
        Init_140DC0080(player);
        Update_140E39180(player);
        engine_14D4EC388->methods->Notify(engine_14D4EC388, player->index - 1);
        Reset_140DC7F40(player, 0, 0, 0);
        if (player->pending)
            Finish_140BEDD40(player);
        engine_14D4EC388->methods->Notify(engine_14D4EC388, player->index - 1);
    }
    Notify_140D55D30();
}
