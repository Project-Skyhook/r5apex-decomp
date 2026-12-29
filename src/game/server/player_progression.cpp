// Server persistent player XP lookup and ranked play query.
#include "tier0/platform.h"

namespace PlayerProgression
{
struct Store;
struct Methods
{
    void* reserved[0x5c0 / sizeof(void*)];
    bool (*available)(Store*, int);
    bool (*find)(Store*, int, const char*, void**);
    int (*type)(Store*, int, void*);
    bool (*getBool)(Store*, int, void*);
    int (*getInt)(Store*, int, void*);
};

struct Store { Methods* methods; };
extern "C" Store* g_store_14D4EC388;
extern "C" void Warning_140464C60(const char*, ...);
}
using namespace PlayerProgression;

// @decomp va=0x140c61490 symbol=TryGetPlayerXP_140C61490 status=cleaned name=TryGetPlayerXP subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TryGetPlayerXP_140C61490(int client, int* xp)
{
    Store* store = g_store_14D4EC388;
    *xp = 0;
    if (!store->methods->available(store, client))
        return false;
    void* var;
    if (!g_store_14D4EC388->methods->find(g_store_14D4EC388, client, "xp", &var))
    {
        Warning_140464C60("Couldn't find persistent var \"xp\"\n");
        return false;
    }
    if (g_store_14D4EC388->methods->type(g_store_14D4EC388, client, var) != 1)
    {
        Warning_140464C60("Persistent var \"xp\" is not an int\n");
        return false;
    }
    int value = g_store_14D4EC388->methods->getInt(g_store_14D4EC388, client, var);
    *xp = value < 0 ? 0 : value;
    return true;
}

// @decomp va=0x140c616d0 symbol=IsPlayingRanked_140C616D0 status=cleaned name=IsPlayingRanked subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsPlayingRanked_140C616D0(int client)
{
    if (!g_store_14D4EC388->methods->available(g_store_14D4EC388, client))
        return false;
    void* var;
    if (!g_store_14D4EC388->methods->find(g_store_14D4EC388, client, "ranked.isPlayingRanked", &var))
    {
        Warning_140464C60("Couldn't find persistent var \"ranked.isPlayingRanked\"\n");
        return false;
    }
    if (g_store_14D4EC388->methods->type(g_store_14D4EC388, client, var) != 0)
    {
        Warning_140464C60("Persistent var \"ranked.isPlayingRanked\" is not a bool\n");
        return false;
    }
    return g_store_14D4EC388->methods->getBool(g_store_14D4EC388, client, var);
}
