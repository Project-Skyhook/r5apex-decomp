// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <float.h>
#include <string.h>
#include <xmmintrin.h>

// --- Merged from zqan_assault.cpp ---
namespace src_m0 {
namespace
{
struct Position { float x, y, z; };
struct Frame { byte prefix[0x10]; float time; };
struct Range { byte prefix[0x68]; float distance; };
struct Squad
{
    byte prefix[0x50];
    int count;
    byte beforeTime[0xcc - 0x54];
    float time;
};
struct Actor
{
    struct Methods
    {
        void* prefix[0xcd8 / 8];
        int (*FindSlot)(Actor*, void*);
    }* methods;
    byte beforeConditions[0x5a34 - 8];
    unsigned conditions, extra, flags;
    byte beforeState[0x5a6c - 0x5a40];
    int state;
    byte beforeMovement[0x5bfc - 0x5a70];
    byte movement;
    byte beforeSquad[0x5dd0 - 0x5bfd];
    Squad* squad;
};
struct Behavior
{
    void* methods;
    Actor* owner;
    byte beforeActive[0xb2 - 16];
    bool active;
};
extern "C" Frame* g_Frame_14D4EC368;
extern "C" Range* g_AssaultRange_1423A35C8;
extern "C" bool CheckAssaultNavigationWindow(Behavior*);
extern "C" const Position& Center_140CA4600(Squad*);
extern "C" const Position& Entity_AbsOrigin(Actor*);
extern "C" void AI_ReleaseSlot_140EC8D90(Actor*, float);
extern "C" void* Target_140EE0210(Behavior*);
extern "C" bool AcquireSlot_140EDB3F0(Actor*, void*, int);
extern "C" bool Blocked_140EE12F0(Behavior*);
extern "C" bool Ready_140EE0060(Behavior*);
}

// @decomp va=0x140ee14d0 symbol=SelectAssaultSchedule_140EE14D0 status=cleaned name=SelectAssaultSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectAssaultSchedule_140EE14D0(Behavior* behavior)
{
    bool inRange = CheckAssaultNavigationWindow(behavior);
    if (inRange && (byte(behavior->owner->extra >> 28) & 1))
        return 129;
    Actor* actor = behavior->owner;
    if (byte(actor->conditions >> 22) & 1)
        return 47;
    if (byte(actor->conditions >> 23) & 1)
        return 48;
    if (byte(actor->conditions >> 4) & 1)
        return 59;
    if ((actor->flags & 1) && actor->state == 3)
        return 0;
    if ((byte(actor->extra >> 6) & 1) || behavior->active)
        return 0;

    if (inRange && (actor->movement & 16))
    {
        Squad* squad = actor->squad;
        if (squad && squad->count > 1 && g_Frame_14D4EC368->time - squad->time < 5.0f)
        {
            const Position& center = Center_140CA4600(squad);
            const float distance = g_AssaultRange_1423A35C8->distance;
            const Position& pos = Entity_AbsOrigin(actor);
            float dx = pos.x - center.x, dy = pos.y - center.y, dz = pos.z - center.z;
            if (dy * dy + dx * dx + dz * dz < distance * distance)
                return 0;
        }
    }
    AI_ReleaseSlot_140EC8D90(actor, 0.0f);
    void* target = Target_140EE0210(behavior);
    int slot = actor->methods->FindSlot(actor, target);
    if (!slot || !AcquireSlot_140EDB3F0(actor, target, slot) || Blocked_140EE12F0(behavior))
        return 0;
    if (Ready_140EE0060(behavior))
        return 128;
    return actor->state == 1 ? 127 : 126;
}
} // namespace src_m0

// --- Merged from zqan_checkgoal.cpp ---
namespace src_m1 {
namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };

