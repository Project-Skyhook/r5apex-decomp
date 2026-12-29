// Client entities: std:: algorithm sort and median-guess partition instantiation for client names.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientNames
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

struct Item { const char* name; byte rest[16]; };

struct Compare
{
    bool operator()(const Item& a, const Item& b) const { return Compare_140466D30(a.name, b.name) < 0; }
};

auto g_KeepSort = &std::_Sort_unchecked<Item*, Compare>;
}

// @decomp va=0x14070de30 symbol=??$_Sort_unchecked@PEAUItem@ClientNames@@UCompare@2@@std@@YAXPEAUItem@ClientNames@@0_JUCompare@2@@Z status=cleaned name=Sort_unchecked subsys=client_entities
// @decomp va=0x140711570 symbol=??$_Partition_by_median_guess_unchecked@PEAUItem@ClientNames@@UCompare@2@@std@@YA?AU?$pair@PEAUItem@ClientNames@@PEAU12@@0@PEAUItem@ClientNames@@0UCompare@3@@Z status=cleaned name=Partition_by_median_guess_unchecked subsys=client_entities
