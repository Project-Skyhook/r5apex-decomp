// @decomp-ltcg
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
    unsigned routeFlags;
    int mode;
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
struct Destination
{
    struct Methods
    {
        void* pad[0xb48/8];
        float (*Radius)(Destination*);
        void* gap[(0xe80-0xb50)/8];
        void (*Adjust)(Destination*, Destination*, Vector*);
    }* methods;
    int handle;
    byte gap[0x484 - 12];
    float speed;
    byte pad488[0x554 - 0x488];
    Vector position;
};
struct Path
{
    byte pad[0x10];
    Waypoint* first;
    byte gap[0x58 - 0x18];
    float tolerance;
    byte gap5c[0x9c - 0x5c];
    int handles[4], mode;
    float range;
    int flags;
    Vector target;
    int code;
    bool pending;
    byte gapc9[3];
    int index;
    byte padD0[16];
    Vector goal;
};
struct Navigator
{
    void* methods;
    Destination* actor;
    byte pad[8];
    int mode;
    byte gap[0x40 - 0x1c];
    Path* path;
    byte pad48[0xdc - 0x48];
    int previous, current;
    byte padE4[3];
    bool direct;
};
extern "C" Destination* Next_140F18920(Navigator*, Destination*);
extern "C" void Finish_140F18D40(Navigator*);
extern "C" Pool g_Pool_1423A4420;
extern "C" void AddBlob_1404795B0(Pool*);

static FORCEINLINE Waypoint* Allocate(Navigator* self, Destination* dest)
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
    item->position.x = dest->position.x;
    item->position.y = dest->position.y;
    item->position.z = dest->position.z;
    item->yaw = 0;
    item->mode = mode;
    item->routeFlags = 10;
    item->handle = -1;
    item->flags = 0;
    return item;
failed:
    return nullptr;
}

extern "C" void InstallDestination_140F19140(Navigator*, Destination*);
extern "C" bool Route_140F181A0(Navigator*, int);
static DECOMP_NOINLINE void Link_140C96560(Waypoint* last, Waypoint* item)
{
    if (last->next)
        last->next->previous = nullptr;
    last->next = item;
    if (item)
    {
        if (item->previous)
            item->previous->next = nullptr;
        last->next->previous = last;
    }
}

static DECOMP_NOINLINE void SetGoal_140C96870(Path* path, Waypoint* item, bool reset)
{
    path->goal.x = item->position.x;
    path->goal.y = item->position.y;
    path->goal.z = item->position.z;
    if (reset)
    {
        memset(path->handles, -1, sizeof(path->handles));
        path->mode = 0;
        path->range = -1.f;
        path->flags = 0;
        volatile union { unsigned bits; float value; } invalid;
        invalid.bits = 0x7fc00000;
        path->target.x = path->target.y = path->target.z = invalid.value;
        path->code = 0;
        path->pending = false;
    }
}
}

// @decomp va=0x140f18dc0 symbol=SetDestination_140F18DC0 status=cleaned name=SetDestination subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SetDestination_140F18DC0(Navigator* self, Destination* dest)
{
    if (!dest)
        return false;

    bool result;
    if (self->direct)
    {
        InstallDestination_140F19140(self, dest);
        result = true;
    }
    else
    {
        Vector pos = dest->position;
        self->actor->methods->Adjust(self->actor, dest, &pos);
        Destination* next = Next_140F18920(self, dest);
        volatile union { unsigned bits; float value; } invalid;
        invalid.bits = 0x7fc00000;
        Path* path = self->path;
        path->goal.x = pos.x;
        path->goal.y = pos.y;
        path->goal.z = pos.z;
        memset(path->handles, -1, sizeof(path->handles));
        path->mode = 0;
        path->range = -1.f;
        float nan = invalid.value;
        *reinterpret_cast<volatile int*>(&path->flags) = 0;
        path->target.x = path->target.y = path->target.z = nan;
        path->code = 0;
        path->pending = false;
        float tolerance = self->path->tolerance;
        float radius = self->actor->methods->Radius(self->actor) * 2.f;
        if (radius > tolerance)
            self->path->tolerance = tolerance = radius;
        result = Route_140F181A0(self, 0);
        if (result)
        {
            if (dest->speed != 0.f)
                self->actor->speed = dest->speed;
            Waypoint* last = self->path->first;
            if (!last)
                last = nullptr;
            else
                while (last->next)
                    last = last->next;
            last->routeFlags |= 2;
            last->index = dest->handle;
            self->current = dest->handle;
            if (next)
            {
                last->routeFlags &= ~8u;
                Waypoint* item = Allocate(self, next);
                Vector goal = item->position;
                self->actor->methods->Adjust(self->actor, next, &goal);
                item->position.x = goal.x;
                item->position.y = goal.y;
                item->position.z = goal.z;
                item->index = next->handle;
                Link_140C96560(last, item);
                self->path->tolerance = tolerance;
                // Keep the reset argument explicit across the call.
                SetGoal_140C96870(self->path, item, _mm_cvtsi128_si32(_mm_cvtsi32_si128(1)) != 0);
                self->previous = dest->handle;
                self->current = next->handle;
                _ReadWriteBarrier();
            }
            else
                Finish_140F18D40(self);
        }
    }
    return result;
}
