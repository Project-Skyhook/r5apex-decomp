// Client entities: introsort for (index, priority) records ordered by priority then index.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientKeyOrder
{
struct Item { int index, priority; };

struct Compare
{
    bool operator()(const Item& a, const Item& b) const
    {
        if (a.priority == b.priority)
            return a.index < b.index;
        return a.priority < b.priority;
    }
};

struct CompareForHeap : Compare {};
}
namespace std
{
// Keep the heap extraction call out of line.
template<> DECOMP_NOINLINE void _Pop_heap_hole_by_index<
    ClientKeyOrder::Item*, ClientKeyOrder::Item, ClientKeyOrder::Compare>(
        ClientKeyOrder::Item* first, ptrdiff_t hole, ptrdiff_t size,
        ClientKeyOrder::Item&& value, ClientKeyOrder::Compare)
{
    _Pop_heap_hole_by_index(first, hole, size, std::move(value), ClientKeyOrder::CompareForHeap{});
}
}
namespace ClientKeyOrder
{
auto g_KeepItemPopHeap = &std::_Pop_heap_hole_by_index<Item*, Item, Compare>;

static DECOMP_NOINLINE std::pair<Item*, Item*> Partition(Item* first, Item* last, Compare pred)
{
    return std::_Partition_by_median_guess_unchecked(first, last, pred);
}

// @decomp va=0x14084b4c0 symbol=SortClientKeyOrder_14084B4C0 status=cleaned name=SortClientKeyOrder subsys=client_entities
extern "C" DECOMP_NOINLINE void SortClientKeyOrder_14084B4C0(Item* first, Item* last, ptrdiff_t ideal, Compare pred)
{
    ptrdiff_t count;
    while (32 < (count = last - first) && 0 < ideal) {
        const auto middle = Partition(first, last, pred);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (middle.first - first < last - middle.second) {
            SortClientKeyOrder_14084B4C0(first, middle.first, ideal, pred);
            first = middle.second;
        } else {
            SortClientKeyOrder_14084B4C0(middle.second, last, ideal, pred);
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