struct Vector { float x, y, z; };
struct Waypoint
{
    Vector point;
    byte gap[0x20 - 12];
    unsigned flags;
    int type;
    Waypoint* next;
};
struct Path
{
    byte prefix[16];
    Waypoint* first;
    byte gap[0x58 - 0x18];
    float tolerance;
    byte beforeActivity[0x9c - 0x5c];
    int activity;
    byte beforeGoal[0xe0 - 0xa0];
    Vector goal;
    byte beforeTime[0x100 - 0xec];
    float time;
};
struct Navigator;
struct Actor
{
    struct Methods
    {
        void* prefix[0xd30 / 8];
        void (*SetActivity)(Actor*, int);
    }* methods;
    byte beforeOrigin[0x554 - 8];
    Vector origin;
    byte beforeHull[0x15f4 - 0x560];
    int hull;
    byte beforeNav[0x5c28 - 0x15f8];
    Navigator* navigator;
    byte beforeArrival[0x5e02 - 0x5c30];
    byte disableArrivalOnce;
    byte beforeOutput[0x6260 - 0x5e03];
    Output onFailedToPath;
    byte beforeCrouch[0x63fd - 0x6288];
    bool crouching;
};
struct Navigator
{
    void* methods;
    Actor* owner;
    byte gap[8];
    int mode;
    bool moving;
    byte beforePath[0x40 - 0x1d];
    Path* path;
};
struct Frame { byte prefix[16]; float time; };
struct Hull { byte prefix[16]; Vector minimum, maximum; byte pad[24]; };
extern "C" Hull g_Hulls_1427C2860[];
extern "C" Frame* g_Frame_14D4EC368;
extern "C" void Next_140F15820(Navigator*);
extern "C" int Translate_140E96610(Actor*, int, int);
extern "C" Vector* AI_LocalOrigin_140E900E0(Actor*, Vector*);
extern "C" void AI_ResetNavigation_140F11410(Navigator*);
extern "C" void ReachedGoal_140E9A050(Actor*);
extern "C" void AI_SetNavMode_140F11590(Navigator*, int);
extern "C" void Fire_140D0D140(Output*, Variant, Actor*, Actor*, float);

static FORCEINLINE float Distance(int mode, const Vector& a, const Vector& b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    if (!mode)
        return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y)));
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(z*z + (x*x + y*y))));
}
}

// @decomp va=0x140f147f0 symbol=CheckNavigationGoal_140F147F0 status=cleaned name=CheckNavigationGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckNavigationGoal_140F147F0(Navigator* nav, int* result)
{
    Waypoint* first = nav->path->first;
    byte atGoal = first ? (first->flags >> 3) & 1 : 0;
    if (!atGoal && first->next && first->type == first->next->type && !(first->flags & 0x2a))
    {
        Actor* owner = nav->owner;
        float distance = Distance(nav->mode, first->point, owner->origin);
        int hull = owner->hull;
        if (distance < g_Hulls_1427C2860[hull].maximum.x - g_Hulls_1427C2860[hull].minimum.x)
        {
            Next_140F15820(nav);
            *result = 1;
        }
    }
    Actor* actor = nav->owner;
    Path* path = actor->navigator->path;
    int activity;
    if (!path->first || (activity = path->activity) <= 0)
        activity = Translate_140E96610(actor, actor->crouching ? 74 : 2, 0);
    nav->owner->methods->SetActivity(nav->owner, activity);
    float distance;
    {
        Vector origin;
        Path* current = nav->path;
        int mode = nav->mode;
        distance = Distance(mode, current->goal, *AI_LocalOrigin_140E900E0(nav->owner, &origin));
    }
    if (distance < nav->path->tolerance + 0.1f)
    {
        AI_ResetNavigation_140F11410(nav);
        ReachedGoal_140E9A050(nav->owner);
        nav->moving = true;
        nav->owner->disableArrivalOnce = 0;
        if (nav->mode == 5)
            AI_SetNavMode_140F11590(nav, 0);
        *result = 0;
        return true;
    }
    if (nav->path->time == g_Frame_14D4EC368->time)
    {
        Variant value;
        Fire_140D0D140(&nav->owner->onFailedToPath, value, nav->owner, nav->owner, 0.0f);
    }
    return false;
}
} // namespace src_m1

