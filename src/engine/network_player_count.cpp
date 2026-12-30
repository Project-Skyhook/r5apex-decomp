#include "tier0/platform.h"

namespace
{
struct Client
{
    int state;
    byte reserved[0x1ec];
    bool fake;
    byte pad[0x4a4c0 - 0x1f1];
};
static_assert(sizeof(Client) == 0x4a4c0, "Client stride");

extern "C" int g_State_16073AE08;
#pragma pack(push, 4)
struct ClientLimits { volatile u64 packed; };
#pragma pack(pop)
extern "C" ClientLimits g_Limits_16073B1BC;
extern "C" Client g_Clients_16073B5B0[];
}

// @decomp va=0x140312a00 symbol=Network_HasOnePlayer status=cleaned subsys=network
extern "C" DECOMP_NOINLINE bool Network_HasOnePlayer()
{
    if (g_State_16073AE08 >= 2)
    {
        const u64 limit = g_Limits_16073B1BC.packed;
        int players = 0;
#pragma loop(no_vector)
        for (int i = 0; i < int(limit); ++i)
            if (g_Clients_16073B5B0[i].state >= 2)
                ++players;

        int fake = 0;
#pragma loop(no_vector)
        for (int i = 0; i < int(limit); ++i)
            if (g_Clients_16073B5B0[i].state >= 2 && g_Clients_16073B5B0[i].fake)
                ++fake;
        players -= fake;
        if (players == 1)
            return players;
    }
    return false;
}
