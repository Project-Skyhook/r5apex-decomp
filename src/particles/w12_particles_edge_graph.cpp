// Side A particles: undirected edge graph adjacency list

#include "tier0/platform.h"

namespace ParticleEdgeGraph_W12
{
struct EdgeNode
{
    u16 v0;
    u16 v1;
    u16 next0;
    u16 next1;
};
static_assert(sizeof(EdgeNode) == 8, "EdgeNode size");

struct EdgeGraph
{
    s32 numVerts;         // +0x0000
    EdgeNode edges[1200]; // +0x0004
    u16 freeHead;         // +0x2584
    u16 pad2586;          // +0x2586
    s32 numEdges;         // +0x2588
    u16 head[1];          // +0x258c
};

static FORCEINLINE void UnlinkEdge(EdgeGraph* g, u16 vertex, u16 edgeIdx)
{
    u16* link = &g->head[vertex];
    while (*link)
    {
        EdgeNode& e = g->edges[*link];
        if (e.v0 == vertex)
        {
            if (*link == edgeIdx)
            {
                *link = e.next0;
                return;
            }
            link = &e.next0;
        }
        else
        {
            if (*link == edgeIdx)
            {
                *link = e.next1;
                return;
            }
            link = &e.next1;
        }
    }
}

static FORCEINLINE void FreeEdge(EdgeGraph* g, EdgeNode* e)
{
    e->next0 = g->freeHead;
    g->freeHead = static_cast<u16>(e - g->edges);
    g->numEdges--;
}

} // namespace ParticleEdgeGraph_W12

using namespace ParticleEdgeGraph_W12;

// @decomp va=0x140f6c130 symbol=AddEdge_140F6C130 status=cleaned name=sub_140f6c130 subsys=particles
extern "C" DECOMP_NOINLINE void AddEdge_140F6C130(EdgeGraph* g, int a, int b)
{
    int hi = (a > b) ? a : b;
    int lo = (a <= b) ? a : b;
    while (g->numVerts <= hi)
    {
        g->head[g->numVerts++] = 0;
    }

    u16* linkHi = &g->head[hi];
    while (*linkHi)
    {
        EdgeNode& e = g->edges[*linkHi];
        if (e.v0 > lo)
            break;
        if (e.v0 == lo)
            return;
        linkHi = &e.next1;
    }

    u16* linkLo = &g->head[lo];
    while (*linkLo)
    {
        EdgeNode& e = g->edges[*linkLo];
        if (e.v1 == lo)
        {
            linkLo = &e.next1;
        }
        else
        {
            if (e.v1 > hi)
                break;
            linkLo = &e.next0;
        }
    }

    u16 idx = g->freeHead;
    EdgeNode& e = g->edges[idx];
    g->freeHead = e.next0;
    g->numEdges++;
    e.v0 = static_cast<u16>(lo);
    e.v1 = static_cast<u16>(hi);
    e.next0 = *linkLo;
    e.next1 = *linkHi;
    *linkHi = idx;
    *linkLo = idx;
}

// @decomp va=0x140f6c360 symbol=RemoveVertexEdges_140F6C360 status=cleaned name=sub_140f6c360 subsys=particles
extern "C" DECOMP_NOINLINE void RemoveVertexEdges_140F6C360(EdgeGraph* g, int v)
{
    if (v >= g->numVerts)
        return;

    while (g->head[v])
    {
        u16 idx = g->head[v];
        EdgeNode& e = g->edges[idx];
        if (e.v0 == v)
        {
            g->head[v] = e.next0;
            UnlinkEdge(g, e.v1, idx);
        }
        else
        {
            g->head[v] = e.next1;
            UnlinkEdge(g, e.v0, idx);
        }
        FreeEdge(g, &e);
    }
}
