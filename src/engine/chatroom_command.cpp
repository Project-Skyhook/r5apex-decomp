// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Command
{
    int source;
    int argc;
    byte storage[0x408];
    const char* args[64];
};
struct Service
{
    struct Methods
    {
        void* pad00[132];
        void (*Set)(Service*, const char*);
    }* methods;
};
extern "C" Service* g_Service_14B37C3C0;
extern "C" int Parse_1411ADD80(const char*);
extern "C" void NetRelay_QueueConnect(const char*, u16, const char*, int, const char*, const char*);
}

// @decomp va=0x1402c2610 symbol=Engine_ConnectChatroom status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_ConnectChatroom(Command* cmd)
{
    if (cmd->argc < 4)
        return;
    const char* address = cmd->args[1];
    int port = Parse_1411ADD80(cmd->argc <= 2 ? "" : cmd->args[2]);
    if (unsigned(port - 1) <= 0xffff)
    {
        const char* room = "";
        if (cmd->argc > 3)
            room = cmd->args[3];
        NetRelay_QueueConnect(address, u16(port), room, 0, room, "");
        auto* service = g_Service_14B37C3C0;
        service->methods->Set(service, "chatroom");
    }
}
