// Client entities: std:: algorithm sort and heap build instantiation for client distances.
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientDistances
{
struct Vector
{
    float x, y, z;

    Vector& operator=(const Vector& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Item
{
    void* entity;
    Vector position;
    float distance;
};
struct Compare
{
    bool operator()(const Item& a, const Item& b) const { return a.distance > b.distance; }
};

auto g_KeepSort = &std::_Sort_unchecked<Item*, Compare>;
}

// @decomp va=0x140902cd0 symbol=??$_Med3_unchecked@PEAUItem@ClientDistances@@UCompare@2@@std@@YAXPEAUItem@ClientDistances@@00UCompare@2@@Z status=cleaned name=ClientDistances::MedianOfThree subsys=client_entities
// @decomp va=0x1408fec20 symbol=??$_Sort_unchecked@PEAUItem@ClientDistances@@UCompare@2@@std@@YAXPEAUItem@ClientDistances@@0_JUCompare@2@@Z status=cleaned name=Sort_unchecked subsys=client_entities
// @decomp va=0x140900780 symbol=??$_Make_heap_unchecked@PEAUItem@ClientDistances@@UCompare@2@@std@@YAXPEAUItem@ClientDistances@@0UCompare@2@@Z status=cleaned name=Make_heap_unchecked subsys=client_entities
