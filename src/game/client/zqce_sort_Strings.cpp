// Client entities: case-insensitive introsort for client string records.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientStrings
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

using Item = const char*;

struct Compare
{
    bool operator()(Item a, Item b) const { return Compare_140466D30(a, b) < 0; }
};

struct CompareForHeap : Compare {};
}
namespace std
{
// Keep the heap extraction call out of line.
template<> DECOMP_NOINLINE void _Pop_heap_hole_by_index<
    ClientStrings::Item*, ClientStrings::Item, ClientStrings::Compare>(
        ClientStrings::Item* first, ptrdiff_t hole, ptrdiff_t size,
        ClientStrings::Item&& value, ClientStrings::Compare)
{
    _Pop_heap_hole_by_index(first, hole, size, std::move(value), ClientStrings::CompareForHeap{});
}
}
namespace ClientStrings
{
auto g_KeepItemPopHeap = &std::_Pop_heap_hole_by_index<Item*, Item, Compare>;

// @decomp va=0x140900d30 symbol=SortClientStrings_140900D30 status=cleaned name=SortClientStrings subsys=client_entities
extern "C" DECOMP_NOINLINE void SortClientStrings_140900D30(Item* first, Item* last, ptrdiff_t ideal, Compare pred)
{
    ptrdiff_t count;
    while (32 < (count = last - first) && 0 < ideal) {
        const auto middle = std::_Partition_by_median_guess_unchecked(first, last, pred);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (middle.first - first < last - middle.second) {
            SortClientStrings_140900D30(first, middle.first, ideal, pred);
            first = middle.second;
        } else {
            SortClientStrings_140900D30(middle.second, last, ideal, pred);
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

