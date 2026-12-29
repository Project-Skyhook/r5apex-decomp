// @decomp-flags /fp:precise
#include <string.h>
#include <intrin.h>
#include "tier0/platform.h"
namespace
{
struct Vector { float x, y, z; };
struct Waypoint
{
    Vector position;
    float yaw;
    int handle;
    int flags;
    byte type;
    byte reserved[3];
    int index;
    unsigned routeFlags; int mode;
    Waypoint* next;
    Waypoint* previous;
};
static_assert(sizeof(Waypoint) == 0x38, "Waypoint size");

struct Pool
{
    int blockSize, capacity, grow, used, peak;
    u16 alignment, blobs;
    u64 reserved;
    void* free;
};
struct Path { byte pad[16]; Waypoint* first; };
struct Navigator { void* methods; void* actor; byte gap[0x30]; Path* path; };
extern "C" void Mark_140CDE780(void*, int);
extern "C" void Advance_140C96980(Path*);
extern "C" Pool g_Pool_1423A4420;
extern "C" void AddBlob_1404795B0(Pool*);

static FORCEINLINE Waypoint* Allocate(Waypoint* self, const Vector* dest)
{
    Pool& pool = g_Pool_1423A4420;
    int mode;
    Waypoint* item;
    if (size_t(_mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(pool.blockSize)))) < sizeof(Waypoint))
        goto failed;
    if (!pool.free)
    {
        if (!pool.grow && pool.blobs > 0)
            goto failed;
        AddBlob_1404795B0(&pool);
        if (!pool.free)
            goto failed;
    }
    ++pool.used;
    if (pool.peak <= pool.used)
        pool.peak = pool.used;
    item = static_cast<Waypoint*>(pool.free);
    pool.free = *reinterpret_cast<void**>(item);
    mode = self->mode;
    item->index = -1;
    memset(item, 0, sizeof(*item));
    item->position.x = dest->x;
    item->position.y = dest->y;
    item->position.z = dest->z;
    item->yaw = 0;
    item->mode = mode;
    item->routeFlags = 0;
    item->handle = -1;
    item->flags = 0;
    return item;
failed:
    return nullptr;
}

static FORCEINLINE void AdvanceUntil(Navigator* self, Waypoint* target)
{
    while (self->path->first != target)
    {
        Waypoint* current = self->path->first;
        if (current && current->handle != -1)
            Mark_140CDE780(self->actor, current->handle);
        Advance_140C96980(self->path);
    }
}
}

// @decomp va=0x140f15be0 symbol=ReplaceWaypoint_140F15BE0 status=cleaned name=ReplaceWaypoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ReplaceWaypoint_140F15BE0(Navigator* self, Waypoint* node, const Vector* pos)
{
    if (node->position.x == pos->x && node->position.y == pos->y && node->position.z == pos->z)
    {
        AdvanceUntil(self, node);
        return;
    }
    Waypoint* next = node->next;
    Waypoint* link = Allocate(node, pos);
    AdvanceUntil(self, next);
    if (link->next)
        link->next->previous = nullptr;
    link->next = next;
    if (next)
    {
        if (next->previous)
            next->previous->next = nullptr;
        link->next->previous = link;
    }
    self->path->first = link;
    while (link->next)
        link = link->next;
}
