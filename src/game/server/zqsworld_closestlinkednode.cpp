// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ClosestLinkedNode
{
struct Position { float x, y, z; };
struct Node
{
    int index;
    unsigned reserved;
    Position position;
    byte pad[0x38 - 0x14];
    int* links;
    byte between[16];
    int count;
};
struct Link
{
    short from, to;
    int reserved;
    unsigned char flags;
};
extern "C" Link** links_165DB18D0;
extern "C" Node** nodes_165DAD7F0;

static FORCEINLINE float Distance(const Position& origin, const Position& point)
{
    float dx = point.x - origin.x;
    float dy = point.y - origin.y;
    float dz = point.z - origin.z;
    return dy * dy + dx * dx + dz * dz;
}
}
using namespace ClosestLinkedNode;

// @decomp va=0x140ca5420 symbol=ClosestLinkedNode_140CA5420 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE Node* ClosestLinkedNode_140CA5420(const Position* position, Node* initial)
{
    Node* closest = initial;
    float best = Distance(*position, initial->position);
    long long count = initial->count;
    Link** links = links_165DB18D0;
    Node** nodes = nodes_165DAD7F0;
    for (long long i = 0; i < count; ++i)
    {
        const Link* link = links[initial->links[i]];
        if (!(link->flags & 1))
        {
            short next = initial->index == link->from ? link->to : link->from;
            Node* candidate = nodes[next];
            float distance = Distance(*position, candidate->position);
            if (best > distance)
            {
                best = distance;
                closest = candidate;
            }
        }
    }
    return closest;
}
