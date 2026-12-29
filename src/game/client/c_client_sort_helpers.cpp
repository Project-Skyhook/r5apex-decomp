// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// MSVC std::sort and heap helper instantiations for client sorting.
#include "tier0/platform.h"
#include <algorithm>

// ===========================================================================
// ---------------------------------------------------------------------------
// MSVC std::sort / heap helper instantiations for client entity sorting
// ---------------------------------------------------------------------------

namespace ClientSortA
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

// @decomp va=0x1406b45b0 symbol=??$_Sort_unchecked@PEAPEAUElemB@ClientSortA@@ULessB@2@@std@@YAXPEAPEAUElemB@ClientSortA@@0_JULessB@2@@Z status=cleaned name=std::_Sort_unchecked<ElemB*,LessB> subsys=client_entities
// @decomp va=0x1406b8510 symbol=??$_Make_heap_unchecked@PEAUElem16A@ClientSortA@@ULess16A@2@@std@@YAXPEAUElem16A@ClientSortA@@0ULess16A@2@@Z status=cleaned name=std::_Make_heap_unchecked<Elem16A*,Less16A> subsys=client_entities
// @decomp va=0x1406b89f0 symbol=??$_Make_heap_unchecked@PEAUElem16B@ClientSortA@@ULess16B@2@@std@@YAXPEAUElem16B@ClientSortA@@0ULess16B@2@@Z status=cleaned name=std::_Make_heap_unchecked<Elem16B*,Less16B> subsys=client_entities
// @decomp va=0x1406b8b80 symbol=??$_Partition_by_median_guess_unchecked@PEAUElem16C@ClientSortA@@ULess16C@2@@std@@YA?AU?$pair@PEAUElem16C@ClientSortA@@PEAU12@@0@PEAUElem16C@ClientSortA@@0ULess16C@3@@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<Elem16C*,Less16C> subsys=client_entities
// @decomp va=0x1406bb440 symbol=??$_Pop_heap_hole_by_index@PEAUElem16A@ClientSortA@@U12@ULess16A@2@@std@@YAXPEAUElem16A@ClientSortA@@_J1$$QEAU12@ULess16A@2@@Z status=cleaned name=std::_Pop_heap_hole_by_index<Elem16A*,Less16A> subsys=client_entities
// @decomp va=0x1406bb580 symbol=??$_Pop_heap_hole_by_index@PEAUElem16B@ClientSortA@@U12@ULess16B@2@@std@@YAXPEAUElem16B@ClientSortA@@_J1$$QEAU12@ULess16B@2@@Z status=cleaned name=std::_Pop_heap_hole_by_index<Elem16B*,Less16B> subsys=client_entities
// @decomp va=0x1406bb6b0 symbol=??$_Guess_median_unchecked@PEAUElem16C@ClientSortA@@ULess16C@2@@std@@YAXPEAUElem16C@ClientSortA@@00ULess16C@2@@Z status=cleaned name=std::_Guess_median_unchecked<Elem16C*,Less16C> subsys=client_entities
// @decomp va=0x1406bb890 symbol=??$_Pop_heap_hole_by_index@PEAUElem16C@ClientSortA@@U12@ULess16C@2@@std@@YAXPEAUElem16C@ClientSortA@@_J1$$QEAU12@ULess16C@2@@Z status=cleaned name=std::_Pop_heap_hole_by_index<Elem16C*,Less16C> subsys=client_entities
// @decomp va=0x1406bb980 symbol=??$_Guess_median_unchecked@PEAPEAUElemA@ClientSortA@@ULessA@2@@std@@YAXPEAPEAUElemA@ClientSortA@@00ULessA@2@@Z status=cleaned name=std::_Guess_median_unchecked<ElemA*,LessA> subsys=client_entities
// @decomp va=0x1406bbb80 symbol=??$_Guess_median_unchecked@PEAPEAUElemB@ClientSortA@@ULessB@2@@std@@YAXPEAPEAUElemB@ClientSortA@@00ULessB@2@@Z status=cleaned name=std::_Guess_median_unchecked<ElemB*,LessB> subsys=client_entities
// @decomp va=0x1406bcbb0 symbol=??$_Med3_unchecked@PEAUElem16A@ClientSortA@@ULess16A@2@@std@@YAXPEAUElem16A@ClientSortA@@00ULess16A@2@@Z status=cleaned name=std::_Med3_unchecked<Elem16A*,Less16A> subsys=client_entities
// @decomp va=0x1406bcc80 symbol=??$_Med3_unchecked@PEAUElem16B@ClientSortA@@ULess16B@2@@std@@YAXPEAUElem16B@ClientSortA@@00ULess16B@2@@Z status=cleaned name=std::_Med3_unchecked<Elem16B*,Less16B> subsys=client_entities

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

} // namespace ClientSortA

void* g_ClientSortAKeep = (void*)&ClientSortA::InstantiateSortHelpers;

// ===========================================================================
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

// ===========================================================================
// ---------------------------------------------------------------------------
// MSVC std::sort / heap instantiations for 16-byte client sort records
// ---------------------------------------------------------------------------

namespace ClientSort16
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

