// STL sort and heap-partition template instantiations for particle helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <algorithm>

struct SortElem8W9
{
    f32 key;
    s32 val;
};

struct SortPred8W9
{
    bool operator()(const SortElem8W9& a, const SortElem8W9& b) const { return a.key < b.key; }
};

struct SortElem8Off4W9
{
    s32 val;
    f32 key;
};

struct SortPred8Off4W9
{
    bool operator()(const SortElem8Off4W9& a, const SortElem8Off4W9& b) const { return a.key < b.key; }
};

struct SortElem12W9
{
    f32 key;
    u32 a;
    u32 b;
};

struct SortPred12GreaterW9
{
    bool operator()(const SortElem12W9& a, const SortElem12W9& b) const { return a.key > b.key; }
};

struct SortElem16IntW9
{
    s32 key;
    u32 a;
    u32 b;
    u32 c;
};

struct SortPred16IntW9
{
    bool operator()(const SortElem16IntW9& a, const SortElem16IntW9& b) const { return a.key < b.key; }
};

struct SortPredU8W9
{
    bool operator()(u8 a, u8 b) const { return a < b; }
};

// @decomp va=0x140f427e0 symbol=??$_Guess_median_unchecked@PEAUSortElem8W9@@USortPred8W9@@@std@@YAXPEAUSortElem8W9@@00USortPred8W9@@@Z status=cleaned name=std::_Guess_median_unchecked<SortElem8> subsys=particles
// @decomp va=0x140f40f80 symbol=??$_Partition_by_median_guess_unchecked@PEAUSortElem8W9@@USortPred8W9@@@std@@YA?AU?$pair@PEAUSortElem8W9@@PEAU1@@0@PEAUSortElem8W9@@0USortPred8W9@@@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<SortElem8> subsys=particles
// @decomp va=0x140f430e0 symbol=??$_Guess_median_unchecked@PEAUSortElem8Off4W9@@USortPred8Off4W9@@@std@@YAXPEAUSortElem8Off4W9@@00USortPred8Off4W9@@@Z status=cleaned name=std::_Guess_median_unchecked<SortElem8Off4> subsys=particles
// @decomp va=0x140f424e0 symbol=??$_Partition_by_median_guess_unchecked@PEAUSortElem8Off4W9@@USortPred8Off4W9@@@std@@YA?AU?$pair@PEAUSortElem8Off4W9@@PEAU1@@0@PEAUSortElem8Off4W9@@0USortPred8Off4W9@@@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<SortElem8Off4> subsys=particles
// @decomp va=0x140f40c50 symbol=??$_Sort_unchecked@PEAUSortElem8Off4W9@@USortPred8Off4W9@@@std@@YAXPEAUSortElem8Off4W9@@0_JUSortPred8Off4W9@@@Z status=cleaned name=std::_Sort_unchecked<SortElem8Off4> subsys=particles
// @decomp va=0x140f423c0 symbol=??$_Pop_heap_hole_by_index@PEAUSortElem12W9@@U1@USortPred12GreaterW9@@@std@@YAXPEAUSortElem12W9@@_J1$$QEAU1@USortPred12GreaterW9@@@Z status=cleaned name=std::_Pop_heap_hole_by_index<SortElem12Greater> subsys=particles

extern "C" void KeepSortInstantiationsW9(
    SortElem8W9* a, SortElem8W9* b,
    SortElem8Off4W9* c, SortElem8Off4W9* d,
    SortElem12W9* e, SortElem12W9* f,
    u8* g, u8* h,
    SortElem16IntW9* i, SortElem16IntW9* j)
{
    std::sort(a, b, SortPred8W9());
    std::sort(c, d, SortPred8Off4W9());
    std::sort(e, f, SortPred12GreaterW9());
    std::sort(g, h, SortPredU8W9());
    std::sort(i, j, SortPred16IntW9());
}

// @decomp va=0x140f3f190 symbol=AI_SortRange_140F3F190 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SortRange_140F3F190(SortElem8Off4W9* first, SortElem8Off4W9* last, SortPred8Off4W9 predicate)
{
    std::sort(first, last, predicate);
}
