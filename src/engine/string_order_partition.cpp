// @decomp-ltcg
// Source Engine: Case-insensitive name-length record heap construction and sift-down helpers.

#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace StringOrder
{
struct Record
{
    const char* name;
    byte data[24];
};

static int CompareInline(const char* a, const char* b, size_t n)
{
    while (n--)
    {
        int x = *a++, y = *b++;
        if (x != y)
        {
            if (x >= 'a' && x <= 'z') x -= 32;
            if (y >= 'a' && y <= 'z') y -= 32;
            if (x != y)
                return x < y ? -1 : 1;
        }
        if (!x)
            return 0;
    }
    return 0;
}

struct Less
{
    bool operator()(const Record& a, const Record& b) const
    {
        size_t left = strlen(a.name);
        size_t right = strlen(b.name);
        if (left != right)
            return left < right;
        return CompareInline(a.name, b.name, left) < 0;
    }
};
}
using namespace StringOrder;

// already-in-src va=0x14026deb0 symbol=??$_Make_heap_unchecked@PEAURecord@StringOrder@@ULess@2@@std@@YAXPEAURecord@StringOrder@@0ULess@2@@Z status=cleaned name=StringOrder::MakeHeapUnchecked subsys=engine_core
// already-in-src va=0x14026eef0 symbol=??$_Pop_heap_hole_by_index@PEAURecord@StringOrder@@U12@ULess@2@@std@@YAXPEAURecord@StringOrder@@_J1$$QEAU12@ULess@2@@Z status=cleaned name=StringOrder::PopHeapHoleByIndex subsys=engine_core
extern "C" void InsertionSort_14026E1B0(Record*, Record*);

// @decomp va=0x14026d650 symbol=??$_Partition_by_median_guess_unchecked@PEAURecord@StringOrder@@ULess@2@@std@@YA?AU?$pair@PEAURecord@StringOrder@@PEAU12@@0@PEAURecord@StringOrder@@0ULess@3@@Z status=cleaned name=StringOrder::Partition_by_median_guess_unchecked subsys=engine_core
// already-in-src va=0x14026acc0 symbol=NameOrder_Sort status=cleaned name=StringOrder::Sort subsys=engine_core
extern "C" DECOMP_NOINLINE void NameOrder_Sort(Record* first, Record* last, ptrdiff_t limit, Less pred)
{
    ptrdiff_t count;
    while ((count = last - first) > 32 && limit > 0)
    {
        auto equal = std::_Partition_by_median_guess_unchecked(first, last, pred);
        limit = (limit >> 1) + (limit >> 2);
        if (equal.first - first < last - equal.second)
        {
            NameOrder_Sort(first, equal.first, limit, pred);
            first = equal.second;
        }
        else
        {
            NameOrder_Sort(equal.second, last, limit, pred);
            last = equal.first;
        }
    }
    if (count > 32)
    {
        std::_Make_heap_unchecked(first, last, pred);
        std::_Sort_heap_unchecked(first, last, pred);
        return;
    }
    else if (count >= 2)
        InsertionSort_14026E1B0(first, last);
}
