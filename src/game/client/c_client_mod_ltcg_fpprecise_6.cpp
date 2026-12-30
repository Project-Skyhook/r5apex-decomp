// Sort visible items by their distance along the view direction.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientDepthOrder
{
struct Point
{
    float x, y, z;
    FORCEINLINE float Dot(const Point& p) const
    {
        return x * p.x + y * p.y + z * p.z;
    }
    FORCEINLINE Point& operator=(const Point& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct Item
{
    Point origin;
    Point extent, center, normal;
    FORCEINLINE Item& operator=(const Item& value)
    {
        origin = value.origin;
        extent = value.extent;
        center = value.center;
        normal = value.normal;
        return *this;
    }
};

struct Closer
{
    Point eye, forward;
    float Depth(const Item& item) const
    {
        Point d;
        const float vx = item.origin.x;
        const float vy = item.origin.y;
        const float vz = item.origin.z;
        d.x = (vx - eye.x);
        d.y = (vy - eye.y);
        d.z = (vz - eye.z);
        return d.Dot(forward);
    }
    bool operator()(const Item& a, const Item& b) const
    {
        const float depthB = Depth(b);
        return Depth(a) < depthB;
    }
};

auto g_KeepSort = &std::_Sort_unchecked<Item*, std::_Ref_fn<Closer>>;
}

// @decomp va=0x140710c80 symbol=??$_Insertion_sort_unchecked@PEAUItem@ClientDepthOrder@@U?$_Ref_fn@UCloser@ClientDepthOrder@@@std@@@std@@YAXPEAUItem@ClientDepthOrder@@0U?$_Ref_fn@UCloser@ClientDepthOrder@@@0@@Z status=cleaned name=std::_Insertion_sort_unchecked<ClientDepthOrder::Item> subsys=client_entities
// @decomp va=0x14070d8a0 symbol=??$_Sort_unchecked@PEAUItem@ClientDepthOrder@@U?$_Ref_fn@UCloser@ClientDepthOrder@@@std@@@std@@YAXPEAUItem@ClientDepthOrder@@0_JU?$_Ref_fn@UCloser@ClientDepthOrder@@@0@@Z status=cleaned name=Sort_unchecked subsys=client_entities
