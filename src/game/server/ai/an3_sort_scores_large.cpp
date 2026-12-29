// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <algorithm>

struct NavScore
{
    float score;
    int index;
};

struct NavOrder
{
    bool operator()(const NavScore& a, const NavScore& b) const
    {
        return a.score < b.score;
    }
};

// @decomp va=0x140f3f1b0 symbol=??$_Sort_unchecked@PEAUNavScore@@UNavOrder@@@std@@YAXPEAUNavScore@@0_JUNavOrder@@@Z status=matched name=sub_140f3f1b0 subsys=ai_and_nav
extern "C" void SortNavScores(NavScore* first, NavScore* last)
{
    std::sort(first, last, NavOrder());
}
