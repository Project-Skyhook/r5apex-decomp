// Source Engine: Implements the host ping console command output.
#include "tier0/platform.h"

namespace
{
struct Channel
{
    byte reserved[0x1fc];
    float latency;
};
struct Client
{
    byte reserved[0x16];
    char name[0x38a];
    Channel* channel;
    byte pad[8];
    int state;
    byte reserved2[0x1ec];
    bool fake;
    byte reserved3[0x4a4c0 - 0x5a1];
};
extern "C" int g_ClientCount_16073B1BC;
extern "C" Client g_Clients_16073B200[];
extern "C" void* g_Console_14B37D070;
extern "C" void Print_1403029E0(void*, int, const char*, ...);
}

// @decomp va=0x14023bd10 symbol=Host_Ping_f_14023BD10 status=cleaned name=Host_Ping_f subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_Ping_f_14023BD10()
{
    Print_1403029E0(g_Console_14B37D070, 0, "Client ping times:\n");
    for (int i = 0; i < g_ClientCount_16073B1BC; ++i)
    {
        Client& client = g_Clients_16073B200[i];
        if (client.state >= 2 && !client.fake)
            Print_1403029E0(g_Console_14B37D070, 0, "%4.0f ms : %s\n",
                client.channel->latency * 1000.0f, client.name);
    }
}
