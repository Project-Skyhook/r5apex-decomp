// Server AI ??$ sort unchecked@peau nav score@@u nav order@@@std@@yaxpeau nav score@@0 ju nav order@@@z.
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

// @decomp va=0x140f3f1b0 symbol=??$_Sort_unchecked@PEAUNavScore@@UNavOrder@@@std@@YAXPEAUNavScore@@0_JUNavOrder@@@Z status=cleaned name=??$_Sort_unchecked@PEAUNavScore@@UNavOrder@@@std@@YAXPEAUNavScore@@0_JUNavOrder@@@Z subsys=ai_and_nav
extern "C" void SortNavScores(NavScore* first, NavScore* last)
{
    std::sort(first, last, NavOrder());
}
