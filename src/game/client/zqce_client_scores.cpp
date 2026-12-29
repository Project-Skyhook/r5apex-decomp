// Client entities: std:: algorithm sort instantiation for client scores.
#include "tier0/platform.h"
#include <algorithm>

namespace ClientScores
{
struct Item
{
    u32 id, score, value;
    int order;
};
struct Compare
{
    bool operator()(const Item& a, const Item& b) const
    {
        return a.order < b.order || (a.order == b.order && a.score > b.score);
    }
};

// @decomp va=0x14091c6a0 symbol=??$_Sort_unchecked@PEAUItem@ClientScores@@UCompare@2@@std@@YAXPEAUItem@ClientScores@@0_JUCompare@2@@Z status=cleaned name=ClientScores::Sort subsys=client_entities
auto g_KeepSort = &std::_Sort_unchecked<Item*, Compare>;
}
