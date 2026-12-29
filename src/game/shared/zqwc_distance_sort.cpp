// Weapons and combat: sorts records by distance using a bounded introsort.
#include "tier0/platform.h"

namespace WeaponDistanceSort
{
struct Entity;
struct DistanceOrder;
struct Order { DistanceOrder* compare; };
using Iterator = Entity**;
struct Partition
{
    Iterator low, high;
};

extern "C" __declspec(noalias) Partition* Split_140FE62C0(Partition*, Iterator, Iterator, Order);
extern "C" void Insert_140FE72E0(Iterator, Iterator, Order);
extern "C" void Sift_140FE8A10(Iterator, s64, s64, Entity*&, Order);

static FORCEINLINE void PopHeap(Iterator first, Iterator end, Order order)
{
    if (end - first >= 2)
    {
        Iterator tail = end - 1;
        Entity* item = *tail;
        *tail = *first;
        Sift_140FE8A10(first, 0, tail - first, item, order);
    }
}

static FORCEINLINE void HeapSort(Iterator first, Iterator end, Order order)
{
    s64 count = end - first;
    for (s64 root = count >> 1; root > 0;)
    {
        --root;
        Entity* item = first[root];
        Sift_140FE8A10(first, root, count, item, order);
    }
    for (; end - first >= 2; --end)
        PopHeap(first, end, order);
}

// @decomp va=0x140fe4120 symbol=SortByDistance_140FE4120 status=cleaned name=SortByDistance subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SortByDistance_140FE4120(Iterator first, Iterator end, s64 budget, Order order)
{
    s64 count;
    while ((count = end - first) > 32 && budget > 0)
    {
        Partition split;
        Split_140FE62C0(&split, first, end, order);
        budget = (budget >> 1) + (budget >> 2);
        if (split.low - first < end - split.high)
        {
            SortByDistance_140FE4120(first, split.low, budget, order);
            first = split.high;
        }
        else
        {
            SortByDistance_140FE4120(split.high, end, budget, order);
            end = split.low;
        }
    }
    if (count > 32)
        HeapSort(first, end, order);
    else if (count >= 2)
        Insert_140FE72E0(first, end, order);
}
}


