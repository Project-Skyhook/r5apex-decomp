#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Player
{
    struct Methods
    {
        void* pad[0x2e8 / 8];
        bool (*IsPlayer)(Player*);
    }* methods;
    byte pad[0x5f08 - 8];
    byte* settings;
    byte gap[0x7b60 - 0x5f10];
    int mode;
};

extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" float ComputePlayerVal4_140872630(float, float, float, float, byte*, bool);
}

// @decomp va=0x140c018d0 symbol=Player_ComputeScaledVal4_140C018D0 status=cleaned name=Player_ComputeScaledVal4 subsys=server_and_world
extern "C" DECOMP_NOINLINE float Player_ComputeScaledVal4_140C018D0(Player* player, float a, float b, float c, float d)
{
    if (!player || !player->methods->IsPlayer(player))
    {
        Warning_1408DDB70("First argument was not a player\n");
        return a;
    }
    u64 playerLateBits;
    _addcarry_u64(0, reinterpret_cast<u64>(player), 0, &playerLateBits);
    player = reinterpret_cast<Player*>(playerLateBits);
    bool flag = (player->mode == 2);
    u64 playerValue;
    _addcarry_u64(0, reinterpret_cast<u64>(player), 0, &playerValue);
    player = reinterpret_cast<Player*>(playerValue);
    u8* ptr = player->settings;
    return ComputePlayerVal4_140872630(a, b, c, d, ptr, flag);
}
