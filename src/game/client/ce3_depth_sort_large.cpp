// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

// ---------------------------------------------------------------------------
// Source Engine client entities (3 functions): std::_Make_heap_unchecked<ClientDepth::Item,Closer>, and 2 more.
// ---------------------------------------------------------------------------

namespace ClientDepth
{
struct Point
{
    float x, y, z;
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
        return (item.origin.x - eye.x) * forward.x +
               (item.origin.y - eye.y) * forward.y +
               (item.origin.z - eye.z) * forward.z;
    }
    bool operator()(const Item& a, const Item& b) const
    {
        return Depth(a) < Depth(b);
    }
};

// @decomp va=0x1407109f0 symbol=??$_Make_heap_unchecked@PEAUItem@ClientDepth@@U?$_Ref_fn@UCloser@ClientDepth@@@std@@@std@@YAXPEAUItem@ClientDepth@@0U?$_Ref_fn@UCloser@ClientDepth@@@0@@Z status=cleaned name=std::_Make_heap_unchecked<ClientDepth::Item,Closer> subsys=client_entities
// @decomp va=0x140712830 symbol=??$_Pop_heap_hole_by_index@PEAUItem@ClientDepth@@U12@U?$_Ref_fn@UCloser@ClientDepth@@@std@@@std@@YAXPEAUItem@ClientDepth@@_J1$$QEAU12@U?$_Ref_fn@UCloser@ClientDepth@@@0@@Z status=cleaned name=std::_Pop_heap_hole_by_index<ClientDepth::Item,Closer> subsys=client_entities
// @decomp va=0x140714200 symbol=??$_Push_heap_by_index@PEAUItem@ClientDepth@@U12@U?$_Ref_fn@UCloser@ClientDepth@@@std@@@std@@YAXPEAUItem@ClientDepth@@_J1$$QEAU12@U?$_Ref_fn@UCloser@ClientDepth@@@0@@Z status=cleaned name=std::_Push_heap_by_index<ClientDepth::Item,Closer> subsys=client_entities
void Sort(Item* first, Item* last, Closer compare)
{
    std::sort(first, last, compare);
}
}
