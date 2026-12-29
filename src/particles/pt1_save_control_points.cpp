// Source Engine particles: SaveControlPointPositions implementation.
#include "tier0/platform.h"

namespace
{
struct ControlPoint
{
    int position[3];
    int previousPosition[3];
    byte reserved[0x58];
};

struct ParticleCollection
{
    byte reserved[0x6c];
    float deltaTime;
    byte reserved70[0xdc];
    int count;
    ControlPoint* points;
    byte reserved158[0x90];
    int highestControlPoint;
    byte reserved1ec[0x504];
    int flags;
};

FORCEINLINE int ClampIndex(int index, int last)
{
    return (index >= last ? last : index) < 0 ? 0 : (index < last ? index : last);
}
}

// @decomp va=0x140b15570 symbol=SaveControlPointPositions_140B15570 status=cleaned name=SaveControlPointPositions subsys=particles
extern "C" DECOMP_NOINLINE void SaveControlPointPositions_140B15570(ParticleCollection* collection)
{
    for (int index = 0; index <= collection->highestControlPoint; ++index)
    {
        int last = collection->count - 1;
        const int source = ClampIndex(index, last);
        const int target = ClampIndex(index, last);
        ControlPoint* points = collection->points;
        points[target].previousPosition[0] = points[source].position[0];
        points[target].previousPosition[1] = points[source].position[1];
        points[target].previousPosition[2] = points[source].position[2];
    }
    collection->flags |= 2;
    collection->deltaTime = 0.f;
}
