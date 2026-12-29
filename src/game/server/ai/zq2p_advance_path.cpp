// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Vector { float x, y, z; };
struct Actor { byte prefix[0x554]; Vector position; };
struct Waypoint
{
    Vector point;
    byte beforeFlags[0x20 - 12];
    unsigned flags;
    int type;
    Waypoint* next;
};
struct Path { byte prefix[16]; Waypoint* first; };
struct Navigator
{
    void* methods;
    Actor* owner;
    byte beforeProbe[0x28 - 16];
    void* probe;
    byte beforePath[0x40 - 0x30];
    Path* path;
    byte beforeTime[0xc0 - 0x48];
    float nextCheck;
};
struct Options
{
    unsigned mask;
    float distance, tolerance;
    byte beforePolicy[8];
    int policy;
    void* target;
    bool simplify;
};
struct Trace
{
    int status;
    Vector end;
    byte reserved[16];
    void* blocker;
    byte padding[4];
    float remaining;
    byte tail[16];
};
struct Frame { byte prefix[16]; float time; };
extern "C" const volatile float g_TraceDistance_1415BC068;
extern "C" Frame* g_Frame_14D4EC368;
extern "C" bool Simplify_140F162C0(Navigator*, float);
extern "C" void Probe_140F0A6F0(void*, int, const Vector&, const Vector&, unsigned, void*, float, int, Trace*);
extern "C" void Blocked_140F0EC70(Navigator*, float, Trace*);
extern "C" void Next_140F15820(Navigator*);
}

// @decomp va=0x140f16c40 symbol=TryAdvancePath_140F16C40 status=cleaned name=TryAdvancePath subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool TryAdvancePath_140F16C40(Navigator* nav, Options* options)
{
    if (!nav->path->first || nav->nextCheck > g_Frame_14D4EC368->time)
        return false;
    nav->nextCheck = float(g_Frame_14D4EC368->time + 0.3);
    if (options->simplify && Simplify_140F162C0(nav, 144.0f))
        return true;
    union { Waypoint* first; u64 firstAddress; };
    first = nav->path->first;
    bool checkDistance = !options->simplify || ((!first ? 0 : first->flags) & 0x22);
    u64 owner;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(nav->owner), &owner);
    const Vector& origin = reinterpret_cast<Actor*>(owner)->position;
    float x = nav->path->first->point.x - origin.x;
    float y = nav->path->first->point.y - origin.y;
    float z = nav->path->first->point.z - origin.z;
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
    if (checkDistance && !(distance < options->distance))
        return false;
    byte atGoal = nav->path->first ? (nav->path->first->flags >> 3) & 1 : 0;
    if (atGoal)
        return false;
    float length = g_TraceDistance_1415BC068;
    union { Waypoint* next; u64 nextAddress; };
    next = const_cast<Waypoint* volatile&>(first->next);
    Trace trace;
    std::memset(&trace, 0, sizeof(trace));
    Probe_140F0A6F0(nav->probe, 2, origin, next->point, options->mask, options->target, length, 0, &trace);
    if (trace.remaining - options->tolerance < 0.01 || (options->policy == 2 && trace.status == -98))
    {
        Next_140F15820(nav);
        return true;
    }
    if (trace.blocker && options->policy == 1)
        Blocked_140F0EC70(nav, options->tolerance - trace.remaining, &trace);
    return false;
}
