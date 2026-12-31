// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <string.h>
#include "tier0/platform.h"
#include <intrin.h>
#include "game/server/entity_slot_handle.h"

// --- Merged from zqan_chain.cpp ---
namespace src_m0 {
// Server AI climb node world position lookup helper.

static __forceinline __m128 FastSinCos(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(1.0f));

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}

namespace AIClimb
{
struct Vector
{
    float x, y, z;

    Vector operator+(const Vector& rhs) const { return {x + rhs.x, y + rhs.y, z + rhs.z}; }
    Vector operator-(const Vector& rhs) const { return {x - rhs.x, y - rhs.y, z - rhs.z}; }
    Vector operator*(float n) const { return {x * n, y * n, z * n}; }
    Vector cross(const Vector& v) const { return {y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x}; }
};
struct Hull
{
    byte pad[12];
    Vector minimum, maximum;
    byte tail[28];
};
extern Hull hulls_1427C2860[];
struct Node
{
    int id;
    Vector position;
    float offsets[5];
    float yaw;
    int type;
    int flags;
};
}
using namespace AIClimb;

static DECOMP_NOINLINE Vector* NodePosition(Node* self, Vector* __restrict out, int hull)
{
    if (self->type == 2)
    {
        out->x = self->position.x;
        out->y = self->position.y;
        out->z = self->position.z + self->offsets[hull];
    }
    else if (self->type == 4)
    {
        auto& bounds = hulls_1427C2860[hull];
        float radius = float((bounds.maximum.x - bounds.minimum.x) * 0.5 + 8.0);
        __m128 angles = FastSinCos(self->yaw * 0.01745329238474369f);
        float c = _mm_cvtss_f32(angles);
        float s = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(angles), 0x55)));
        Vector forward{c, s, 0};
        Vector pos;
        if (self->flags & 4)
            pos = self->position + forward * radius;
        else if (self->flags & 8)
            pos = self->position - forward.cross({0, 0, 1}) * (2 * radius) - forward * radius;
        else if (self->flags & 16)
            pos = self->position + forward.cross({0, 0, 1}) * (2 * radius) - forward * radius;
        else
            pos = self->position - forward * radius;
        out->x = pos.x;
        out->y = pos.y;
        out->z = pos.z + self->offsets[hull];
    }
    else
        *out = self->position;
    return out;
}

namespace
{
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
struct RouteNode : Node
{
    byte pad[0x94 - 0x30];
    int group;
    unsigned visits;
};
struct Network { byte pad[0x1070]; RouteNode** nodes; };
struct Navigator { byte pad[0x18]; int mode; };
struct Actor
{
    byte pad[0x15f4];
    int hull;
    byte gap[0x5c28 - 0x15f8];
    Navigator* navigator;
};
struct Finder { void* methods; Actor* actor; byte pad[0x18]; Network* network; };
extern "C" int RouteMode_140F2BE50(Finder*, bool*, RouteNode**, int, int);
extern "C" Pool g_Pool_1423A4420;
extern "C" void AddBlob_1404795B0(Pool*);

static FORCEINLINE Waypoint* Allocate(Finder* self, RouteNode* node, int index, int mode, unsigned flags)
{
    Pool& pool = g_Pool_1423A4420;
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
    Vector position;
    float yaw = node->yaw;
    Vector* point = NodePosition(node, &position, self->actor->hull);
    item->index = -1;
    _ReadWriteBarrier();
    memset(item, 0, sizeof(*item));
    item->position.x = point->x;
    item->position.y = point->y;
    item->position.z = point->z;
    item->mode = mode;
    item->yaw = yaw;
    item->routeFlags = flags;
    item->handle = index;
    item->flags = 0;
    return item;
failed:
    return nullptr;
}
}

// @decomp va=0x140f2c1a0 symbol=BuildWaypointChain_140F2C1A0 status=cleaned name=BuildWaypointChain subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Waypoint* BuildWaypointChain_140F2C1A0(Finder* self, int* route, int index)
{
    RouteNode** nodes = self->network->nodes;
    Waypoint* first = nullptr;
    unsigned flags = 0;
    while (index != -1)
    {
        unsigned current = flags | 4;
        bool special = false;
        int next = route[index];
        int mode;
        if (next != -1)
        {
            mode = RouteMode_140F2BE50(self, &special, nodes, next, index);
            if (special)
            {
                current |= 0x60;
                flags = 0x60;
            }
            else
                flags = 0;
        }
        else
            mode = self->actor->navigator->mode;
        RouteNode* node = nodes[index];
        if (node->group != -1 && route[index] != -1)
        {
            RouteNode* dest = nodes[route[index]];
            if (dest && dest->group == node->group)
            {
                unsigned visits = dest->visits + 1;
                flags |= 0x160;
                dest->visits = visits < 1024 ? visits : 1024;
            }
        }
        Waypoint* link = Allocate(self, node, index, mode, current);
        if (link->next)
            link->next->previous = nullptr;
        link->next = first;
        if (first)
        {
            if (first->previous)
                first->previous->next = nullptr;
            link->next->previous = link;
        }
        first = link;
        index = next;
    }
    return first;
}
} // namespace src_m0

