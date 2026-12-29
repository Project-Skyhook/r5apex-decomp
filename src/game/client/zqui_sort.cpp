// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace HudSort16
{

struct Elem16Int
{
    u64 a;
    s32 key;
    u32 b;
};

struct LessInt
{
    bool m_bUnused;
    bool operator()(const Elem16Int& a, const Elem16Int& b) const
    {
        return a.key < b.key;
    }
};
// @decomp va=0x140950a60 symbol=??$_Sort_unchecked@PEAUElem16Int@HudSort16@@ULessInt@2@@std@@YAXPEAUElem16Int@HudSort16@@0_JULessInt@2@@Z status=cleaned name=std::_Sort_unchecked<Elem16Int,LessInt> subsys=hud_and_rui
// @decomp va=0x140950f50 symbol=??$_Guess_median_unchecked@PEAUElem16Int@HudSort16@@ULessInt@2@@std@@YAXPEAUElem16Int@HudSort16@@00ULessInt@2@@Z status=cleaned name=std::_Guess_median_unchecked<Elem16Int,LessInt> subsys=hud_and_rui

static void Instantiate(Elem16Int* first, Elem16Int* last, bool flag)
{
    std::sort(first, last, LessInt{ flag });
}
}

void* g_HudSort16Keep = (void*)&HudSort16::Instantiate;
