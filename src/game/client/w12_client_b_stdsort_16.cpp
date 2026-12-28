// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace StdSort_W12ClientB
{

struct Elem16Int
{
    u64 a;
    s32 key;
    u32 b;
};

struct Elem16Flt
{
    u64 a;
    u32 b;
    f32 dist;
};

struct RefElem
{
    u8  pad00[0x0C];
    f32 dist;
};

struct Elem16Idx
{
    u32 a;
    u32 idx;
    u64 b;
};

struct LessInt
{
    bool m_bUnused;
    bool operator()(const Elem16Int& a, const Elem16Int& b) const
    {
        return a.key < b.key;
    }
};

struct LessFlt
{
    bool operator()(const Elem16Flt& a, const Elem16Flt& b) const
    {
        return a.dist < b.dist;
    }
};

struct LessIdx
{
    const RefElem* m_pBase;
    bool operator()(const Elem16Idx& a, const Elem16Idx& b) const
    {
        return m_pBase[a.idx].dist < m_pBase[b.idx].dist;
    }
};

// @decomp va=0x1407b3180 symbol=??$_Sort_unchecked@PEAUElem16Int@StdSort_W12ClientB@@ULessInt@2@@std@@YAXPEAUElem16Int@StdSort_W12ClientB@@0_JULessInt@2@@Z status=matched name=sub_1407b3180 subsys=client_entities
// @decomp va=0x1407b7af0 symbol=??$_Guess_median_unchecked@PEAUElem16Int@StdSort_W12ClientB@@ULessInt@2@@std@@YAXPEAUElem16Int@StdSort_W12ClientB@@00ULessInt@2@@Z status=matched name=sub_1407b7af0 subsys=client_entities
// @decomp va=0x1407b7f70 symbol=??$_Pop_heap_hole_by_index@PEAUElem16Idx@StdSort_W12ClientB@@U12@ULessIdx@2@@std@@YAXPEAUElem16Idx@StdSort_W12ClientB@@_J1$$QEAU12@ULessIdx@2@@Z status=matched name=sub_1407b7f70 subsys=client_entities
// @decomp va=0x1407b9650 symbol=??$_Med3_unchecked@PEAUElem16Idx@StdSort_W12ClientB@@ULessIdx@2@@std@@YAXPEAUElem16Idx@StdSort_W12ClientB@@00ULessIdx@2@@Z status=matched name=sub_1407b9650 subsys=client_entities
// @decomp va=0x1407b7c80 symbol=??$_Partition_by_median_guess_unchecked@PEAUElem16Flt@StdSort_W12ClientB@@ULessFlt@2@@std@@YA?AU?$pair@PEAUElem16Flt@StdSort_W12ClientB@@PEAU12@@0@PEAUElem16Flt@StdSort_W12ClientB@@0ULessFlt@3@@Z status=matched name=sub_1407b7c80 subsys=client_entities
// @decomp va=0x1407b9380 symbol=??$_Guess_median_unchecked@PEAUElem16Flt@StdSort_W12ClientB@@ULessFlt@2@@std@@YAXPEAUElem16Flt@StdSort_W12ClientB@@00ULessFlt@2@@Z status=matched name=sub_1407b9380 subsys=client_entities
// @decomp va=0x1407b9560 symbol=??$_Pop_heap_hole_by_index@PEAUElem16Flt@StdSort_W12ClientB@@U12@ULessFlt@2@@std@@YAXPEAUElem16Flt@StdSort_W12ClientB@@_J1$$QEAU12@ULessFlt@2@@Z status=matched name=sub_1407b9560 subsys=client_entities

static void Instantiate(
    Elem16Int* a0, Elem16Int* a1, bool flag,
    Elem16Flt* b0, Elem16Flt* b1,
    Elem16Idx* c0, Elem16Idx* c1, const RefElem* base)
{
    std::sort(a0, a1, LessInt{ flag });
    std::sort(b0, b1, LessFlt{});
    std::sort(c0, c1, LessIdx{ base });
    std::_Pop_heap_hole_by_index(b0, ptrdiff_t(0), ptrdiff_t(1), Elem16Flt{}, LessFlt{});
}

} // namespace StdSort_W12ClientB

void* g_W12ClientBStdSort16Keep = (void*)&StdSort_W12ClientB::Instantiate;
