// Client entities: introsort for client distance-key records ordered by float distance.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientDistanceKeys
{
struct Item { unsigned data[3]; float dist; };

struct Compare
{
    bool operator()(const Item& a, const Item& b) const
    {
        return a.dist < b.dist;
    }
};

struct CompareForHeap : Compare {};
}
namespace std
{
// Keep the heap extraction call out of line.
template<> DECOMP_NOINLINE void _Pop_heap_hole_by_index<
    ClientDistanceKeys::Item*, ClientDistanceKeys::Item, ClientDistanceKeys::Compare>(
        ClientDistanceKeys::Item* first, ptrdiff_t hole, ptrdiff_t size,
        ClientDistanceKeys::Item&& value, ClientDistanceKeys::Compare)
{
    _Pop_heap_hole_by_index(first, hole, size, std::move(value), ClientDistanceKeys::CompareForHeap{});
}
}
namespace ClientDistanceKeys
{
auto g_KeepItemPopHeap = &std::_Pop_heap_hole_by_index<Item*, Item, Compare>;

static DECOMP_NOINLINE std::pair<Item*, Item*> Partition(Item* first, Item* last, Compare pred)
{
    return std::_Partition_by_median_guess_unchecked(first, last, pred);
}

// @decomp va=0x1407b5e20 symbol=SortClientDistanceKeys_1407B5E20 status=cleaned name=SortClientDistanceKeys subsys=client_entities
extern "C" DECOMP_NOINLINE void SortClientDistanceKeys_1407B5E20(Item* first, Item* last, ptrdiff_t ideal, Compare pred)
{
    ptrdiff_t count;
    while (32 < (count = last - first) && 0 < ideal) {
        const auto middle = Partition(first, last, pred);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (middle.first - first < last - middle.second) {
            SortClientDistanceKeys_1407B5E20(first, middle.first, ideal, pred);
            first = middle.second;
        } else {
            SortClientDistanceKeys_1407B5E20(middle.second, last, ideal, pred);
            last = middle.first;
        }
    }
    if (32 < count) {
        std::_Make_heap_unchecked(first, last, CompareForHeap{});
        std::_Sort_heap_unchecked(first, last, pred);
    } else if (count >= 2) {
        std::_Insertion_sort_unchecked(first, last, pred);
    }
}
}

