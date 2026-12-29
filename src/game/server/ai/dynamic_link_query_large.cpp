// Server AI dynamic link lookup helper.
#include "tier0/platform.h"

namespace AINavLinks
{
struct Link { short start, end; };
struct Node
{
    byte pad[0x60];
    Link** links;
    byte pad2[16];
    int count;
};
struct Graph
{
    byte pad[0x1068];
    int count;
    Node** nodes;
};
struct DynamicLink { byte pad[0xb20]; int start, end; };
extern Graph* graph_14D4ECF30;


}
using namespace AINavLinks;

// @decomp va=0x140efaa20 symbol=AI_FindDynamicLink_140EFAA20 status=cleaned name=AI_FindDynamicLink subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Link* AI_FindDynamicLink_140EFAA20(DynamicLink* self)
{
    int start = self->start;
    Node* node = start >= 0 && start < graph_14D4ECF30->count ? graph_14D4ECF30->nodes[start] : nullptr;
    if (node)
    {
        for (int i = 0; i < node->count; ++i)
        {
            Link* link = node->links[i];
            if ((link->start == self->start && link->end == self->end) ||
                (link->start == self->end && link->end == self->start))
                return link;
        }
    }
    return nullptr;
}
