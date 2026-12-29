// Explicit std::_Sort_unchecked instantiation for weapon candidate entries.
#include "tier0/platform.h"
#include <algorithm>

namespace WeaponCandidateSort
{
struct Vec3
{
    float x, y, z;

    Vec3& operator=(const Vec3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

struct Candidate
{
    s64 entity;
    Vec3 position;
};

struct Less
{
    bool operator()(const Candidate&, const Candidate&) const;
};
}

using namespace WeaponCandidateSort;
using Predicate = std::_Ref_fn<Less>;

// @decomp va=0x1409c4c40 symbol=??$_Sort_unchecked@PEAUCandidate@WeaponCandidateSort@@U?$_Ref_fn@ULess@WeaponCandidateSort@@@std@@@std@@YAXPEAUCandidate@WeaponCandidateSort@@0_JU?$_Ref_fn@ULess@WeaponCandidateSort@@@0@@Z status=cleaned name=WeaponCandidateSort_SortUnchecked subsys=weapons_and_combat
// @decomp va=0x1409c5700 symbol=??$_Partition_by_median_guess_unchecked@PEAUCandidate@WeaponCandidateSort@@U?$_Ref_fn@ULess@WeaponCandidateSort@@@std@@@std@@YA?AU?$pair@PEAUCandidate@WeaponCandidateSort@@PEAU12@@0@PEAUCandidate@WeaponCandidateSort@@0U?$_Ref_fn@ULess@WeaponCandidateSort@@@0@@Z status=cleaned name=WeaponCandidateSort_PartitionByMedianGuess subsys=weapons_and_combat
// @decomp va=0x1409c5b80 symbol=??$_Make_heap_unchecked@PEAUCandidate@WeaponCandidateSort@@U?$_Ref_fn@ULess@WeaponCandidateSort@@@std@@@std@@YAXPEAUCandidate@WeaponCandidateSort@@0U?$_Ref_fn@ULess@WeaponCandidateSort@@@0@@Z status=cleaned name=WeaponCandidateSort_MakeHeap subsys=weapons_and_combat
template void std::_Sort_unchecked(Candidate*, Candidate*, ptrdiff_t, Predicate);
