// Source Engine: Resource record introsort, heapification, sift-down, and median-of-three helpers.

#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace ResourceOrder
{
struct Record
{
    u64 priority;
    byte pad[24];
    u64 key;
    byte pad2[6];
    u16 index;
    byte data[16];
};

struct Less
{
    bool operator()(const Record& a, const Record& b) const
    {
        if (a.priority != b.priority)
            return a.priority > b.priority;
        if (a.key != b.key)
            return a.key < b.key;
        return a.index < b.index;
    }
};
 }
using namespace ResourceOrder;

// @decomp va=0x140451360 symbol=??$_Sort_unchecked@PEAURecord@ResourceOrder@@ULess@2@@std@@YAXPEAURecord@ResourceOrder@@0_JULess@2@@Z status=cleaned name=ResourceOrder::SortUnchecked subsys=engine_core
// @decomp va=0x140451b40 symbol=??$_Make_heap_unchecked@PEAURecord@ResourceOrder@@ULess@2@@std@@YAXPEAURecord@ResourceOrder@@0ULess@2@@Z status=cleaned name=ResourceOrder::MakeHeapUnchecked subsys=engine_core
// @decomp va=0x140451d70 symbol=??$_Pop_heap_hole_by_index@PEAURecord@ResourceOrder@@U12@ULess@2@@std@@YAXPEAURecord@ResourceOrder@@_J1$$QEAU12@ULess@2@@Z status=cleaned name=ResourceOrder::PopHeapHoleByIndex subsys=engine_core
// @decomp va=0x140451f50 symbol=??$_Med3_unchecked@PEAURecord@ResourceOrder@@ULess@2@@std@@YAXPEAURecord@ResourceOrder@@00ULess@2@@Z status=cleaned name=ResourceOrder::Med3Unchecked subsys=engine_core
template void std::_Sort_unchecked(Record*, Record*, ptrdiff_t, Less);
