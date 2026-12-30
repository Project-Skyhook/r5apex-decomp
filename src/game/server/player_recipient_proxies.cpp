#include "tier0/platform.h"

namespace
{
struct ConVar
{
    byte pad[0x6c];
    int value;
};

extern "C" ConVar* g_recipientMode_1427A7DD8;
}

// @decomp va=0x140dc9060 size=24 symbol=SendProxy_Player_140DC9060 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void* SendProxy_Player_140DC9060(void*, void*, void* data, int* recipient, int index)
{
    if (!g_recipientMode_1427A7DD8->value)
        *recipient = index;
    return data;
}

// @decomp va=0x140dc9080 size=27 symbol=SendProxy_ExtendedPlayer_140DC9080 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void* SendProxy_ExtendedPlayer_140DC9080(void*, void*, void* data, int* recipient, int index)
{
    if (!g_recipientMode_1427A7DD8->value)
        *recipient = index + 128;
    return data;
}
