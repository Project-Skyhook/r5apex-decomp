// Server persistent player generation and ranked tier queries.
#include "tier0/platform.h"

namespace PlayerPersistence
{
struct Store;
struct Methods
{
    void* reserved[0x5c0 / sizeof(void*)];
    bool (*available)(Store*, int);
    bool (*find)(Store*, int, const char*, void**);
    int (*type)(Store*, int, void*);
    void* reserved2;
    int (*getInt)(Store*, int, void*);
};

struct Store { Methods* methods; };
extern "C" Store* g_store_14D4EC388;
extern "C" void Warning_140464C60(const char*, ...);
}
using namespace PlayerPersistence;

// @decomp va=0x140c61570 symbol=GetGeneration_140C61570 status=cleaned name=GetGeneration subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetGeneration_140C61570(int client)
{
    if (!g_store_14D4EC388->methods->available(g_store_14D4EC388, client))
        return 0;
    void* var;
    if (!g_store_14D4EC388->methods->find(g_store_14D4EC388, client, "gen", &var))
    {
        Warning_140464C60("Couldn't find persistent var \"gen\"\n");
        return 0;
    }
    if (g_store_14D4EC388->methods->type(g_store_14D4EC388, client, var) != 1)
    {
        Warning_140464C60("Persistent var \"gen\" is not an int\n");
        return 0;
    }
    int value = g_store_14D4EC388->methods->getInt(g_store_14D4EC388, client, var);
    return value < 0 ? 0 : value;
}

// @decomp va=0x140c61620 symbol=GetCurrentRank_140C61620 status=cleaned name=GetCurrentRank subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetCurrentRank_140C61620(int client)
{
    if (!g_store_14D4EC388->methods->available(g_store_14D4EC388, client))
        return 0;
    void* var;
    if (!g_store_14D4EC388->methods->find(g_store_14D4EC388, client, "ranked.currentRank", &var))
    {
        Warning_140464C60("Couldn't find persistent var \"ranked.currentRank\"\n");
        return 0;
    }
    if (g_store_14D4EC388->methods->type(g_store_14D4EC388, client, var) != 1)
    {
        Warning_140464C60("Persistent var \"ranked.currentRank\" is not an int\n");
        return 0;
    }
    int value = g_store_14D4EC388->methods->getInt(g_store_14D4EC388, client, var);
    return value < 0 ? 0 : value;
}
