// Client entities: std:: algorithm sort instantiation for client scores match.
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientScoresMatch
{
using Item = u16;
struct Scores
{
    byte pad[0x12df0];
    u16 scores[65536];
};
extern "C" Scores g_Scores_164C7C9C0;

struct Compare
{
    bool operator()(Item a, Item b) const { return g_Scores_164C7C9C0.scores[a] < g_Scores_164C7C9C0.scores[b]; }
};

auto g_KeepSort = &std::_Sort_unchecked<Item*, Compare>;
}

// @decomp va=0x14091c3c0 symbol=??$_Sort_unchecked@PEAGUCompare@ClientScoresMatch@@@std@@YAXPEAG0_JUCompare@ClientScoresMatch@@@Z status=cleaned name=Sort_unchecked subsys=client_entities
