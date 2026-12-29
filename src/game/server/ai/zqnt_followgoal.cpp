// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
    void Set(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};
extern "C" Vector g_InvalidPosition_1427BE6C0;
extern "C" u64 g_DefaultOptions_141323818;
extern "C" float g_GoalTolerance_1415BC550;
struct Goal
{
    int type;
    Vector position;
    int activity, moveType, task;
    float tolerance, distance;
    int flags;
    u64 options;
};
struct Target
{
    byte pad[0x554];
    Vector position;
    byte pad2[0xb28-0x560];
    int activity;
};
struct Path
{
    byte pad[0x9c];
    int start, end;
    byte pad2[0xc];
    float tolerance;
};
struct Navigator
{
    struct Methods
    {
        void* pad[4];
        bool (*SetGoal)(Navigator*, Goal*, int);
    }* methods;
    byte pad[0x38];
    Path* path;
};
struct Actor
{
    byte pad[0x5980];
    int* schedule;
    byte pad2[12];
    int status;
    byte pad3[8];
    int failedSchedule;
    u64 failure;
    byte pad4[0x5c28 - 0x59b0];
    Navigator* nav;
    byte pad5[0x5cd8 - 0x5c30];
    unsigned flags;
    byte pad6[0x5e20 - 0x5cdc];
    byte route[0x38];
    Vector destination;
    byte pad7[0x5e88 - 0x5e64];
    Target* target;
};
struct Follow
{
    void* methods;
    Actor* actor;
    byte pad[0x48];
    Vector destination;
    byte pad2[0x128 - 0x64];
    int mode;
};
extern "C" bool CanReachTarget_140EE7F80(Follow*, Vector*, Target*);
extern "C" void StopFollowing_140EE2A90(Follow*, bool);
extern "C" void ClearRoute_140F0C730(void*);
extern "C" void UpdateDestination_140EE28F0(Follow*);
extern "C" bool NavigateTo_140F0F550(Navigator*, Vector*);

static FORCEINLINE void Fail(Follow* self)
{
    StopFollowing_140EE2A90(self, true);
    Actor* actor = self->actor;
    ClearRoute_140F0C730(actor->route);
    int id = actor->schedule ? *actor->schedule : 0;
    actor->flags &= ~0x2000u;
    actor->failedSchedule = id;
    actor->failure = 12;
    actor->status = 4;
}
}

// @decomp va=0x140ee7bf0 symbol=SetFollowGoal_140EE7BF0 status=cleaned name=SetFollowGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SetFollowGoal_140EE7BF0(Follow* self)
{
    Target* target = self->actor->target;
    if (target && CanReachTarget_140EE7F80(self, &target->position, target))
    {
        Actor* actor = self->actor;
        actor->destination.Set(target->position);
        Goal goal;
        goal.position.Set(g_InvalidPosition_1427BE6C0);
        goal.activity = -1;
        goal.moveType = -1;
        goal.task = -1;
        goal.tolerance = goal.distance = -1.0f;
        goal.type = 6;
        goal.flags = 0;
        goal.options = g_DefaultOptions_141323818;
        goal.position.Set(actor->destination);
        goal.tolerance = g_GoalTolerance_1415BC550;
        goal.activity = target->activity;
        goal.moveType = 20;
        goal.flags = 4;
        Navigator* nav = self->actor->nav;
        if (nav->methods->SetGoal(nav, &goal, 24))
            return true;
        Fail(self);
        return false;
    }
    Path* path = self->actor->nav->path;
    path->start = path->end = -1;
    if (self->mode == 1)
        UpdateDestination_140EE28F0(self);
    Navigator* nav = self->actor->nav;
    float tolerance = nav->path->tolerance;
    if (!NavigateTo_140F0F550(nav, &self->destination))
    {
        Fail(self);
        return false;
    }
    if (tolerance >= 0.0f)
        self->actor->nav->path->tolerance = tolerance;
    return true;
}
