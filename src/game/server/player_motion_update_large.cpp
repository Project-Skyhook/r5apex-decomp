// Server player motion state update helper.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerPlayerMotion
{
struct Globals
{
    u8 reserved[0x10];
    float time;
    u8 pad[0x64];
    short* flags;
};

struct Player
{
    struct Methods
    {
        void* reserved[0x2e8 / 8];
        bool (*IsPlayer)(Player*);
    }* methods;
    u8 pad08[0x50];
    u16 index;
    u8 pad5a[0x5f08 - 0x5a];
    void* context;
    u8 pad5f10[0x7b48 - 0x5f10];
    float direction[3];
    float motion[2];
    volatile float speed;
    int state;
    float startTime;
};

extern Globals* g_globals; // 0x14d4ec368
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void Update_1408723C0(float, float, float, float, float, void*, float*, float*);

static FORCEINLINE void NetworkStateChanged(Player* player)
{
    int index = player->index;
    if ((short)index != -1)
        _InterlockedOr16(g_globals->flags + (short)index + 32, 0x200);
}
}

using namespace ServerPlayerMotion;

// @decomp va=0x140c017e0 symbol=UpdatePlayerMotion_140C017E0 status=cleaned name=UpdatePlayerMotion subsys=server_and_world
extern "C" DECOMP_NOINLINE float UpdatePlayerMotion_140C017E0(Player* player, float a, float b, float c, float d)
{
    if (!player || !player->methods->IsPlayer(player))
    {
        ScriptError_1408DDB70("First argument was not a player\n");
        return b;
    }
    void* context = player->context;
    float result, speed;
    Update_1408723C0(a, b, player->speed, c, d, context, &result, &speed);
    NetworkStateChanged(player);
    player->speed = speed;
    return result;
}
