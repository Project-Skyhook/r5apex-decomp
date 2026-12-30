#include "tier0/platform.h"
#include <stddef.h>

namespace
{
struct Graph
{
    byte pad[0xdec];
    u32 done[1023];
    u32 pending[1023];
    u32 doneCount;
    u32 pendingCount;
    u32 reserved;
    u16 edges[0x8000];
    u16 counts[1024];
    u32 offsets[1023];
    u16 references[0xffc];
    int state[1024];
};
static_assert(offsetof(Graph, state) == 0x165e4, "Graph state layout");
extern "C" Graph g_Graph_164C7C9C0;
extern "C" int g_Suspended_1655B47B8;
}

// @decomp va=0x140916230 symbol=ReleaseGraphNode_140916230 status=cleaned name=ReleaseGraphNode subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleaseGraphNode_140916230(u32 node, const int* values)
{
    Graph& graph = g_Graph_164C7C9C0;
    if (values[node] != -1)
    {
        graph.done[graph.doneCount] = node;
        ++graph.doneCount;
    }
    const u16& count = graph.counts[node];
    u16* edges = graph.edges + graph.offsets[node];
    for (unsigned i = 0; i < count; ++i)
    {
        --graph.references[edges[i]];
        if (graph.references[edges[i]] != 0)
            continue;
        int state = graph.state[edges[i]];
        if (state == -2)
            graph.state[edges[i]] = -3;
        else if (state == -1)
        {
            graph.state[edges[i]] = -4;
            ReleaseGraphNode_140916230(edges[i], values);
        }
        else if (unsigned(state) <= unsigned(-5) && !g_Suspended_1655B47B8)
        {
            graph.pending[graph.pendingCount] = edges[i];
            ++graph.pendingCount;
        }
    }
}
