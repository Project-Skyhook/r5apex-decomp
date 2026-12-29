// Undirected edge graph adjacency list and symmetric dispatch table initializer.

#include "tier0/platform.h"
#include <string.h>

// --- particles_edge_graph ---
namespace detail_particles_edge_graph
{
// undirected edge graph adjacency list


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
} // namespace detail_particles_edge_graph

// --- part2_dispatch_init ---
namespace detail_part2_dispatch_init
{
// 11x11 symmetric dispatch table initializer


namespace ParticleDispatchInit_W13
{
struct DispatchEntry
{
    void* fn;
    u16 flipped;
    u16 kind;
    u32 pad;
};
static_assert(sizeof(DispatchEntry) == 16, "DispatchEntry size");

extern "C" s32 g_DispatchInitFlag_14D4ED1CC;
extern "C" DispatchEntry g_DispatchTable_169587690[11][11];

extern "C" void Fn_140A81BD0();
extern "C" void Fn_140A81C00();
extern "C" void Fn_140A82050();
extern "C" void Fn_140A82150();
extern "C" void Fn_140A82220();
extern "C" void Fn_140A82AC0();
extern "C" void Fn_140A82BC0();
extern "C" void Fn_140A837A0();
extern "C" void Fn_140A83C80();
extern "C" void Fn_140A92580();
extern "C" void Fn_140A97460();
extern "C" void Fn_140A921A0();
extern "C" void Fn_140A9A680();
extern "C" void Fn_140A92F80();
extern "C" void Fn_140F679D0();
extern "C" void Fn_140F67B00();
extern "C" void Fn_140A907C0();
extern "C" void Fn_140F67CE0();
extern "C" void Fn_140F67F10();
extern "C" void Fn_140F68130();

static FORCEINLINE void Register(int a, int b, void* fn, u16 kind)
{
    if (!g_DispatchTable_169587690[a][b].fn)
    {
        g_DispatchTable_169587690[a][b].fn = fn;
        g_DispatchTable_169587690[a][b].flipped = 0;
        g_DispatchTable_169587690[a][b].kind = kind;
    }
    if (a != b && !g_DispatchTable_169587690[b][a].fn)
    {
        g_DispatchTable_169587690[b][a].fn = fn;
        g_DispatchTable_169587690[b][a].flipped = 1;
        g_DispatchTable_169587690[b][a].kind = kind;
    }
}

} // namespace ParticleDispatchInit_W13

using namespace ParticleDispatchInit_W13;

// @decomp va=0x140f5b780 symbol=InitDispatchTable_140F5B780 status=cleaned name=sub_140f5b780 subsys=particles
extern "C" DECOMP_NOINLINE void InitDispatchTable_140F5B780()
{
    if (g_DispatchInitFlag_14D4ED1CC)
        return;

    g_DispatchInitFlag_14D4ED1CC = 1;
    memset(g_DispatchTable_169587690, 0, sizeof(g_DispatchTable_169587690));

    g_DispatchTable_169587690[0][0].fn = reinterpret_cast<void*>(&Fn_140A81BD0);
    g_DispatchTable_169587690[0][0].flipped = 0;
    g_DispatchTable_169587690[0][0].kind = 1;

    Register(0, 1, reinterpret_cast<void*>(&Fn_140A81C00), 1);
    Register(0, 5, reinterpret_cast<void*>(&Fn_140A82050), 1);
    Register(1, 1, reinterpret_cast<void*>(&Fn_140A82150), 5);
    Register(1, 5, reinterpret_cast<void*>(&Fn_140A82220), 3);
    Register(2, 0, reinterpret_cast<void*>(&Fn_140A82AC0), 1);
    Register(2, 1, reinterpret_cast<void*>(&Fn_140A82BC0), 2);
    Register(2, 2, reinterpret_cast<void*>(&Fn_140A837A0), 2);
    Register(2, 5, reinterpret_cast<void*>(&Fn_140A83C80), 2);
    Register(3, 5, reinterpret_cast<void*>(&Fn_140A92580), 3);
    Register(3, 1, reinterpret_cast<void*>(&Fn_140A97460), 9);
    Register(3, 0, reinterpret_cast<void*>(&Fn_140A921A0), 1);
    Register(3, 3, reinterpret_cast<void*>(&Fn_140A9A680), 5);
    Register(3, 2, reinterpret_cast<void*>(&Fn_140A92F80), 2);
    Register(4, 5, reinterpret_cast<void*>(&Fn_140F679D0), 5);
    Register(4, 1, reinterpret_cast<void*>(&Fn_140F67B00), 5);
    Register(4, 0, reinterpret_cast<void*>(&Fn_140A907C0), 1);
    Register(4, 3, reinterpret_cast<void*>(&Fn_140F67CE0), 5);
    Register(4, 2, reinterpret_cast<void*>(&Fn_140F67F10), 2);
    Register(4, 4, reinterpret_cast<void*>(&Fn_140F68130), 5);
}
} // namespace detail_part2_dispatch_init

