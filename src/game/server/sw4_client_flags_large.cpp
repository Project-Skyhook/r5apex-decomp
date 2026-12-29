// Server get player client flag.
#include "tier0/platform.h"

namespace ServerClientFlags
{
struct Entity
{
    struct Methods
    {
        void* pad[93];
        bool (*isPlayer)(Entity*);
    }* methods;
    byte pad[0x50];
    short index;
};
struct Client { bool data[0x4a4c0]; };
extern Client clients_16073B200[];
}
using namespace ServerClientFlags;

// @decomp va=0x140e487c0 symbol=GetPlayerClientFlag_140E487C0 status=cleaned name=GetPlayerClientFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetPlayerClientFlag_140E487C0(Entity* entity)
{
    if (!entity || !entity->methods->isPlayer(entity))
        return false;
    auto client = clients_16073B200 + entity->index - 1;
    if (!client)
        return false;
    return client->data[0x5a4];
}

// @decomp va=0x140e48810 symbol=GetPlayerClientFlag_140E48810 status=cleaned name=GetPlayerClientFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetPlayerClientFlag_140E48810(Entity* entity)
{
    if (!entity || !entity->methods->isPlayer(entity))
        return false;
    auto client = clients_16073B200 + entity->index - 1;
    if (!client)
        return false;
    return client->data[0x5a5];
}
