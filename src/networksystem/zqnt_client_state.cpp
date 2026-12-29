// Network: server client limit, flags, and connected client accessors.
#include "tier0/platform.h"

namespace
{
struct Client
{
    byte prefix[0x37c];
    bool flag37C;
    byte gap37D[12];
    bool flag389;
    byte gap38A[0x3b0 - 0x38a];
    int signon;
    byte gap3B4[12];
    int value;
    byte tail[0x4a4c0 - 0x3c4];
};

struct Server
{
    byte header[0x400];
    Client clients[128];
};

extern "C" Server g_Server_16073AE00;
extern "C" int g_MaxClients_16073B1BC;
extern "C" Client g_Clients_16073B200[];
}

// @decomp va=0x140314060 symbol=ClientLimit_140314060 status=cleaned name=ClientLimit subsys=network
extern "C" DECOMP_NOINLINE int ClientLimit_140314060(void*, int index)
{
    if (index < 1 || index > g_MaxClients_16073B1BC)
        return 0;
    return 64;
}

// @decomp va=0x140314fa0 symbol=ClientFlag389_140314FA0 status=cleaned name=ClientFlag389 subsys=network
extern "C" DECOMP_NOINLINE bool ClientFlag389_140314FA0(void*, int index)
{
    return g_Clients_16073B200[static_cast<ptrdiff_t>(index) - 1].flag389;
}

// @decomp va=0x140314fe0 symbol=ClientFlag37C_140314FE0 status=cleaned name=ClientFlag37C subsys=network
extern "C" DECOMP_NOINLINE bool ClientFlag37C_140314FE0(void*, int index)
{
    return g_Clients_16073B200[static_cast<ptrdiff_t>(index) - 1].flag37C;
}

// @decomp va=0x140315c60 symbol=ConnectedClientValue_140315C60 status=cleaned name=ConnectedClientValue subsys=network
extern "C" DECOMP_NOINLINE int ConnectedClientValue_140315C60(void*, int slot)
{
    const Client& client = g_Server_16073AE00.clients[slot];
    return client.signon >= 2 ? client.value : 0;
}
