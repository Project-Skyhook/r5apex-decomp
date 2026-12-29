// Server find nearest node.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Point { float x, y, z; };
struct Node
{
    Point origin;
    byte reserved[8];
};
struct Network
{
    byte pad[0x1048];
    Node* nodes;
    unsigned count;
};
extern Network* network_14D4ECF30;
extern void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140cb51c0 symbol=FindNearestNode_140CB51C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int FindNearestNode_140CB51C0(const Point& origin)
{
    if (!network_14D4ECF30)
    {
        Error_1408DDB70("AI Node Network not loaded. Calling this function is not valid at this time, please defer it");
        return 0;
    }

    float best = 640000.0f;
    int nearest = -1;
    for (unsigned i = 0; i < network_14D4ECF30->count; ++i)
    {
        const Point& point = network_14D4ECF30->nodes[i].origin;
        float dx = point.x - origin.x;
        float dy = point.y - origin.y;
        float dz = point.z - origin.z;
        float distance = dx * dx + dy * dy + dz * dz;
        if (distance < best)
        {
            best = distance;
            nearest = i;
        }
    }
    return nearest;
}
