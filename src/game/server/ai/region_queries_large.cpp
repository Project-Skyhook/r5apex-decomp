// Server AI region containment and node connectivity queries.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace AIRegion
{
struct Vector { float x, y, z; };
struct Region
{
    Vector center;
    float radiusSq, heightSq;
    bool cylinder;
};
struct Regions { Region* entries; byte reserved[16]; int count; };
struct Node { byte pad[0x30]; int zones[5]; };
struct Matrix { byte pad[8]; u32* words; u64 capacity; };
struct Network
{
    byte base[16];
    Matrix matrix[5];
    int widths[5];
    byte reserved[0x1070 - 0x9c];
    Node** nodes;
};
}
using namespace AIRegion;

// @decomp va=0x140efb760 symbol=AI_InsideRegion_140EFB760 status=cleaned name=AI_InsideRegion subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_InsideRegion_140EFB760(void*, const Regions& regions, const Vector& point)
{
    for (int i = 0; i < regions.count; ++i)
    {
        auto& region = regions.entries[i];
        if (region.cylinder)
        {
            float z = region.center.z - point.z;
            if (z * z < region.heightSq)
            {
                float y = region.center.y - point.y;
                float x = region.center.x - point.x;
                if (x * x + y * y < region.radiusSq)
                    return true;
            }
        }
        else
        {
            float x = point.x - region.center.x;
            float y = point.y - region.center.y;
            float z = point.z - region.center.z;
            if (x * x + y * y + z * z < region.radiusSq)
                return true;
        }
    }
    return false;
}

// @decomp va=0x140f1d400 symbol=AI_NodesConnected_140F1D400 status=cleaned name=AI_NodesConnected subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_NodesConnected_140F1D400(Network* self, int first, int second, int hull)
{
    if (first == second)
        return true;
    int a = self->nodes[first]->zones[hull];
    int b = self->nodes[second]->zones[hull];
    if (a == 1 || b == 1 || a == 2 || b == 2)
        return false;
    if (a == 3 || b == 3)
        return true;
    int index = (a - 4) * self->widths[hull] + b;
    return (self->matrix[hull].words[(index - 4) >> 5] & (1u << ((index - 4) & 31))) != 0;
}
