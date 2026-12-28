// Wave 9 - Side A particles: MSVC 14.13 std::sort_heap helper.
// @decomp-flags /fp:precise /Ob1

#include "tier0/platform.h"
#include <algorithm>

struct SortElem16IntW9C
{
    s32 key;
    u32 a;
    u32 b;
    u32 c;
};

struct SortPred16IntW9C
{
    bool operator()(const SortElem16IntW9C& a, const SortElem16IntW9C& b) const { return a.key < b.key; }
};

// @decomp va=0x140b081b0 symbol=SortHeap16IntW9C status=cleaned name=std::_Sort_heap_unchecked<SortElem16Int> subsys=particles
extern "C" DECOMP_NOINLINE void SortHeap16IntW9C(SortElem16IntW9C* a, SortElem16IntW9C* b)
{
    std::sort_heap(a, b, SortPred16IntW9C());
}
