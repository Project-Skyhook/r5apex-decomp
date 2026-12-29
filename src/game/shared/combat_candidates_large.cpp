// Source Engine: Heap-sift and median-of-three helpers for sorting combat candidates.
#include "tier0/platform.h"
#include <algorithm>

namespace CombatCandidates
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
    void* entity;
    Vec3 position;
};

struct Less
{
    bool operator()(const Candidate&, const Candidate&) const;
};
}

using namespace CombatCandidates;
using Predicate = std::_Ref_fn<Less>;

// @decomp va=0x1409c6240 symbol=??$_Pop_heap_hole_by_index@PEAUCandidate@CombatCandidates@@U12@U?$_Ref_fn@ULess@CombatCandidates@@@std@@@std@@YAXPEAUCandidate@CombatCandidates@@_J1$$QEAU12@U?$_Ref_fn@ULess@CombatCandidates@@@0@@Z status=cleaned name=CombatCandidates::PopHeapHoleByIndex subsys=weapons_and_combat
// @decomp va=0x1409c68d0 symbol=??$_Med3_unchecked@PEAUCandidate@CombatCandidates@@U?$_Ref_fn@ULess@CombatCandidates@@@std@@@std@@YAXPEAUCandidate@CombatCandidates@@00U?$_Ref_fn@ULess@CombatCandidates@@@0@@Z status=cleaned name=CombatCandidates::Med3Unchecked subsys=weapons_and_combat
template void std::_Sort_unchecked(Candidate*, Candidate*, ptrdiff_t, Predicate);
