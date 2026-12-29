// @decomp-ltcg
// @decomp-flags /fp:precise /d2SSAOptimizer-
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <cfloat>

namespace
{
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
extern "C" float g_MinLength_163FEA524;
}

static DECOMP_NOINLINE float DirectionBetweenPoints_140F055F0(unsigned flags, const Vector* start, const Vector* end, Vector* output)
{
    if (flags & ~4u)
    {
        float x = end->x - start->x;
        output->x = x;
        float y = end->y - start->y;
        output->y = y;
        float z = end->z - start->z;
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
        float inverse = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
        output->x = x * inverse;
        output->y = y * inverse;
        output->z = z * inverse;
        return length;
    }

    float x = end->x - start->x;
    output->x = x;
    float y = end->y - start->y;
    output->z = 0.0f;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x)));
    float inverse = 1.0f / (length + FLT_MIN);
    output->x = x * inverse;
    output->y = y * inverse;
    return length;
}
namespace
{
struct EntityEntry
{
    void* entity;
    unsigned serial;
    byte reserved[36];
};
extern "C" EntityEntry g_EntityList_14241F1A8[];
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
    byte beforeActivity[0x5c - 0x18];
    int activity, sequence, overrideSequence;
    unsigned target;
    byte tail[0xf8 - 0x6c];
    int goal;
};
struct Navigator;
struct Task { int id; float argument; };
struct Schedule { byte prefix[0x14]; int count; Task tasks[1]; };
struct Actor
{
    byte prefix[0x230];
    unsigned flags;
    byte beforePosition[0x450 - 0x234];
    Vector position;
    byte beforeSchedule[0x5980 - 0x45c];
    Schedule* schedule;
    byte beforeTask[8];
    int current;
    byte beforeModifiers[0x5ad0 - 0x5994];
    byte modifiers[0x48];
    int count;
    byte beforeTarget[0x5b94 - 0x5b1c];
    unsigned target;
    byte tail[0x5c28 - 0x5b98];
    Navigator* navigator;
};
struct Motor { byte prefix[0x98]; float interval; };
struct Navigator
{
    void* methods;
    Actor* actor;
    byte pad[8];
    unsigned mode;
    int unused;
    Motor* motor;
    byte gap[0x40 - 0x28];
    Path* path;
};
}

static DECOMP_NOINLINE void* GetNavigationTarget_140F0DE90(const Navigator* navigator)
{
    const Path* path = navigator->path;
    unsigned target;
    if (path->goal == 2)
    {
        Actor* actor = navigator->actor;
        if (actor->navigator->path->goal != 2)
            return nullptr;
        target = actor->target;
    }
    else
        target = path->target;

    if (target != ~0u)
    {
        const EntityEntry& entry = g_EntityList_14241F1A8[static_cast<unsigned short>(target)];
        if (entry.serial == (target >> 16))
            return entry.entity;
    }
    return nullptr;
}


namespace
{
struct Move
{
    Vector point, direction, facing;
    float speed, distance, step;
    unsigned mode;
    void* target;
    unsigned flags;
    Path* path;
};
extern "C" void Update_140D00790(Actor*);
extern "C" int Translate_140E96610(Actor*, int, int);
extern "C" int SelectSequence_140B4C6F0(Actor*, int, byte*, int);
extern "C" int DefaultSequence_140ED6560(Actor*);
extern "C" float Speed_140F054F0(Motor*, int);
static FORCEINLINE int Lookup(Actor* actor, int activity)
{
    int translated = Translate_140E96610(actor, activity, 0);
    return SelectSequence_140B4C6F0(actor, translated, actor->modifiers, actor->count);
}
}

// @decomp va=0x140f13870 symbol=PrepareMovement_140F13870 status=cleaned name=PrepareMovement subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void PrepareMovement_140F13870(Navigator* nav, Move* move)
{
    move->mode = nav->mode;
    move->point = nav->path->first->point;
    Actor* actor = nav->actor;
    if (byte(actor->flags >> 11) & 1)
        Update_140D00790(actor);
    move->distance = DirectionBetweenPoints_140F055F0(nav->mode, &actor->position, &move->point, &move->direction);
    move->facing = move->direction;
    Path* path = nav->path;
    int sequence = path->overrideSequence;
    if (sequence == -1)
    {
        sequence = path->sequence;
        if (sequence == -1)
        {
            int activity = path->activity;
            sequence = Lookup(nav->actor, activity);
            if (sequence == -1)
            {
                Actor* owner = nav->actor;
                sequence = activity == 43 ? DefaultSequence_140ED6560(owner) : Lookup(owner, 11);
            }
            if (sequence != -1)
            {
                Path* current = nav->path;
                int overrideSequence = (*reinterpret_cast<int*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&current->overrideSequence)))));
                current->sequence = overrideSequence != -1 ? overrideSequence : sequence;
            }
        }
    }
    move->speed = Speed_140F054F0(nav->motor, sequence);
    move->step = move->speed * nav->motor->interval;
    move->target = GetNavigationTarget_140F0DE90(nav);
    move->path = nav->path;
    if (move->step > move->distance)
        move->step = move->distance;
    Waypoint* first = nav->path->first;
    byte atGoal = first ? (first->flags >> 3) & 1 : 0;
    if (atGoal)
        move->flags |= 1;
    else
    {
        if (first->next && first->next->type != first->type)
            move->flags |= 4;
        if (first->flags & 1)
            move->flags |= 32;
    }
    actor = nav->actor;
    Schedule* schedule = actor->schedule;
    if (schedule && actor->current >= 0 && actor->current < schedule->count)
    {
        Task* task = &schedule->tasks[actor->current];
        if (task && task->id == 101)
            move->flags |= 24;
    }
}
