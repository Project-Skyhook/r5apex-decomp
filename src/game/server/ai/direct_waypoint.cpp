// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

#include "climb_node_position.h"

using namespace AIClimb;

extern "C"
{
static DECOMP_NOINLINE Vector* AI_GetNodePosition_140F29860(Node* self, Vector* __restrict out, int hull)
{
    return AIClimb::GetNodePosition(self, out, hull);
}
}

namespace
{
struct Waypoint
{
    FORCEINLINE void* operator new(size_t size) noexcept;
    FORCEINLINE Waypoint(const Vector* end, int mode, unsigned type, int nodeId, float offset);
    FORCEINLINE Waypoint(const Vector& end, int mode, unsigned type, int nodeId, float offset);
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
    handle = -1;
    _ReadWriteBarrier();
    std::memset(this, 0, sizeof(Waypoint));
    this->position.x = end->x;
    this->position.y = end->y;
    this->position.z = end->z;

    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(this), &address);
    auto* out = reinterpret_cast<Waypoint*>(address);

    out->offset = offset;
    out->mode = mode;
    out->type = type;
    out->node = nodeId;
    out->flags = 0;
}

FORCEINLINE Waypoint::Waypoint(const Vector& end, int mode, unsigned type, int nodeId, float offset)
{
    static_cast<volatile Waypoint*>(this)->handle = -1;
    std::memset(this, 0, sizeof(Waypoint));
    this->position.x = end.x;
    this->position.y = end.y;
    this->position.z = end.z;
    this->type = type;
    this->offset = offset;
    this->mode = mode;
    this->node = nodeId;
    this->flags = 0;
}

struct Graph
{
    byte pad[0x1068];
    int count;
    AIClimb::Node** nodes;
};
struct Actor
{
    byte pad[0x15f4];
    int hull;
    byte pad2[0x5c40 - 0x15f8];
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
extern "C" int AI_MovementFlags_140F2DB40(Actor*, const Vector&);
extern "C" Waypoint* FindLocalRoute_140F2F6A0(Pathfinder*, const Vector*, const Vector*, void*, int, int, unsigned, float);
extern "C" bool IsNavigationPositionPassable_140F0AFB0(const void*, const Vector&, int);
}

// @decomp va=0x140f2dc00 symbol=MakeNodeWaypoint_140F2DC00 status=cleaned name=MakeNodeWaypoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Waypoint* MakeNodeWaypoint_140F2DC00(Pathfinder* self, int hull, int nodeId)
{
    Graph* graph = self->graph;
    Node* node;
    if (nodeId >= 0 && nodeId < graph->count)
        node = graph->nodes[nodeId];
    else
        node = graph->count == 0 ? &g_emptyNode_1427C0300 : graph->nodes[0];

    int mode;
    switch (node->type)
    {
    case 3: mode = 2; break;
    case 4: mode = 3; break;
    default: mode = 0; break;
    }
    Vector point;
    return new Waypoint(AI_GetNodePosition_140F29860(node, &point, hull), mode, 12, nodeId, node->yaw);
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
        if (node->type != kind)
            return nullptr;
    }

    ProbeResult result{};
    Actor* actor = self->actor;
    TracePath_140F0A6F0(actor->moveProbe, mode, start, end, actor->mask, filter, 100.0f, 0, &result);
    if (result.status >= 0)
        return new Waypoint(*end, mode, type, nodeId, offset);
    return nullptr;
}

// @decomp va=0x140f2de90 symbol=BuildRouteFromNode_140F2DE90 status=cleaned name=BuildRouteFromNode subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Waypoint* BuildRouteFromNode_140F2DE90(Pathfinder* self, const Vector* end, unsigned flags, int nodeId, float tolerance)
{
    flags |= AI_MovementFlags_140F2DB40(self->actor, *end) | 0x8400;
    Graph* graph = self->graph;
    AIClimb::Node* node;
    if (nodeId >= 0 && nodeId < graph->count)
        node = graph->nodes[nodeId];
    else
        node = graph->count == 0 ? &g_emptyNode_1427C0300 : graph->nodes[0];

    Actor* actor = self->actor;
    Vector start;
    AI_GetNodePosition_140F29860(node, &start, actor->hull);
    if (start.x == end->x && start.y == end->y && start.z == end->z)
        return MakeNodeWaypoint_140F2DC00(self, actor->hull, nodeId);

    Waypoint* result = FindLocalRoute_140F2F6A0(self, &start, end, nullptr, 8, -1, flags, tolerance);
    if (!result && node->type == 4)
    {
        const float dx = end->x - start.x;
        const float dy = end->y - start.y;
        if (dy * dy + dx * dx < 1024.0f)
        {
            actor = self->actor;
            if (IsNavigationPositionPassable_140F0AFB0(actor->moveProbe, start, actor->mask & ~(1u << 25)))
                result = new Waypoint(*end, 0, 8, nodeId, 0.0f);
        }
    }
    return result;
}
