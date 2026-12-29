// Physics (QHull): qh_memstatistics — prints QHull pool allocator usage statistics.
#include "tier0/platform.h"

namespace
{
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qhmem_BUFsize, qhmem_BUFinit, qhmem_TABLEsize;
extern "C" void** qhmem_freelists;
extern "C" int* qhmem_sizetable;
extern "C" int qhmem_freesize, qhmem_cntquick, qhmem_cntshort, qhmem_cntlong;
extern "C" int qhmem_cntquickfree, qhmem_cntlongfree, qhmem_totshort;
extern "C" int qhmem_totlong, qhmem_maxlong, qhmem_cntlarger, qhmem_totlarger;

static FORCEINLINE int ListLength(void* node)
{
    int count = 0;
    while (node)
    {
        ++count;
        node = *static_cast<void**>(node);
    }
    return count;
}
}

// @decomp va=0x140572c80 symbol=qh_memstatistics status=cleaned name=qh_memstatistics subsys=physics
extern "C" DECOMP_NOINLINE void qh_memstatistics(void* fp)
{
    if (!fp)
        return;
    int available = 0;
    for (int i = 0; i < qhmem_TABLEsize; ++i)
        available += ListLength(qhmem_freelists[i]) * qhmem_sizetable[i];

    qh_fprintf(fp, "\nmemory statistics:\n"
        "%7d quick allocations\n"
        "%7d short allocations\n"
        "%7d long allocations\n"
        "%7d short frees\n"
        "%7d long frees\n"
        "%7d bytes of short memory in use\n"
        "%7d bytes of short memory in freelists\n"
        "%7d bytes of long memory allocated (except for input)\n"
        "%7d bytes of long memory in use (in %d pieces)\n"
        "%7d bytes per memory buffer (initially %d bytes)\n",
        qhmem_cntquick, qhmem_cntshort, qhmem_cntlong, qhmem_cntquickfree, qhmem_cntlongfree,
        qhmem_totshort - qhmem_freesize - available, available, qhmem_maxlong, qhmem_totlong,
        qhmem_cntlong - qhmem_cntlongfree, qhmem_BUFsize, qhmem_BUFinit);
    if (qhmem_cntlarger)
    {
        qh_fprintf(fp, "%7d calls to qh_setlarger\n%7.2g     average copy size\n",
                   qhmem_cntlarger, float(qhmem_totlarger) / qhmem_cntlarger);
        qh_fprintf(fp, "  freelists (bytes->count):");
    }
    for (int i = 0; i < qhmem_TABLEsize; ++i)
        qh_fprintf(fp, " %d->%d", qhmem_sizetable[i], ListLength(qhmem_freelists[i]));
    qh_fprintf(fp, "\n\n");
}