// --- Merged from zqan_setdestination.cpp ---
namespace src_m1 {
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
    byte padE4;
    bool alternate;
    byte padE6;
    bool direct;
};
extern "C" Destination* Next_140F18920(Navigator*, Destination*);
static_assert(offsetof(Navigator, alternate) == 0xe5, "Navigation flag offset");

// @decomp va=0x140f18d40 symbol=Finish_140F18D40 status=cleaned name=Finish subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Finish_140F18D40(Navigator* self)
{
    const u32 current = self->current;
    self->previous = current;
    self->alternate = !self->alternate;
    const ServerHandles::SlotHandle handle{current};
    auto* target = ServerHandles::IsAssigned(current) ?
        reinterpret_cast<Destination*>(handle.GetAssigned()) : nullptr;
    Destination* next = Next_140F18920(self, target);
    self->current = next ? next->handle : -1;
}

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
} // namespace src_m1

// --- Merged from zqan_waypoint.cpp ---
namespace src_m2 {
// Server AI climb node world position lookup helper.

static __forceinline __m128 FastSinCos(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(1.0f));

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}

namespace AIClimb
{
struct Vector
{
    float x, y, z;

    Vector operator+(const Vector& rhs) const { return {x + rhs.x, y + rhs.y, z + rhs.z}; }
    Vector operator-(const Vector& rhs) const { return {x - rhs.x, y - rhs.y, z - rhs.z}; }
    Vector operator*(float n) const { return {x * n, y * n, z * n}; }
    Vector cross(const Vector& v) const { return {y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x}; }
};
struct Hull
{
    byte pad[12];
    Vector minimum, maximum;
    byte tail[28];
};
extern Hull hulls_1427C2860[];
struct Node
{
    int id;
    Vector position;
    float offsets[5];
    float yaw;
    int type;
    int flags;
};
}
using namespace AIClimb;

static DECOMP_NOINLINE Vector* NodePosition(Node* self, Vector* __restrict out, int hull)
{
    if (self->type == 2)
    {
        out->x = self->position.x;
        out->y = self->position.y;
        out->z = self->position.z + self->offsets[hull];
    }
    else if (self->type == 4)
    {
        auto& bounds = hulls_1427C2860[hull];
        float radius = float((bounds.maximum.x - bounds.minimum.x) * 0.5 + 8.0);
        __m128 angles = FastSinCos(self->yaw * 0.01745329238474369f);
        float c = _mm_cvtss_f32(angles);
        float s = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(angles), 0x55)));
        Vector forward{c, s, 0};
        Vector pos;
        if (self->flags & 4)
            pos = self->position + forward * radius;
        else if (self->flags & 8)
            pos = self->position - forward.cross({0, 0, 1}) * (2 * radius) - forward * radius;
        else if (self->flags & 16)
            pos = self->position + forward.cross({0, 0, 1}) * (2 * radius) - forward * radius;
        else
            pos = self->position - forward * radius;
        out->x = pos.x;
        out->y = pos.y;
        out->z = pos.z + self->offsets[hull];
    }
    else
        *out = self->position;
    return out;
}

namespace
{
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
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;
    FORCEINLINE Node* At(int index) const
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (!count)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Actor { byte pad[0x15f4]; int hull; };
struct Finder { void* methods; Actor* actor; byte pad[0x18]; Network* network; };
struct Filter
{
    void** methods;
    Finder* finder;
    int state;
    Vector point;
    float range;
    unsigned modes;
    bool enabled, active, special;
    Waypoint* waypoint;
};
extern "C" void* g_FilterMethods_141593258[];
extern "C" int FindNode_140F1B700(Network*, Actor*, const Vector*, bool, Filter*);
extern "C" Pool g_Pool_1423A4420;
extern "C" void AddBlob_1404795B0(Pool*);

static FORCEINLINE Waypoint* Allocate(Vector* point, int* index, int mode)
{
    Pool& pool = g_Pool_1423A4420;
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
    item->index = -1;
    memset(item, 0, sizeof(*item));
    int handle = *index;
    item->position.x = point->x;
    item->position.y = point->y;
    item->position.z = point->z;
    _ReadWriteBarrier();
    item->mode = mode;
    item->handle = handle;
    item->yaw = 0;
    item->routeFlags = 0;
    item->flags = 0;
    return item;
failed:
    return nullptr;
}
}

// @decomp va=0x140f31130 symbol=FindRouteWaypoint_140F31130 status=cleaned name=FindRouteWaypoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Waypoint* FindRouteWaypoint_140F31130(Finder* self, const Vector* goal, bool enabled, unsigned flags, float range, int* index)
{
    if (*index != -1 && enabled)
    {
        Vector point;
        NodePosition(self->network->At(*index), &point, self->actor->hull);
        int mode;
        if (flags & 1) mode = 0;
        else if (flags & 4) mode = 2;
        else if (flags & 2) mode = 1;
        else if (flags & 8) mode = 3;
        else if (flags & 16) mode = 4;
        else if (flags & 32) mode = 5;
        else if (flags & 64) mode = 5;
        else mode = -1;
        return Allocate(&point, index, mode);
    }
    Filter filter = {g_FilterMethods_141593258, self, 0, *goal, range, flags & 31, enabled, true, bool(flags & 0x2000), nullptr};
    *index = FindNode_140F1B700(self->network, self->actor, goal, true, &filter);
    return filter.waypoint;
}
} // namespace src_m2
