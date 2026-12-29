// Client entities: std:: algorithm median-guess partition instantiation for client strings match.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientStringsMatch
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

using Item = const char*;

struct Compare
{
    bool operator()(Item a, Item b) const { return Compare_140466D30(a, b) < 0; }
};

auto g_KeepSort = &std::_Sort_unchecked<Item*, Compare>;
}

// @decomp va=0x140902450 symbol=??$_Partition_by_median_guess_unchecked@PEAPEBDUCompare@ClientStringsMatch@@@std@@YA?AU?$pair@PEAPEBDPEAPEBD@0@PEAPEBD0UCompare@ClientStringsMatch@@@Z status=cleaned name=Partition_by_median_guess_unchecked subsys=client_entities
