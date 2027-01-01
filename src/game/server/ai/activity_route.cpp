// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>
namespace
{
struct ActivityActor
{
    void** methods;
    byte reserved[0x5ad0 - sizeof(void**)];
    byte modifiers[0x48];
    int modifierCount;

    float MoveDistance()
    {
        using Method = float (*)(ActivityActor*);
        return reinterpret_cast<Method>(methods[0xb48 / sizeof(void*)])(this);
    }
};
struct ActivityContext
{
    byte reserved[8];
    ActivityActor* actor;
};
struct ActivityRoute
{
    unsigned activity;
    int sequence;
    float initialDistance, remainingDistance, requiredDistance;
};

extern "C" int SelectWeightedSequence_140B4C6F0(ActivityActor*, unsigned, const byte*, int);
extern "C" float FindSequenceEventCycle_140CC5A90(ActivityActor*, int, int, float);
extern "C" Vector* GetSequenceMovement_140CC7F40(ActivityActor*, Vector*, int, float, float);
}

// @decomp va=0x140c966a0 symbol=BuildActivityRoute_140C966A0 status=cleaned subsys=server_and_world
extern "C" bool BuildActivityRoute_140C966A0(ActivityRoute* route, ActivityContext* context, unsigned activity)
{
    ActivityActor* actor = context->actor;
    const int sequence = SelectWeightedSequence_140B4C6F0(actor, activity, actor->modifiers, actor->modifierCount);
    if (sequence == -1)
        return false;
    route->activity = activity;
    route->sequence = sequence;
    const float move = actor->MoveDistance();
    route->requiredDistance = move * 0.5f;

    const float cycle = FindSequenceEventCycle_140CC5A90(actor, sequence, 24, 0.0f);
    Vector delta;
    if (cycle > 0.0f)
    {
        GetSequenceMovement_140CC7F40(actor, &delta, sequence, 0.0f, cycle);
        route->initialDistance = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(delta.x), _mm_setzero_ps()));
    }
    else
    {
        struct { float initial; } step;
        step.initial = move * 0.25f;
        route->initialDistance = step.initial;
        route->requiredDistance = step.initial + route->requiredDistance;
    }
    GetSequenceMovement_140CC7F40(actor, &delta, sequence, cycle, 1.0f);
    const float distanceSquared = _mm_cvtss_f32(_mm_load_ss(&delta.x)) * _mm_cvtss_f32(_mm_load_ss(&delta.x)) + delta.y * delta.y;
    route->remainingDistance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(distanceSquared)));
    return true;
}
