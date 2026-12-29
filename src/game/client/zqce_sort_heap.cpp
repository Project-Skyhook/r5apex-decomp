// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientNearHeap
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

// @decomp va=0x1409021d0 symbol=??$_Make_heap_unchecked@PEAUItem@ClientNearHeap@@UCompare@2@@std@@YAXPEAUItem@ClientNearHeap@@0UCompare@2@@Z status=matched name=Make_heap_unchecked subsys=client_entities
// @decomp va=0x140902e00 symbol=??$_Pop_heap_hole_by_index@PEAUItem@ClientNearHeap@@U12@UCompare@2@@std@@YAXPEAUItem@ClientNearHeap@@_J1$$QEAU12@UCompare@2@@Z status=matched name=Pop_heap_hole_by_index subsys=client_entities
