// Count committed bytes in the 16 KB page pools.

#include "tier0/platform.h"

namespace
{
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
}

// @decomp va=0x14045f9c0 symbol=CountPoolBytes_14045F9C0 status=cleaned name=CountPoolBytes_14045F9C0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CountPoolBytes_14045F9C0(const PagePools* pools, s64* total, s64* __restrict unused)
{
    *unused = 0;
    s64 size = 0;
    // Visit buckets 12 through 33, then wrap to buckets 0 through 11.
    for (int i = 0; i < 34; ++i)
        size += pools->buckets[(i + 12) - 34 * (i / 22)].count << 14;
    *total = size;
}
