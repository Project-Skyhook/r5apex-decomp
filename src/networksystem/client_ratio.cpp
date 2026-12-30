#include "tier0/platform.h"

namespace
{
struct Stats
{
    byte pad00[0xe60];
    u64 total;
    byte padE68[0xc18];
    int count;
};
struct ClientSlot
{
    Stats* stats;
    byte reserved[0x4a4b8];
};
extern "C" ClientSlot g_Clients_16073B5A0[];
}

// @decomp va=0x140313fb0 symbol=Server_GetClientRatio status=cleaned subsys=network
extern "C" DECOMP_NOINLINE float Server_GetClientRatio(void*, int index)
{
    const Stats* stats = g_Clients_16073B5A0[index - 1].stats;
    if (!stats)
        return 0.0f;
    return (stats->total || stats->count) ? float(stats->count) / float(stats->total + u64(s64(stats->count))) : 0.0f;
}