// --- Merged from zqan_corner.cpp ---
namespace src_m2 {
namespace
{
struct Vector { float x,y,z; };
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte gap[0x450 - 0x234];
    Vector position;
    byte gap2[0xb30 - 0x45c];
    Entity* next;
};
struct Motor { byte pad[0x9c]; float yaw; };
struct Navigator { byte pad[0xe5]; bool forward; };
struct Actor : Entity
{
    byte gap3[0x5a94 - 0xb38];
    short slot;
    byte gap4[0x5c28 - 0x5a96];
    Navigator* navigator;
    byte gap5[0x18];
    Motor* motor;
};
extern "C" Entity** g_Slots_165C561A8;
extern "C" void UpdateOrigin_140D00790(Entity*);
extern "C" void SinCos_1403184D0(float, float*, float*);
extern "C" byte g_Base_142895798[], g_Corner_142899510[];
extern "C" Entity* Cast_14119FA5C(Entity*, int, void*, void*, int);
extern "C" Entity* Select_140D75BD0(Entity*, Vector*, Vector*, bool*);
static FORCEINLINE Vector* Origin(Entity* self)
{
    if (static_cast<byte>(self->flags >> 11) & 1)
        UpdateOrigin_140D00790(self);
    return &self->position;
}
}

// @decomp va=0x140eca240 symbol=FindPathCorner_140ECA240 status=cleaned name=FindPathCorner subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Entity* FindPathCorner_140ECA240(Actor* self)
{
    if (self->slot == -1)
        return nullptr;
    Entity* path = g_Slots_165C561A8[self->slot];
    Vector* origin = Origin(self);
    Entity* best = nullptr;
    float distance = FLT_MAX;
    for (Entity* node = path->next; node; )
    {
        Vector* position = Origin(node);
        float x = position->x - origin->x;
        float y = position->y - origin->y;
        float z = position->z - origin->z;
        float d = x*x + y*y + z*z;
        if (d < distance)
        {
            best = node;
            distance = d;
        }
        node = node->next;
        if (node == path->next)
            break;
    }
    Vector direction;
    direction.z = 0.f;
    SinCos_1403184D0(self->motor->yaw * 0.017453292f, &direction.y, &direction.x);
    bool forward = _mm_cvtsi128_si32(_mm_cvtsi32_si128(1)) != 0;
    bool result = forward;
    if (Entity* corner = Cast_14119FA5C(best, 0, g_Base_142895798, g_Corner_142899510, 0))
    {
        best = Select_140D75BD0(corner, Origin(self), &direction, &forward);
        result = forward;
    }
    self->navigator->forward = result;
    return best;
}
} // namespace src_m2

