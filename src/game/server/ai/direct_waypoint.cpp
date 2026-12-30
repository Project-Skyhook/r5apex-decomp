// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct Waypoint
{
    FORCEINLINE void* operator new(size_t size) noexcept;
    FORCEINLINE Waypoint(const Vector* end, int mode, unsigned type, int nodeId, float offset);
    Vector position;
    float offset;
    int node, flags;
    byte pad[4];
    int handle;
    unsigned type;
    int mode;
    Waypoint* next;
    Waypoint* previous;
};
struct PoolBlock { PoolBlock* next; };
struct Pool
{
    int blockSize, capacity, growth, used, peak;
    u16 alignment, blocks;
    byte pad[8];
    PoolBlock* free;
};

extern "C" Pool g_pool_1423A4420;
extern "C" void AddBlob_1404795B0(Pool*);

FORCEINLINE void* Waypoint::operator new(size_t size) noexcept
{
    Pool& pool = g_pool_1423A4420;
    if (size > static_cast<size_t>(pool.blockSize))
        return nullptr;
    _ReadWriteBarrier();
    PoolBlock* block = pool.free;
    if (!block)
    {
        if (!pool.growth && pool.blocks > 0u)
            return nullptr;
        AddBlob_1404795B0(&pool);
        block = pool.free;
        if (!block)
            return nullptr;
    }
    ++pool.used;
    pool.peak = pool.peak <= pool.used ? pool.used : pool.peak;
    pool.free = block->next;
    return block;
}

FORCEINLINE Waypoint::Waypoint(const Vector* end, int mode, unsigned type, int nodeId, float offset)
{
    static_cast<volatile Waypoint*>(this)->handle = -1;
    std::memset(this, 0, sizeof(Waypoint));
    this->position.x = end->x;
    this->position.y = end->y;
    this->position.z = end->z;
    this->type = type;
    this->offset = offset;
    this->mode = mode;
    this->node = nodeId;
    this->flags = 0;
}

struct Node { byte pad[0x28]; int kind; };
struct Graph
{
    byte pad[0x1068];
    int count;
    Node** nodes;
};
struct Actor
{
    byte pad[0x5c40];
    void* moveProbe;
    byte tail[0x65c4 - 0x5c48];
    int mask;
};
struct Pathfinder
{
    byte pad[8];
    Actor* actor;
    byte tail[0x18];
    Graph* graph;
};
struct ProbeResult
{
    int status;
    byte pad[60];
};
extern "C" Node g_emptyNode_1427C0300;
extern "C" void TracePath_140F0A6F0(void*, int, const Vector*, const Vector*, int, void*, float, int, ProbeResult*);
}

// @decomp va=0x140f2e0e0 symbol=MakeDirectWaypoint_140F2E0E0 status=cleaned name=MakeDirectWaypoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Waypoint* MakeDirectWaypoint_140F2E0E0(Pathfinder* self, int mode, const Vector* start, const Vector* end,
                                                                void* filter, unsigned type, int nodeId, int kind, float offset)
{
    if (nodeId != -1)
    {
        Graph* graph = self->graph;
        Node* node;
        if (nodeId >= 0 && nodeId < graph->count)
            node = graph->nodes[nodeId];
        else
        {
            if (graph->count == 0)
                node = &g_emptyNode_1427C0300;
            else
                node = graph->nodes[0];
        }
        if (node->kind != kind)
            return nullptr;
    }

    ProbeResult result{};
    Actor* actor = self->actor;
    TracePath_140F0A6F0(actor->moveProbe, mode, start, end, actor->mask, filter, 100.0f, 0, &result);
    if (result.status >= 0)
        return new Waypoint(end, mode, type, nodeId, offset);
    return nullptr;
}
