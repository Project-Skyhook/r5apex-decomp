// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

// ---------------------------------------------------------------------------
// MSVC std::sort instantiations for priority/distance-ordered entity pointers
// ---------------------------------------------------------------------------

namespace ClientSort2
{

struct SortItem
{
    u8    pad0[0xa00];
    s32   priority;
    u8    pad1[8];
    float dist;
};

struct LessSortItem
{
    bool operator()(const SortItem* a, const SortItem* b) const
    {
        if (a->priority != b->priority)
            return a->priority > b->priority;
        return a->dist < b->dist;
    }
};

// @decomp va=0x14070db00 symbol=??$_Sort_unchecked@PEAPEAUSortItem@ClientSort2@@ULessSortItem@2@@std@@YAXPEAPEAUSortItem@ClientSort2@@0_JULessSortItem@2@@Z status=cleaned name=std::_Sort_unchecked<SortItem*,LessSortItem> subsys=client_entities
// @decomp va=0x140712a60 symbol=??$_Pop_heap_hole_by_index@PEAPEAUSortItem@ClientSort2@@PEAU12@ULessSortItem@2@@std@@YAXPEAPEAUSortItem@ClientSort2@@_J1$$QEAPEAU12@ULessSortItem@2@@Z status=cleaned name=std::_Pop_heap_hole_by_index<SortItem*,LessSortItem> subsys=client_entities
// @decomp va=0x1407143c0 symbol=??$_Med3_unchecked@PEAPEAUSortItem@ClientSort2@@ULessSortItem@2@@std@@YAXPEAPEAUSortItem@ClientSort2@@00ULessSortItem@2@@Z status=cleaned name=std::_Med3_unchecked<SortItem*,LessSortItem> subsys=client_entities

static void InstantiateSort2(SortItem** a0, SortItem** a1)
{
    std::sort(a0, a1, LessSortItem{});
}

} // namespace ClientSort2

void* g_ClientSort2Keep = (void*)&ClientSort2::InstantiateSort2;
