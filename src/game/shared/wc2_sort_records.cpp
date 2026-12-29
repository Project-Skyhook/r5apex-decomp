// Source Engine game/shared: SortThreePhysicsRecords implementation.
#include "tier0/platform.h"

namespace
{
struct SortRecord
{
    u64 fields[2];
};

using RecordLess = bool (*)(const SortRecord*, const SortRecord*);

FORCEINLINE void SwapSortRecords(SortRecord* first, SortRecord* second)
{
    const SortRecord saved = *first;
    *first = *second;
    *second = saved;
}
}

// @decomp va=0x140aa7600 symbol=SortThreePhysicsRecords_140AA7600 status=cleaned name=SortThreePhysicsRecords subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SortThreePhysicsRecords_140AA7600(
    SortRecord* first, SortRecord* middle, SortRecord* last, RecordLess less)
{
    if (less(middle, first))
        SwapSortRecords(middle, first);

    if (less(last, middle))
    {
        SwapSortRecords(last, middle);
        if (less(middle, first))
            SwapSortRecords(middle, first);
    }
}