// --- Merged from zqan_movetolerance.cpp ---
namespace src_m3 {
namespace
{
struct Entity
{
    struct Methods
    {
        void* prefix[0x2a8 / 8];
        bool (*Blocked)(Entity*);
        void* gap[(0x2e8 - 0x2b0) / 8];
        bool (*CanMove)(Entity*);
    }* methods;
    unsigned handle;
};
struct Entry { Entity* ptr; unsigned serial; byte gap[36]; };
extern "C" Entry g_Entities_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[u16(value)];
        return entry.serial == (value >> 16) ? entry.ptr : nullptr;
    }
    bool hasEntity() const
    {
        if (value == ~0u)
            return false;
        Entry& e = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return e.serial == (value >> 16) && e.ptr;
    }
};
struct Move
{
    byte prefix[0x28];
    float distance;
    byte beforeFlags[0x40 - 0x2c];
    unsigned flags;
    byte beforeResult[0x58 - 0x44];
    int result;
    byte beforeEntity[0x78 - 0x5c];
    Entity* obstacle;
};
struct Probe
{
    struct Methods
    {
        void* unused;
        bool (*Check)(Probe*, Move*, float, int*);
    }* methods;
};
struct Actor
{
    byte prefix[0x3c4];
    Handle ground;
    byte beforeHull[0x15f4 - 0x3c8];
    int hull;
    byte beforeProbe[0x5960 - 0x15f8];
    Probe probe;
};
struct Path
{
    byte prefix[0x58];
    float tolerance;
    byte beforeCorner[0x6c - 0x5c];
    float corner;
};
struct Navigator
{
    void* methods;
    Actor* owner;
    byte beforePath[0x40 - 0x10];
    Path* path;
    byte beforeBlocker[0x110 - 0x48];
    Handle blocker;
};
struct Hull { byte prefix[0x10]; float minX, minY, minZ, maxX; byte gap[32]; };
extern "C" Hull g_Hulls_1427C2860[];
extern "C" byte g_Base_142895798[], g_Prop_1428958D0[];
extern "C" Entity* Cast_14119FA5C(Entity*, int, byte*, byte*, int);
extern "C" void Next_140F15820(Navigator*);

static FORCEINLINE Navigator* GetNavigator(byte* component)
{
    return reinterpret_cast<Navigator*>(component - 16);
}
}

// @decomp va=0x140f13a90 symbol=CheckMovementTolerance_140F13A90 status=cleaned name=CheckMovementTolerance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckMovementTolerance_140F13A90(byte* component, Move* move, float distance, int* result)
{
    bool atGoal = (move->flags & 1) != 0;
    bool advance = false;
    {
        float tolerance;
        if (atGoal)
            tolerance = GetNavigator(component)->path->tolerance;
        else if (!(move->flags & 4))
        {
            advance = true;
            tolerance = GetNavigator(component)->path->corner;
            if (move->distance < 48.f && move->distance - distance < tolerance)
                tolerance = move->distance + 1.f;
        }
        else
            goto blocked;
        if (distance > move->distance)
        {
            *result = 0;
            return true;
        }
        if (move->distance < tolerance && !(atGoal && move->result == -98 && move->obstacle->methods->Blocked(move->obstacle)))
        {
            move->distance = distance;
            *result = 0;
            if (advance)
                Next_140F15820(GetNavigator(component));
            else if (distance < 0.025)
                *result = move->result;
            return true;
        }
    }
blocked:
    Probe* probe = &GetNavigator(component)->owner->probe;
    if (probe->methods->Check(probe, move, distance, result))
        return true;
    if (GetNavigator(component)->blocker.hasEntity() || !move->obstacle)
        return false;
    int i = GetNavigator(component)->owner->hull;
    if (distance < g_Hulls_1427C2860[i].maxX - g_Hulls_1427C2860[i].minX && move->obstacle == GetNavigator(component)->owner->ground.get() &&
        (move->obstacle->methods->CanMove(move->obstacle) || Cast_14119FA5C(move->obstacle, 0, g_Base_142895798, g_Prop_1428958D0, 0)))
    {
        GetNavigator(component)->blocker.value = move->obstacle ? move->obstacle->handle : ~0u;
        *result = 1;
        return true;
    }
    return false;
}
} // namespace src_m3

// --- Merged from zqan_replace.cpp ---
namespace src_m4 {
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
} // namespace src_m4

