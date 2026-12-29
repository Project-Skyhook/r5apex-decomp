// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <algorithm>

struct NavCandidate
{
    float score;
    int index;
    int flags;
};

struct NavGreater
{
    bool operator()(const NavCandidate& a, const NavCandidate& b) const
    {
        return a.score > b.score;
    }
};

// @decomp va=0x140f3ede0 symbol=??$_Sort_unchecked@PEAUNavCandidate@@UNavGreater@@@std@@YAXPEAUNavCandidate@@0_JUNavGreater@@@Z status=matched name=sub_140f3ede0 subsys=ai_and_nav
extern "C" void SortNavCandidates(NavCandidate* first, NavCandidate* last)
{
    std::sort(first, last, NavGreater());
}
