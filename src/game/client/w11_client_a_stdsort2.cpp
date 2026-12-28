// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace Sort2_W11ClientA
{

struct SortItem2
{
    u8    pad0[0xa00];
    s32   priority;
    u8    pad1[8];
    float dist;
};

struct LessSortItem2
{
    bool operator()(const SortItem2* a, const SortItem2* b) const
    {
        if (a->priority != b->priority)
            return a->priority > b->priority;
        return a->dist < b->dist;
    }
};

// @decomp va=0x14070db00 symbol=??$_Sort_unchecked@PEAPEAUSortItem2@Sort2_W11ClientA@@ULessSortItem2@2@@std@@YAXPEAPEAUSortItem2@Sort2_W11ClientA@@0_JULessSortItem2@2@@Z status=matched name=sub_14070db00 subsys=client_entities
// @decomp va=0x140712a60 symbol=??$_Pop_heap_hole_by_index@PEAPEAUSortItem2@Sort2_W11ClientA@@PEAU12@ULessSortItem2@2@@std@@YAXPEAPEAUSortItem2@Sort2_W11ClientA@@_J1$$QEAPEAU12@ULessSortItem2@2@@Z status=matched name=sub_140712a60 subsys=client_entities
// @decomp va=0x1407143c0 symbol=??$_Med3_unchecked@PEAPEAUSortItem2@Sort2_W11ClientA@@ULessSortItem2@2@@std@@YAXPEAPEAUSortItem2@Sort2_W11ClientA@@00ULessSortItem2@2@@Z status=matched name=sub_1407143c0 subsys=client_entities

static void InstantiateSort2(SortItem2** a0, SortItem2** a1)
{
    std::sort(a0, a1, LessSortItem2{});
}

} // namespace Sort2_W11ClientA

void* g_W11Sort2Keep = (void*)&Sort2_W11ClientA::InstantiateSort2;
