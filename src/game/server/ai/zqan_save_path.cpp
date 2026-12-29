// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include <string.h>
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
    void* link;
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
struct Squad
{
    byte pad[0x50];
    int count;
    byte gap[0x170-0x54];
    Waypoint* volatile route;
    int hull;
    int goal;
};
struct NPC
{
    byte pad[0x15f4];
    int hull;
    byte gap[0x5dd0-0x15f8];
    Squad* squad;
};
struct Path
{
    byte pad[16];
    Waypoint* first;
    float length;
    byte gap[0xdc-0x1c];
    byte invalid;
    byte tail[0xf8-0xdd];
    int goal;
};
struct Setting { byte pad[0x68]; float value; int enabled; };
extern "C" Setting* g_Enabled_1427C2D88;
extern "C" Setting* g_Threshold_1423A4498;
extern "C" Pool g_Pool_1423A4420;
extern "C" Vector g_InvalidVector_141F06DE0;
extern "C" void ReleaseRoute_140CBCBB0(Waypoint*);
extern "C" void AddBlob_1404795B0(Pool*);

static FORCEINLINE Waypoint* Allocate()
{
    Pool& pool = g_Pool_1423A4420;
    Waypoint* item;
    if (size_t(pool.blockSize) < sizeof(Waypoint))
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
    item->index = -1;
    memset(item, 0, sizeof(*item));
    item->position.x = g_InvalidVector_141F06DE0.x;
    item->position.y = g_InvalidVector_141F06DE0.y;
    item->position.z = g_InvalidVector_141F06DE0.z;
    item->handle = -1;
    item->flags = 0;
    item->type = 0xff;
    return item;
failed:
    return nullptr;
}
}

// @decomp va=0x140edd8f0 symbol=SaveSquadPath_140EDD8F0 status=cleaned name=SaveSquadPath subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveSquadPath_140EDD8F0(NPC* self, Path* path)
{
    if (path->invalid || !g_Enabled_1427C2D88->enabled)
        return;
    Squad* squad = self->squad;
    if (!squad || squad->hull != self->hull || squad->count == 1)
        return;
    float* length = &path->length;
    bool valid = length ? *length > g_Threshold_1423A4498->value : false;
    if (!valid)
        return;
    self->squad->goal = path->goal;
    ReleaseRoute_140CBCBB0(squad->route);
    squad->route = nullptr;
    Waypoint* tail = nullptr;
    for (Waypoint* point = path->first; point; point = point->next)
    {
        Waypoint* copy = Allocate();
        *copy = *point;
        copy->next = nullptr;
        copy->previous = tail;
        if (tail)
        {
            if (tail->next)
                tail->next->previous = nullptr;
            copy->previous->next = copy;
        }
        else
            squad->route = copy;
        tail = copy;
    }
}

