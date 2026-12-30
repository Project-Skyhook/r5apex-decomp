// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <stddef.h>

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
    float speed;
    int state;
    float startTime;
};

extern "C" Globals* g_globals_14D4EC368;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void Adjust_140872A90(float, float, float, float, bool, float*, float*);

static FORCEINLINE void NetworkStateChanged(Player* player)
{
    int index = player->index;
    if ((short)index != -1)
        _InterlockedOr16(g_globals_14D4EC368->flags + (short)index + 32, 0x200);
}
}

using namespace ServerPlayerMotion;

// @decomp va=0x140c019e0 size=235 symbol=AdjustPlayerMotion_140C019E0 status=cleaned name=sub_140c019e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AdjustPlayerMotion_140C019E0(Player* player, float a, float b, float c, float d)
{
    if (!player || !player->methods->IsPlayer(player))
    {
        DevWarning_8ddb70("First argument was not a player\n");
        return;
    }
    bool active = player->state == 2;
    float* direction = player->direction;
    NetworkStateChanged(reinterpret_cast<Player*>(reinterpret_cast<u8*>(direction) - offsetof(Player, direction)));
    float* motion = player->motion;
    NetworkStateChanged(reinterpret_cast<Player*>(reinterpret_cast<u8*>(motion) - offsetof(Player, motion)));
    Adjust_140872A90(a, b, c, d, active, direction, motion);
}
