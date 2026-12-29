// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <algorithm>

// ---------------------------------------------------------------------------
// Source Engine client entities (5 functions): std::_Partition_by_median_guess_unchecked<ClientElementPartitions::ElementA,LessA>, and 4 more.
// ---------------------------------------------------------------------------

extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace ClientElementPartitions {
struct ElementA {
    int type;
    float distance;
    byte reserved[6];
    byte priority;
    byte pad15;
};
struct ElementB {
    int type;
    float distance;
    byte reserved[7];
    bool preferred;
};
struct LessA {
    bool operator()(const ElementA& first, const ElementA& second) const
    {
        if (first.type != 6 && second.type != 6) {
            if (first.priority != second.priority)
                return first.priority < second.priority;
            return second.distance < first.distance;
        }
        return second.type == 6;
    }
};
struct LessB {
    bool operator()(const ElementB& first, const ElementB& second) const
    {
        if (first.type != second.type)
            return first.type < second.type;
        if (first.preferred != second.preferred)
            return first.preferred;
        return second.distance < first.distance;
    }
};

// @decomp va=0x1406b8130 symbol=??$_Partition_by_median_guess_unchecked@PEAUElementA@ClientElementPartitions@@ULessA@2@@std@@YA?AU?$pair@PEAUElementA@ClientElementPartitions@@PEAU12@@0@PEAUElementA@ClientElementPartitions@@0ULessA@3@@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<ClientElementPartitions::ElementA,LessA> subsys=client_entities
auto g_KeepElementAPartition = &std::_Partition_by_median_guess_unchecked<ElementA*, LessA>;

// @decomp va=0x1406b86c0 symbol=??$_Partition_by_median_guess_unchecked@PEAUElementB@ClientElementPartitions@@ULessB@2@@std@@YA?AU?$pair@PEAUElementB@ClientElementPartitions@@PEAU12@@0@PEAUElementB@ClientElementPartitions@@0ULessB@3@@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<ClientElementPartitions::ElementB,LessB> subsys=client_entities
auto g_KeepElementBPartition = &std::_Partition_by_median_guess_unchecked<ElementB*, LessB>;

// @decomp va=0x1406b3990 symbol=??$_Sort_unchecked@PEAUElementA@ClientElementPartitions@@ULessA@2@@std@@YAXPEAUElementA@ClientElementPartitions@@0_JULessA@2@@Z status=cleaned name=std::_Sort_unchecked<ClientElementPartitions::ElementA,LessA> subsys=client_entities
auto g_KeepElementASort = &std::_Sort_unchecked<ElementA*, LessA>;

// @decomp va=0x1406b3bf0 symbol=??$_Sort_unchecked@PEAUElementB@ClientElementPartitions@@ULessB@2@@std@@YAXPEAUElementB@ClientElementPartitions@@0_JULessB@2@@Z status=cleaned name=std::_Sort_unchecked<ClientElementPartitions::ElementB,LessB> subsys=client_entities
auto g_KeepElementBSort = &std::_Sort_unchecked<ElementB*, LessB>;

struct ElementC {
    uint64_t id;
    float distance;
    uint32_t extra;
};
struct LessC {
    bool operator()(const ElementC& first, const ElementC& second) const
    {
        return first.distance > second.distance;
    }
};

struct LessCForHeap : LessC {};
}
namespace std
{
// Keep the heap extraction call out of line.
template<> DECOMP_NOINLINE void _Pop_heap_hole_by_index<
    ClientElementPartitions::ElementC*, ClientElementPartitions::ElementC, ClientElementPartitions::LessC>(
        ClientElementPartitions::ElementC* first, ptrdiff_t hole, ptrdiff_t size,
        ClientElementPartitions::ElementC&& value, ClientElementPartitions::LessC)
{
    _Pop_heap_hole_by_index(first, hole, size, std::move(value), ClientElementPartitions::LessCForHeap{});
}
}
namespace ClientElementPartitions
{
auto g_KeepElementCPopHeap = &std::_Pop_heap_hole_by_index<ElementC*, ElementC, LessC>;

// @decomp va=0x1406b3e30 symbol=SortClientElementsC_1406B3E30 status=cleaned name=SortClientElementsC subsys=client_entities
extern "C" DECOMP_NOINLINE void SortClientElementsC_1406B3E30(ElementC* first, ElementC* last, ptrdiff_t ideal, LessC pred)
{
    ptrdiff_t count;
    while (32 < (count = last - first) && 0 < ideal) {
        const auto middle = std::_Partition_by_median_guess_unchecked(first, last, pred);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (middle.first - first < last - middle.second) {
            SortClientElementsC_1406B3E30(first, middle.first, ideal, pred);
            first = middle.second;
        } else {
            SortClientElementsC_1406B3E30(middle.second, last, ideal, pred);
            last = middle.first;
        }
    }
    if (32 < count) {
        std::_Make_heap_unchecked(first, last, LessCForHeap{});
        std::_Sort_heap_unchecked(first, last, pred);
    } else if (count >= 2) {
        std::_Insertion_sort_unchecked(first, last, pred);
    }
}
}

