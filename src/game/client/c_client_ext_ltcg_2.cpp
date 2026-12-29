// @decomp-ltcg
#include "tier0/platform.h"
#include <algorithm>
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: std::_Sort_unchecked<ClientHeapRecords::Record>.
// ---------------------------------------------------------------------------

namespace ClientHeapRecords
{

struct Record
{
    u32 a[4];
    float m10[4];
    u32 b[30];

    Record& operator=(const Record& o)
    {
        for (int i = 0; i < 4; ++i)
            a[i] = o.a[i];
        _mm_storeu_ps(m10, _mm_loadu_ps(o.m10));
        for (int i = 0; i < 30; ++i)
            b[i] = o.b[i];
        return *this;
    }
};


using Compare = bool (*)(const Record&, const Record&);


// @decomp va=0x1406b4aa0 symbol=??$_Sort_unchecked@PEAURecord@ClientHeapRecords@@P6A_NAEBU12@0@Z@std@@YAXPEAURecord@ClientHeapRecords@@0_JP6A_NAEBU12@2@Z@Z status=cleaned name=std::_Sort_unchecked<ClientHeapRecords::Record> subsys=client_entities
auto g_KeepSort = &std::_Sort_unchecked<Record*, Compare>;
}


