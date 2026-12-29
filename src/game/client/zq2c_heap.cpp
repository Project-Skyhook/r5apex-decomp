// @decomp-ltcg
#include "tier0/platform.h"

#include <xmmintrin.h>

namespace ClientHeapRecords
{

struct Record
{
    u32 a[4];
    float m10[4];
    u32 b[30];

    FORCEINLINE Record& operator=(const Record& o)
    {
        for (int i = 0; i < 4; ++i)
            a[i] = o.a[i];
        _mm_storeu_ps(m10, _mm_loadu_ps(o.m10));
        for (int i = 0; i < 30; ++i)
            b[i] = o.b[i];
        return *this;
    }
};


static DECOMP_NOINLINE Record* CopyRecord_1406B9F50(Record* destination, const Record* source)
{
    return &(*destination = *source);
}

using Compare = bool (*)(const Record&,const Record&);

// @decomp va=0x1406b96f0 symbol=BuildRecordHeap status=cleaned name=BuildRecordHeap subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildRecordHeap(Record* first, Record* last, Compare less)
{
    s64 count = last - first;
    for (s64 top = count >> 1; top > 0;)
    {
        --top;
        alignas(16) Record value = first[top];
        s64 hole = top;
        s64 child = top;
        s64 lastParent = (count - 1) >> 1;
        while (child < lastParent)
        {
            child = 2 * child + 2;
            if (less(first[child], first[child - 1]))
                --child;
            first[hole] = first[child];
            hole = child;
        }
        if (child == lastParent && count % 2 == 0)
        {
            CopyRecord_1406B9F50(first + hole, first + count - 1);
            hole = count - 1;
        }
        for (s64 parent = (hole - 1) >> 1; top < hole && less(first[parent], value); parent = (hole - 1) >> 1)
        {
            first[hole] = first[parent];
            hole = parent;
        }
        CopyRecord_1406B9F50(first + hole, &value);
    }
}
}
