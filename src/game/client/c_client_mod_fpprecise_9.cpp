// Client entities: std:: algorithm sort instantiation for client near.
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientNear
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
    float distance;
    Vector position;
    int a, b;
    bool active;
};

struct Compare
{
    bool operator()(const Item& a, const Item& b) const { return a.distance < b.distance; }
};

auto g_KeepSort = &std::_Sort_unchecked<Item*, Compare>;
}

// @decomp va=0x140900970 symbol=??$_Sort_unchecked@PEAUItem@ClientNear@@UCompare@2@@std@@YAXPEAUItem@ClientNear@@0_JUCompare@2@@Z status=cleaned name=Sort_unchecked subsys=client_entities
