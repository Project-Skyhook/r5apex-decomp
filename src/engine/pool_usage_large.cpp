// Source Engine: Aggregates committed bytes across the 34 fixed 64 KB page pool buckets.

#include "tier0/platform.h"

struct PageBucket
{
    byte pad[20];
    int count;
    byte reserved[72];
};

struct PagePools
{
    byte pad[0x420];
    PageBucket buckets[34];
};

// @decomp va=0x14045f3c0 symbol=CountPoolBytes_14045F3C0 status=cleaned name=CountPoolBytes_14045F3C0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CountPoolBytes_14045F3C0(const PagePools* pools, s64* total, s64* __restrict unused)
{
    *unused = 0;
    s64 size = 0;
    for (unsigned i = 0; i < 34; ++i)
        size += pools->buckets[i].count << 16;
    *total = size;
}