// @decomp va=0x1407b3180 symbol=??$_Sort_unchecked@PEAUElem16Int@ClientSort16@@ULessInt@2@@std@@YAXPEAUElem16Int@ClientSort16@@0_JULessInt@2@@Z status=cleaned name=std::_Sort_unchecked<Elem16Int,LessInt> subsys=client_entities
// @decomp va=0x1407b7af0 symbol=??$_Guess_median_unchecked@PEAUElem16Int@ClientSort16@@ULessInt@2@@std@@YAXPEAUElem16Int@ClientSort16@@00ULessInt@2@@Z status=cleaned name=std::_Guess_median_unchecked<Elem16Int,LessInt> subsys=client_entities
// @decomp va=0x1407b7f70 symbol=??$_Pop_heap_hole_by_index@PEAUElem16Idx@ClientSort16@@U12@ULessIdx@2@@std@@YAXPEAUElem16Idx@ClientSort16@@_J1$$QEAU12@ULessIdx@2@@Z status=cleaned name=std::_Pop_heap_hole_by_index<Elem16Idx,LessIdx> subsys=client_entities
// @decomp va=0x1407b9650 symbol=??$_Med3_unchecked@PEAUElem16Idx@ClientSort16@@ULessIdx@2@@std@@YAXPEAUElem16Idx@ClientSort16@@00ULessIdx@2@@Z status=cleaned name=std::_Med3_unchecked<Elem16Idx,LessIdx> subsys=client_entities
// @decomp va=0x1407b7c80 symbol=??$_Partition_by_median_guess_unchecked@PEAUElem16Flt@ClientSort16@@ULessFlt@2@@std@@YA?AU?$pair@PEAUElem16Flt@ClientSort16@@PEAU12@@0@PEAUElem16Flt@ClientSort16@@0ULessFlt@3@@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<Elem16Flt,LessFlt> subsys=client_entities
// @decomp va=0x1407b9380 symbol=??$_Guess_median_unchecked@PEAUElem16Flt@ClientSort16@@ULessFlt@2@@std@@YAXPEAUElem16Flt@ClientSort16@@00ULessFlt@2@@Z status=cleaned name=std::_Guess_median_unchecked<Elem16Flt,LessFlt> subsys=client_entities
// @decomp va=0x1407b9560 symbol=??$_Pop_heap_hole_by_index@PEAUElem16Flt@ClientSort16@@U12@ULessFlt@2@@std@@YAXPEAUElem16Flt@ClientSort16@@_J1$$QEAU12@ULessFlt@2@@Z status=cleaned name=std::_Pop_heap_hole_by_index<Elem16Flt,LessFlt> subsys=client_entities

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

} // namespace ClientSort16

void* g_ClientSort16Keep = (void*)&ClientSort16::Instantiate;

// ===========================================================================
// ---------------------------------------------------------------------------
// MSVC std::_Partition_by_median_guess_unchecked for 64-byte elements
// ---------------------------------------------------------------------------

namespace ClientSortFnPtr
{

struct Elem64
{
    u64 data[8];
};
static_assert(sizeof(Elem64) == 0x40, "Elem64 must be 0x40 bytes");

typedef bool (*Cmp64)(const Elem64&, const Elem64&);

// @decomp va=0x1407b5100 symbol=??$_Partition_by_median_guess_unchecked@PEAUElem64@ClientSortFnPtr@@P6A_NAEBU12@0@Z@std@@YA?AU?$pair@PEAUElem64@ClientSortFnPtr@@PEAU12@@0@PEAUElem64@ClientSortFnPtr@@0P6A_NAEBU23@1@Z@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<Elem64,CmpFnPtr> subsys=client_entities

static void Instantiate(Elem64* a0, Elem64* a1, Cmp64 c64)
{
    std::sort(a0, a1, c64);
}

} // namespace ClientSortFnPtr

void* g_ClientSortFnPtrKeep = (void*)&ClientSortFnPtr::Instantiate;

// ===========================================================================
namespace ClientSortB0
{

struct Sub20
{
    f32 a[4];
    f32 b[4];
    f32 c[4];
};

struct Sub80
{
    f32 data[4];
};

struct Sub90
{
    f32 x, y;
};

struct ElemB0
{
    u32   f00;
    u32   f04;
    u16   f08;
    u16   f0a;
    u16   f0c;
    u16   f0e;
    u64   f10;
    u64   f18;
    Sub20 f20;
    u64   f50;
    u64   f58;
    u64   f60;
    u32   f68;
    u32   f6c;
    u32   f70;
    u32   f74;
    u32   f78;
    u32   f7c;
    Sub80 f80;
    Sub90 f90;
    u64   f98;
    u32   fa0;
    u32   m_bits0 : 24;
    u32   m_bits1 : 1;
    u32   m_bits2 : 1;
    u32   m_bits3 : 6;
    u8    pad_a8[8];

    DECOMP_NOINLINE ElemB0(const ElemB0& o);
    ElemB0() {}
};
static_assert(sizeof(ElemB0) == 0xB0, "ElemB0 must be 0xB0 bytes");

// @decomp va=0x1407b6500 symbol=??0ElemB0@ClientSortB0@@QEAA@AEBU01@@Z status=cleaned name=ClientSortB0::ElemB0::ElemB0(copy) subsys=client_entities
DECOMP_NOINLINE ElemB0::ElemB0(const ElemB0& o)
{
    f00 = o.f00;
    f04 = o.f04;
    f08 = o.f08;
    f0a = o.f0a;
    f0c = o.f0c;
    f0e = o.f0e;
    f10 = o.f10;
    f20 = o.f20;
    f50 = o.f50;
    f58 = o.f58;
    f60 = o.f60;
    f68 = o.f68;
    f6c = o.f6c;
    f70 = o.f70;
    f74 = o.f74;
    f78 = o.f78;
    f7c = o.f7c;
    f80 = o.f80;
    f90 = o.f90;
    f98 = o.f98;
    fa0 = o.fa0;
    m_bits0 = o.m_bits0;
    m_bits1 = o.m_bits1;
    m_bits2 = o.m_bits2;
}

static void Instantiate(const ElemB0* src, ElemB0* dst)
{
    new (dst) ElemB0(*src);
}

} // namespace ClientSortB0

void* g_ClientSortB0Keep = (void*)&ClientSortB0::Instantiate;