// --- Merged from zqan_squad_point.cpp ---
namespace src_m5 {
namespace
{
template<class T>
static FORCEINLINE T* ReadPointer(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

struct Vector { float x, y, z; };
struct Node;
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;

    FORCEINLINE Node* At(int index)
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (!count) return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Entity
{
    struct Methods
    {
        void* slots[0x4a8/8];
        void (*GetPoint)(Entity*, Vector*);
        void* reserved[(0xb48 - 0x4b0)/8];
        float (*GetRadius)(Entity*);
    }* methods;
    byte pad8[0x230 - 8];
    unsigned flags;
    byte pad234[0x450 - 0x234];
    Vector origin;
    byte pad45c[0x15f4 - 0x45c];
    int hull;
};
struct Navigator
{
    void* methods;
    Entity* owner;
    byte pad[8];
    int mode;
    byte gap[0x38 - 0x1c];
    Network* network;
};
struct Query { void* methods; Entity* owner; };
struct Context { byte pad[0x30]; void* target; };
struct Squad
{
    byte pad[0x10];
    unsigned members[16];
    s64 count;
};
struct NPC
{
    struct Methods
    {
        void* slots[0xb48/8];
        float (*GetRadius)(NPC*);
        void* reserved[(0xe30 - 0xb50)/8];
        bool (*CheckPoint)(NPC*, const Vector*, int);
    }* methods;
    byte pad8[0x56c - 8];
    Vector offset;
    byte pad578[0x5c28 - 0x578];
    Navigator* navigator;
    void* reserved;
    Context* context;
    byte gap[0x5dd0 - 0x5c40];
    Squad* squad;
    byte pad5dd8[0x5e08 - 0x5dd8];
    Query* query;
};
struct Entry { NPC* entity; int serial; byte pad[36]; };
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Vector g_Invalid_141F06DE0;
extern "C" bool CheckLine_140EBA610(NPC*, Vector*, Vector*);
static FORCEINLINE NPC* Leader(Squad* squad)
{
    if (squad->count <= 0)
        return nullptr;
    unsigned handle = squad->members[0];
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Entities_14241F1A8[u16(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
extern "C" void Filter_140CA8820();
extern "C" bool Search_140CAA6F0(Query*, void(*)(), Vector*, float, float, int, Vector*);
extern "C" int SearchPoint_140CA9370(Query*, Vector*, Vector*, float, float, Vector*);
extern "C" int SearchNode_140CA8950(Query*, Vector*, Vector*, Vector*, float, float);
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" void GetNodePosition_140F29860(Node*, Vector*, int);
}

// @decomp va=0x140ec8590 symbol=FindSquadPoint_140EC8590 status=cleaned name=FindSquadPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FindSquadPoint_140EC8590(NPC* self, Vector* start, Entity* target, Vector* goal, float limit, Vector* result, int* node)
{
    struct Scratch { Vector candidate; float pad0; Vector point; float pad1; Vector offset; float pad2; } scratch;
    scratch.candidate.x = g_Invalid_141F06DE0.x;
    scratch.candidate.y = g_Invalid_141F06DE0.y;
    scratch.candidate.z = g_Invalid_141F06DE0.z;
    Query* query = self->query;
    Vector* origin = &target->origin;
    if (u8(target->flags >> 11) & 1)
        CalcAbsPosition_140D00790(target);
    target->methods->GetPoint(target, &scratch.point);
    if (!self->squad || Leader(self->squad) == self)
    {
        scratch.offset.x = self->offset.x + goal->x;
        scratch.offset.y = self->offset.y + goal->y;
        scratch.offset.z = self->offset.z + goal->z;
        if (CheckLine_140EBA610(self, &scratch.point, &scratch.offset) && self->methods->CheckPoint(self, goal, 0))
        {
            scratch.candidate.x = goal->x;
            scratch.candidate.y = goal->y;
            scratch.candidate.z = goal->z;
        }
    }
    float spacing = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(50.f), _mm_set_ss(self->methods->GetRadius(self) * 0.5f)));
    int count = int(limit / spacing);
    if (!Search_140CAA6F0(query, Filter_140CA8820, &scratch.point, 0.f, limit, count > 1 ? count : 1, &scratch.candidate))
    {
        if (self->context->target && ((1u << self->navigator->mode) & 0xe1))
        {
            bool found = SearchPoint_140CA9370(self->query, start, &scratch.point, 0.f, limit, result) != 0;
            *node = -1;
            return found;
        }
        int index = SearchNode_140CA8950(self->query, start, origin, &scratch.point, 0.f, limit);
        *node = index;
        if (index != -1)
        {
            Navigator* nav = ReadPointer(self->navigator);
            int hull = ReadPointer(nav)->owner->hull;
            GetNodePosition_140F29860(nav->network->At(index), &scratch.offset, hull);
            scratch.candidate.x = scratch.offset.x;
            scratch.candidate.y = scratch.offset.y;
            scratch.candidate.z = scratch.offset.z;
        }
    }
    if (g_Invalid_141F06DE0.x == scratch.candidate.x && g_Invalid_141F06DE0.y == scratch.candidate.y && g_Invalid_141F06DE0.z == scratch.candidate.z)
        return false;
    result->x = scratch.candidate.x;
    result->y = scratch.candidate.y;
    result->z = scratch.candidate.z;
    return true;
}
} // namespace src_m5

// --- Merged from zqan_squadspeed.cpp ---
namespace src_m6 {
namespace SquadMovement
{
struct Vector
{
    float x, y, z;
    void copy(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};
struct Entity;
extern void Update_140D00790(Entity*);
struct Entry { Entity* ptr; unsigned serial; byte pad[36]; };
extern Entry entries_14241F1A8[];
struct Entity
{
    struct Methods
    {
        void* prefix[0xb48 / 8];
        float (*RangeScale)(Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte beforeSquad[0x5dd0 - 0x45c];
    void* squad;

    const Vector& position()
    {
        if (static_cast<byte>(flags >> 11) & 1)
            Update_140D00790(this);
        return origin;
    }
};
extern Vector* World_140C1C060(Vector*, Entity*, const Vector&);
}
using namespace SquadMovement;

extern "C" float g_NormalizeNumerator_1415BB7F4;
extern "C" float g_MinLength_163FEA524;

namespace SquadMovement
{
// Keep the local and transformed position addresses on separate paths.
template<typename T>
static FORCEINLINE T* PositionAddress(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

struct Goal
{
    byte beforeParent[0xd8];
    unsigned parent;
    int unused;
    Vector local, world;

    const Vector& position()
    {
        unsigned handle = parent;
        if (handle == ~0u)
            return PositionAddress(this)->local;
        Entry& entry = entries_14241F1A8[static_cast<unsigned short>(handle)];
        if (entry.serial != (handle >> 16))
            return PositionAddress(this)->local;
        if (Entity* entity = entry.ptr)
        {
            Vector temp;
            world.copy(*World_140C1C060(&temp, entity, local));
            return world;
        }
        return PositionAddress(this)->local;
    }
};
struct Motor { byte prefix[0xc0]; float speedScale; };
struct Navigator
{
    void* methods;
    Entity* owner;
    byte beforeMotor[0x10];
    Motor* motor;
    byte beforeGoal[0x18];
    Goal* goal;
    byte beforeActive[0xbe - 0x48];
    bool active;
};
struct Range { byte prefix[0x68]; float value; };
extern Range* g_Range_1427C3838;
extern "C" const Vector& Center_140CA4600(void*);
}

// @decomp va=0x140f10f60 symbol=UpdateSquadSpeed_140F10F60 status=cleaned name=UpdateSquadSpeed subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateSquadSpeed_140F10F60(Navigator* nav)
{
    Entity* actor = nav->owner;
    if (!nav->active)
        return;
    void* squad = actor->squad;
    if (!squad)
        return;
    const Vector& start = actor->position();
    const Vector& center = Center_140CA4600(squad);
    float x = center.x - start.x, y = center.y - start.y, z = center.z - start.z;
    const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
    const float inverse = g_NormalizeNumerator_1415BB7F4 / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
    float dx = inverse*x;
    float dy = inverse*y;
    float dz = inverse*z;
    const float range = g_Range_1427C3838->value;
    if (nav->owner->methods->RangeScale(nav->owner) * range > length)
        nav->motor->speedScale = 1.0f;
    else
    {
        const Vector& end = nav->goal->position();
        float dot = (end.y-start.y)*dy + (end.x-start.x)*dx + (end.z-start.z)*dz;
        if (dot > 0.0f)
            nav->motor->speedScale = 1.2f;
        else
            nav->motor->speedScale = 0.8f;
    }
}
} // namespace src_m6

// --- Merged from zqnt_facing.cpp ---
namespace src_m7 {
namespace
{
struct Position { float x, y, z; };
struct Behavior
{
    byte prefix[0x4c];
    int state;
};
struct Actor
{
    byte beforeFlags[0x230];
    unsigned positionFlags;
    byte beforePosition[0x450 - 0x234];
    Position position;
    byte beforeBodyYaw[0x564 - 0x45c];
    float bodyYaw;
    byte beforeBehavior[0x5a08 - 0x568];
    Behavior* behavior;
    byte beforeProfile[0x5b40 - 0x5a10];
    int profile;
    byte beforeYaw[0x6680 - 0x5b44];
    float yaw;
    float nextTurn;
    byte beforeAssault[0x6728 - 0x6688];
    byte assault[0x64];
    float assaultYaw;
    byte beforeAssaultActive[0x67d8 - 0x6790];
    bool assaultActive;
};
struct Profile
{
    byte prefix[0x15c4];
    char turnEvent[0x50];
    float turnThreshold;
    byte suffix[0x1e10 - 0x1618];
};
struct Clock
{
    byte prefix[0x10];
    float time;
};
}
extern "C" Profile* g_aiProfiles_165E4B850;
extern "C" Clock* g_facingClock_14D4EC368;
extern "C" void UpdateEntityPosition_140D00790(Actor*);
extern "C" float DirectionInTurns_1402FE780(const __m128*);
extern "C" bool HasAssaultFacing_140EE1040(void*);
extern "C" float AngleDiff_14042FF30(float, float);
extern "C" void EmitTurnEvent_14103EAB0(Actor*, const char*);
extern "C" float ApproachAngle_14042FE50(float, float, float);

// @decomp va=0x140ec2e80 symbol=UpdateActorFacing status=cleaned name=UpdateActorFacing subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateActorFacing(Actor* actor, float elapsed, const Position* goal)
{
    if (static_cast<byte>(actor->positionFlags >> 11) & 1)
        UpdateEntityPosition_140D00790(actor);
    const float x = goal->x - actor->position.x;
    const float zero = _mm_cvtss_f32(_mm_setzero_ps());
    _ReadWriteBarrier();
    const float y = goal->y - actor->position.y;
    const float z = goal->z - actor->position.z;
    _ReadWriteBarrier();
    float yaw;
    if (x == zero && y == zero && z == zero)
        yaw = actor->bodyYaw;
    else if (y == zero && x == zero)
        yaw = zero;
    else
    {
        const __m128 direction = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
        yaw = DirectionInTurns_1402FE780(&direction) * 6.2831854820251465f * 57.2957763671875f;
        if (yaw < zero)
            yaw += 360.0f;
    }
    if (actor->behavior && actor->behavior->state == 1 && actor->assaultActive && HasAssaultFacing_140EE1040(actor->assault))
        yaw = actor->assaultYaw;
    const auto& profile = g_aiProfiles_165E4B850[actor->profile];
    const char* event = profile.turnEvent;
    if (event[0])
    {
        const float threshold = profile.turnThreshold;
        if (threshold > zero && g_facingClock_14D4EC368->time > actor->nextTurn && AngleDiff_14042FF30(yaw, actor->yaw) > threshold)
        {
            EmitTurnEvent_14103EAB0(actor, event);
            actor->nextTurn = _mm_cvtss_f32(_mm_set_ss(g_facingClock_14D4EC368->time + 0.5f));
        }
    }
    actor->yaw = ApproachAngle_14042FE50(yaw, _mm_cvtss_f32(_mm_set_ss(actor->yaw)), elapsed * 35.0f);
}
} // namespace src_m7

// --- Merged from zqnt_npctrace.cpp ---
namespace src_m8 {
namespace
{
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct DamageInfo
{
    float magnitude;
    Vector force;
    Vector position;
    Vector reportedPosition;
    u32 inflictor;
    u32 attacker;
    u32 weapon;
    u16 source;
    u8 flags;
    struct Details { int payload[4]; } details;
    float damage;
    int type;
    float baseDamage;
    int hitGroup;
    int hitBox;
    u64 extra;
    int tag;
    float scale;
    float fraction;
    bool critical;
    int data74;
    int data78;
    int data7c;
};
#pragma pack(pop)


struct Entity
{
    byte pad[8];
    unsigned handle;
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[0x30 - 12];
};
extern "C" Entry g_Entities_14241F1A8[];
__forceinline Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Entities_14241F1A8[handle & 65535];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

struct NPC
{
    byte pad[0x58];
    short index;
    byte pad2[0x4a4 - 0x5a];
    bool takeDamage;
    byte pad3[3];
    unsigned invulnerable;
    byte pad4[0xb1c - 0x4ac];
    int hitBox;
    byte pad5[0x1648 - 0xb20];
    int hitGroup;
};
struct Trace
{
    byte pad[0x32];
    short hitGroup, hitBox;
};
struct ChangeList
{
    byte pad[0x40];
    short flags[1];
};
struct Globals
{
    byte pad[0x78];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void AddMultiDamage_140C380A0(DamageInfo*, NPC*);
}

// @decomp va=0x140e87580 symbol=NPCTraceAttack_140E87580 status=cleaned name=NPCTraceAttack subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NPCTraceAttack_140E87580(NPC* npc, const DamageInfo& info, const Vector&, Trace* trace)
{
    if (npc->invulnerable > 0 || !npc->takeDamage)
        return;

    DamageInfo copy;
    copy.magnitude = info.magnitude;
    copy.force = info.force;
    copy.position = info.position;
    copy.reportedPosition = info.reportedPosition;
    copy.attacker = info.attacker;
    copy.weapon = info.weapon;
    copy.source = info.source;
    copy.flags = info.flags;
    copy.details = info.details;
    _mm_store_ss(&copy.fraction, _mm_load_ss(&info.fraction));
    copy.damage = info.damage;
    copy.type = info.type;
    copy.baseDamage = info.baseDamage;
    copy.hitGroup = info.hitGroup;
    copy.hitBox = info.hitBox;
    copy.extra = info.extra;
    copy.tag = info.tag;
    copy.scale = info.scale;
    copy.critical = info.critical;
    copy.data74 = info.data74;
    copy.data78 = info.data78;
    copy.data7c = info.data7c;

    npc->hitGroup = trace->hitGroup;
    int box = trace->hitBox;
    if (npc->hitBox != box)
    {
        if (npc->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[npc->index], 0x200);
        npc->hitBox = box;
    }
    Entity* source;
    if (Resolve(info.inflictor))
    {
        Entry& entry = g_Entities_14241F1A8[info.inflictor & 65535];
        source = entry.serial == info.inflictor >> 16 ? entry.entity : nullptr;
    }
    else
    {
        unsigned handle = info.attacker;
        if (handle != ~0u)
        {
            Entry& entry = g_Entities_14241F1A8[u16(handle)];
            source = entry.serial == handle >> 16 ? entry.entity : nullptr;
        }
        else
            source = nullptr;
    }
    copy.inflictor = source ? source->handle : ~0u;
    AddMultiDamage_140C380A0(&copy, npc);
}
} // namespace src_m8
