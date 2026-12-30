#include "tier0/platform.h"

namespace
{
struct Command
{
    byte pad00[0x4];
    int argc;
    byte pad08[0x410];
    const char* argument;
};
struct Service
{
    struct Methods
    {
        void (*Execute)(Service*, int*, int*, int*);
    }* methods;
};
extern "C" Service* g_Service_14B383428;
extern "C" int g_ServerState_16073AE08;
extern "C" byte g_Server_16073AE00[];
extern "C" u64 Parse_14047C560(const char*);
extern "C" void Server_Execute_140312870(void*, u64);
}

// @decomp va=0x140308b10 symbol=Server_CommandArgument status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Server_CommandArgument(const Command* cmd)
{
    if (cmd->argc != 2)
    {
        Service* service = g_Service_14B383428;
        if (service)
        {
            int first = 1;
            int second = 1;
            int third = 1;
            service->methods->Execute(service, &first, &second, &third);
        }
    }
    else if (g_ServerState_16073AE08 < 2)
    {
        Server_Execute_140312870(g_Server_16073AE00, Parse_14047C560(cmd->argument));
    }
}
