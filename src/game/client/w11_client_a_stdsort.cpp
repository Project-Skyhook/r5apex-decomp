// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace StdSort_W11ClientA
{

struct ElemA { u8 pad[0xea0]; u64 key; };
struct ElemB { u8 pad[0xa18]; s32 key; };
struct Elem16A { s32 type; float dist; u8 pad[6]; u8 flag; u8 pad2; };
struct Elem16B { s32 type; float dist; u8 pad[7]; bool flag; };
struct Elem16C { u64 id; float dist; u32 extra; };

struct LessA { bool operator()(const ElemA* a, const ElemA* b) const { return a->key > b->key; } };
struct LessB { bool operator()(const ElemB* a, const ElemB* b) const { return a->key > b->key; } };
struct Less16A
{
    bool operator()(const Elem16A& a, const Elem16A& b) const
    {
        if (a.type != 6 && b.type != 6)
        {
            if (a.flag != b.flag)
                return a.flag < b.flag;
            return b.dist < a.dist;
        }
        return b.type == 6;
    }
};
struct Less16B
{
    bool operator()(const Elem16B& a, const Elem16B& b) const
    {
        if (a.type != b.type)
            return a.type < b.type;
        if (a.flag != b.flag)
            return a.flag;
        return b.dist < a.dist;
    }
};
struct Less16C { bool operator()(const Elem16C& a, const Elem16C& b) const { return a.dist > b.dist; } };

// @decomp va=0x1406b45b0 symbol=??$_Sort_unchecked@PEAPEAUElemB@StdSort_W11ClientA@@ULessB@2@@std@@YAXPEAPEAUElemB@StdSort_W11ClientA@@0_JULessB@2@@Z status=matched name=sub_1406b45b0 subsys=client_entities
// @decomp va=0x1406b8510 symbol=??$_Make_heap_unchecked@PEAUElem16A@StdSort_W11ClientA@@ULess16A@2@@std@@YAXPEAUElem16A@StdSort_W11ClientA@@0ULess16A@2@@Z status=matched name=sub_1406b8510 subsys=client_entities
// @decomp va=0x1406b89f0 symbol=??$_Make_heap_unchecked@PEAUElem16B@StdSort_W11ClientA@@ULess16B@2@@std@@YAXPEAUElem16B@StdSort_W11ClientA@@0ULess16B@2@@Z status=matched name=sub_1406b89f0 subsys=client_entities
// @decomp va=0x1406b8b80 symbol=??$_Partition_by_median_guess_unchecked@PEAUElem16C@StdSort_W11ClientA@@ULess16C@2@@std@@YA?AU?$pair@PEAUElem16C@StdSort_W11ClientA@@PEAU12@@0@PEAUElem16C@StdSort_W11ClientA@@0ULess16C@3@@Z status=matched name=sub_1406b8b80 subsys=client_entities
// @decomp va=0x1406bb440 symbol=??$_Pop_heap_hole_by_index@PEAUElem16A@StdSort_W11ClientA@@U12@ULess16A@2@@std@@YAXPEAUElem16A@StdSort_W11ClientA@@_J1$$QEAU12@ULess16A@2@@Z status=matched name=sub_1406bb440 subsys=client_entities
// @decomp va=0x1406bb580 symbol=??$_Pop_heap_hole_by_index@PEAUElem16B@StdSort_W11ClientA@@U12@ULess16B@2@@std@@YAXPEAUElem16B@StdSort_W11ClientA@@_J1$$QEAU12@ULess16B@2@@Z status=matched name=sub_1406bb580 subsys=client_entities
// @decomp va=0x1406bb6b0 symbol=??$_Guess_median_unchecked@PEAUElem16C@StdSort_W11ClientA@@ULess16C@2@@std@@YAXPEAUElem16C@StdSort_W11ClientA@@00ULess16C@2@@Z status=matched name=sub_1406bb6b0 subsys=client_entities
// @decomp va=0x1406bb890 symbol=??$_Pop_heap_hole_by_index@PEAUElem16C@StdSort_W11ClientA@@U12@ULess16C@2@@std@@YAXPEAUElem16C@StdSort_W11ClientA@@_J1$$QEAU12@ULess16C@2@@Z status=matched name=sub_1406bb890 subsys=client_entities
// @decomp va=0x1406bb980 symbol=??$_Guess_median_unchecked@PEAPEAUElemA@StdSort_W11ClientA@@ULessA@2@@std@@YAXPEAPEAUElemA@StdSort_W11ClientA@@00ULessA@2@@Z status=matched name=sub_1406bb980 subsys=client_entities
// @decomp va=0x1406bbb80 symbol=??$_Guess_median_unchecked@PEAPEAUElemB@StdSort_W11ClientA@@ULessB@2@@std@@YAXPEAPEAUElemB@StdSort_W11ClientA@@00ULessB@2@@Z status=matched name=sub_1406bbb80 subsys=client_entities
// @decomp va=0x1406bcbb0 symbol=??$_Med3_unchecked@PEAUElem16A@StdSort_W11ClientA@@ULess16A@2@@std@@YAXPEAUElem16A@StdSort_W11ClientA@@00ULess16A@2@@Z status=matched name=sub_1406bcbb0 subsys=client_entities
// @decomp va=0x1406bcc80 symbol=??$_Med3_unchecked@PEAUElem16B@StdSort_W11ClientA@@ULess16B@2@@std@@YAXPEAUElem16B@StdSort_W11ClientA@@00ULess16B@2@@Z status=matched name=sub_1406bcc80 subsys=client_entities

static void InstantiateSortHelpers(
    ElemA** a0, ElemA** a1,
    ElemB** b0, ElemB** b1,
    Elem16A* c0, Elem16A* c1,
    Elem16B* d0, Elem16B* d1,
    Elem16C* e0, Elem16C* e1)
{
    std::sort(a0, a1, LessA{});
    std::sort(b0, b1, LessB{});
    std::sort(c0, c1, Less16A{});
    std::sort(d0, d1, Less16B{});
    std::sort(e0, e1, Less16C{});
    std::_Pop_heap_hole_by_index(e0, ptrdiff_t(0), ptrdiff_t(1), Elem16C{}, Less16C{});
}

} // namespace StdSort_W11ClientA

void* g_W11StdSortKeep = (void*)&StdSort_W11ClientA::InstantiateSortHelpers;
