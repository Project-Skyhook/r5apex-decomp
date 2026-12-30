#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
extern "C" byte g_FollowBehaviorTable_141596F08[];
extern "C" byte g_FollowBehaviorSecondary_141599368[];
extern "C" float g_vecOrigin_167215060[3];

struct Timer
{
    float deadline, minimum, maximum;
    FORCEINLINE void Reset(float low, float high)
    {
        minimum = low;
        maximum = high;
        deadline = -1.0f;
    }
};
struct Target
{
    float position[3];
    float scale;
    int sequence;
    bool active;

    FORCEINLINE void Init()
    {
        position[0] = g_vecOrigin_167215060[0];
        position[1] = g_vecOrigin_167215060[1];
        position[2] = g_vecOrigin_167215060[2];
        scale = 1.0f;
        sequence = 0;
        active = false;
    }
};
struct FollowBehavior
{
    void* table;
    void* owner;
    void* secondary;
    void* task;
    void* schedule;
    void* context;
    int status;
    byte gap[12];
    void* leader;
    bool following;
    int mode;
    int handle;
    byte parameters[40];
    byte pad[8];
    Target target;
    byte flags[3];
    byte reserved[13];
    int entity;
    Target lastTarget;
    int state;
    float timeout;
    bool waiting;
    float waitMin, waitMax, waitUntil;
    byte unused[4];
    Timer retry;
    float lastUpdate, duration;
    float offset[2];
    Timer refresh, move;
    float bounds[4];
    float distance, tolerance, limit, range;
};
static_assert(sizeof(FollowBehavior) == 0x138, "Follow behavior layout");
}

// @decomp va=0x140ee1c50 symbol=InitFollowBehavior_140EE1C50 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE FollowBehavior* InitFollowBehavior_140EE1C50(FollowBehavior* self)
{
    volatile FollowBehavior* base = self;
    base->owner = nullptr;
    base->task = nullptr;
    base->schedule = nullptr;
    base->context = nullptr;
    base->status = 0;
    base->table = g_FollowBehaviorTable_141596F08;
    base->secondary = g_FollowBehaviorSecondary_141599368;
    base->mode = 0;
    base->leader = nullptr;
    base->following = false;
    base->handle = -1;
    self->target.Init();
    self->lastTarget.Init();
    self->timeout = -1.0f;
    self->waiting = false;
    self->waitMin = self->waitMax = 0.0f;
    self->waitUntil = -1.0f;
    self->retry.Reset(0.0f, 0.0f);
    self->lastUpdate = -1.0f;
    self->refresh.Reset(0.0f, 0.0f);
    self->move.Reset(0.0f, 0.0f);
    self->distance = 0.0f;
    self->tolerance = 32.0f;
    self->limit = 100.0f;
    self->range = 100.0f;

    std::memset(self->parameters, 0, sizeof(self->parameters));
    _WriteBarrier();
    self->waitMin = 4.0f;
    self->waitMax = 5.0f;
    self->bounds[0] = self->bounds[1] = 0.0f;
    self->bounds[2] = self->bounds[3] = 0.0f;
    self->retry.Reset(0.5f, 1.5f);
    self->duration = 1.0f;
    self->lastUpdate = -1.0f;
    std::memset(self->flags, 0, sizeof(self->flags));
    self->offset[0] = self->offset[1] = 0.0f;
    self->refresh.Reset(2.0f, 4.0f);
    self->move.Reset(3.0f, 12.0f);
    self->state = 0;
    self->mode = 2;
    self->entity = -1;
    return self;
}
