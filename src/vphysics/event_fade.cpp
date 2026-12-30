#include "mathlib/rotate_z.h"

namespace
{
struct Participant
{
    void** methods;
};
struct ParticipantList
{
    void** methods;
};
struct FrameClock
{
    byte reserved[0x10];
    float time;
};
struct Event
{
    byte reserved[0x1a8];
    int participant;
    byte pad1ac;
    bool active;
    byte pad1ae;
    bool valid;
    byte pad1b0[0x34];
    float start;
    bool extended;
};
struct Controller
{
    byte reserved[0x1881];
    bool enabled;
    byte pad1882[0x2cac - 0x1882];
    u32 flags;
};
extern "C" FrameClock* g_FrameClock_14171F448;
extern "C" ParticipantList g_Participants_1421B3FA8;
extern "C" bool g_EnableFade_1666ED404;
}

// @decomp va=0x1405b0bc0 symbol=ComputeEventFade_1405B0BC0 status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE float ComputeEventFade_1405B0BC0(Controller* controller, Event* event, int mode)
{
    const bool suppressed = (controller->flags >> 5) & 1;
    bool enabled;
    float delay, duration;
    if (mode == 0)
    {
        enabled = suppressed ? false : g_EnableFade_1666ED404 != 0;
        if (event->extended)
        {
            delay = 0.35f;
            duration = 1.0f;
        }
        else
        {
            delay = 0.1f;
            duration = 0.75f;
        }
    }
    else
    {
        enabled = suppressed ? false : g_EnableFade_1666ED404 != 0;
        duration = delay = 0.5f;
    }

    if (!enabled || !controller->enabled || !event->active || !event->valid)
        return 0.0f;
    int key = event->participant;
    using Lookup = Participant* (*)(ParticipantList*, int*);
    using Resolve = void* (*)(Participant*);
    Participant* object = reinterpret_cast<Lookup>(g_Participants_1421B3FA8.methods[3])(&g_Participants_1421B3FA8, &key);
    if (!object || !reinterpret_cast<Resolve>(object->methods[6])(object))
        return 0.0f;

    const float elapsed = g_FrameClock_14171F448->time - event->start;
    if (elapsed >= duration + delay)
        return 0.0f;
    if (delay > elapsed)
        return 1.0f;
    const float t = 1.0f - (elapsed - delay) / duration;
    const float cosine = _mm_cvtss_f32(RotationMath::FastSinCos(t * 3.14159274f));
    return (1.0f - cosine) * 0.5f;
}
