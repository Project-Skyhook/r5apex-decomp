// Client entities: std:: algorithm median-guess partition instantiation for client distance partition.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientDistancePartition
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

// @decomp va=0x1409000d0 symbol=??$_Partition_by_median_guess_unchecked@PEAUItem@ClientDistancePartition@@UCompare@2@@std@@YA?AU?$pair@PEAUItem@ClientDistancePartition@@PEAU12@@0@PEAUItem@ClientDistancePartition@@0UCompare@3@@Z status=cleaned name=Partition_by_median_guess_unchecked subsys=client_entities

