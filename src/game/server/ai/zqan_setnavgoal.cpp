#include "tier0/platform.h"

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

struct Task { int id; float argument; };
struct Schedule { byte prefix[0x14]; int count; Task tasks[1]; };
struct Physics
{
    struct Methods
    {
        void* prefix[9];
        void (*Enable)(Physics*, bool);
        void* beforeWake[13];
        void (*Wake)(Physics*);
    }* methods;
};
struct Actor
{
    struct Methods
    {
        void* prefix[0xd88 / 8];
        float (*GoalYaw)(Actor*, void*);
    }* methods;
    byte beforePhysics[0x3b8 - 8];
    Physics* physics;
    byte beforeSchedule[0x5980 - 0x3c0];
    Schedule* schedule;
    byte beforeTask[8];
    int current;
    byte beforeArrival[0x5e02 - 0x5994];
    byte disableArrivalOnce;
    byte beforeOutput[0x6260 - 0x5e03];
    Output onFailedToPath;
    byte beforeInitialized[0x63e8 - 0x6288];
    Physics* initialized;
    byte beforeTether[0x6580 - 0x63f0];
    bool tethered;
};
struct Motor { void* methods; Actor* owner; byte gap[0x9c-16]; float yaw; };
struct Navigator
{
    struct Methods
    {
        void* prefix[5];
        void (*SetArrival)(Navigator*, bool, float);
    }* methods;
    Actor* owner;
    byte beforeMoving[12];
    bool moving;
    byte gap[3];
    Motor* motor;
    byte beforePath[0x40-0x28];
    void* path;
    byte beforePhysics[0xf0-0x48];
    bool restorePhysics;
};
struct Goal { byte prefix[0x20]; float arrival; unsigned flags; };
extern "C" void AI_ResetNavigation_140F11410(Navigator*);
extern "C" void Clear_140F19760(Navigator*);
extern "C" bool BuildPath_140F0DEF0(Navigator*, Goal*, unsigned);
extern "C" void Fire_140D0D140(Output*, Variant, Actor*, Actor*, float);
extern "C" void* GoalPosition_140C968F0(void*, int);
extern "C" void SetPhysics_140B5D5E0(Actor*, Physics*);

static FORCEINLINE bool IsMovementTask(Actor* actor)
{
    Schedule* schedule = actor->schedule;
    if (!schedule || actor->current < 0 || actor->current >= schedule->count)
        return false;
    Task* task = &schedule->tasks[actor->current];
    if (!task)
        return false;
    switch (task->id)
    {
        case 98: case 106: case 107: case 109: case 142:
            return true;
        default:
            return false;
    }
}
}

// @decomp va=0x140f0e280 symbol=SetNavigationGoal_140F0E280 status=cleaned name=SetNavigationGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SetNavigationGoal_140F0E280(Navigator* nav, Goal* goal, unsigned flags)
{
    Actor* actor = nav->owner;
    AI_ResetNavigation_140F11410(nav);
    nav->moving = true;
    if (nav->owner->disableArrivalOnce == 2)
        nav->owner->disableArrivalOnce = 0;
    if (flags & 1)
        Clear_140F19760(nav);
    if (IsMovementTask(nav->owner))
        flags |= 8;
    bool success = actor->tethered ? false : BuildPath_140F0DEF0(nav, goal, flags);
    if (!success)
    {
        Variant value;
        Fire_140D0D140(&actor->onFailedToPath, value, actor, actor, 0.0f);
        if (flags & 4)
            Clear_140F19760(nav);
    }
    else
    {
        if (goal->flags & 1)
        {
            Motor* motor = nav->motor;
            void* target = GoalPosition_140C968F0(nav->path, 0);
            motor->yaw = motor->owner->methods->GoalYaw(motor->owner, target);
        }
        nav->methods->SetArrival(nav, true, goal->arrival);
        if (nav->restorePhysics && !actor->physics && actor->initialized)
        {
            SetPhysics_140B5D5E0(actor, actor->initialized);
            actor->initialized->methods->Wake(actor->initialized);
            actor->initialized->methods->Enable(actor->initialized, true);
        }
    }
    if (actor->disableArrivalOnce == 1)
        actor->disableArrivalOnce = 2;
    return success;
}
