// Source Engine networksystem: HookStringTable implementation.
#include "tier0/platform.h"

namespace ClientStringTables
{
struct Container
{
    void* (**vtable)(Container*, const char*);
};

struct Client
{
    byte pad[0x340];
    Container* tables;
    byte reserved[0x249e8 - 0x348];
    void* modelPrecache;
    void* unused;
    void* instanceBaseline;
    void* lightStyles;
    void* userInfo;
    void* serverQueryInfo;
};

struct ClientDLL
{
    void (**vtable)(ClientDLL*, const char*);
};

extern "C" ClientDLL* g_ClientDLL_14B37C3C0;

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}
using namespace ClientStringTables;

// @decomp va=0x1402d6790 symbol=HookStringTable_1402D6790 status=cleaned name=HookStringTable subsys=network
extern "C" DECOMP_NOINLINE bool HookStringTable_1402D6790(Client* client, const char* name)
{
    Container* tables = client->tables;
    void* table = tables ? tables->vtable[3](tables, name) : nullptr;
    if (table)
    {
        if (!Compare_140466D30(name, "modelprecache"))
        {
            client->modelPrecache = table;
            return true;
        }
        if (!Compare_140466D30(name, "instancebaseline"))
        {
            client->instanceBaseline = table;
            return true;
        }
        if (!Compare_140466D30(name, "lightstyles"))
        {
            client->lightStyles = table;
            return true;
        }
        if (!Compare_140466D30(name, "userinfo"))
        {
            client->userInfo = table;
            return true;
        }
        if (!Compare_140466D30(name, "server_query_info"))
        {
            client->serverQueryInfo = table;
            return true;
        }
    }
    else if (!g_ClientDLL_14B37C3C0)
        return false;
    g_ClientDLL_14B37C3C0->vtable[48](g_ClientDLL_14B37C3C0, name);
    return false;
}
