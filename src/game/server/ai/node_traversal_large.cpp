// Server AI reachable navigation node marking helper.
#include "tier0/platform.h"

namespace AINodeMark
{
struct Network;
struct Link
{
    short from, to;
    byte mask;
    byte pad[5];
    byte flags;
};
struct Node
{
    int id;
    byte pad[0x28];
    u32 flags;
    byte pad2[0x30];
    Link** links;
    byte pad3[16];
    int count;
};
}
using namespace AINodeMark;

// @decomp va=0x140f22320 symbol=AI_MarkReachableNodes_140F22320 status=cleaned name=AI_MarkReachableNodes subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_MarkReachableNodes_140F22320(Network* self, Node** nodes, Node* node)
{
    constexpr u32 visited = 0x4000000;
    node->flags |= visited;
    for (int i = 0; i < node->count; ++i)
    {
        auto link = node->links[i];
        if ((link->flags & 1) || !(link->mask & 0xbf))
            continue;
        short index = node->id == link->from ? link->to : link->from;
        auto next = nodes[index];
        if (!(next->flags & visited))
            AI_MarkReachableNodes_140F22320(self, nodes, next);
    }
}
