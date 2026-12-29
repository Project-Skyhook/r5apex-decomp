// Engine trace client: returns a debug label for a client entity.
#include "tier0/platform.h"

namespace
{
struct ClientClass
{
    byte pad[16];
    const char *networkName;
};

struct ClientNetworkable
{
    struct Methods
    {
        void *pad[3];
        ClientClass *(*GetClientClass)(ClientNetworkable *);
    } *methods;
};

struct ClientEntity
{
    struct Methods
    {
        void *pad[3];
        ClientNetworkable *(*GetClientNetworkable)(ClientEntity *);
    } *methods;
};
}

// @decomp va=0x140220d40 symbol=TraceClientDebugName_140220D40 status=cleaned name=CEngineTraceClient::GetDebugName subsys=engine_core
extern "C" NOINLINE const char *TraceClientDebugName_140220D40(void *, ClientEntity *entity)
{
    if (!entity)
        return "<null>";

    ClientNetworkable *networkable = entity->methods->GetClientNetworkable(entity);
    if (networkable && networkable->methods->GetClientClass(networkable))
        return networkable->methods->GetClientClass(networkable)->networkName;
    return "client entity";
}
