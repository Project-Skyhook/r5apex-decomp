// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct Search
{
    Vector offset;
    Vector origin;
    float minRadius;
};
struct Goal
{
    int type;
    Vector position;
    s64 handles;
    int activity;
    float tolerance;
    float speed;
    int flags;
    u64 options;
};
struct Navigator
{
    struct Methods
    {
        void* reserved[4];
        bool (*SetGoal)(Navigator*, const Goal&, int);
    }* methods;
    void* owner;
};
struct RandomStream
{
    struct Methods
    {
        void* reserved[2];
        float (*RandomFloat)(RandomStream*, float, float);
    }* methods;
};
extern "C" RandomStream g_random_14241D000;
extern "C" Vector vecInvalid_141F06DE0;
extern "C" const u64 g_goalOptions_141323818;
extern "C" void SinCos_1403184D0(float, float*, float*);
extern "C" bool FindPoint_140EBE4A0(void*, const Search&, Vector&);
}

// @decomp va=0x140f0e5e0 symbol=SetWanderGoal_140F0E5E0 status=cleaned name=SetWanderGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SetWanderGoal_140F0E5E0(Navigator* nav, float minRadius, float maxRadius)
{
    for (int i = 4; i >= 0; --i)
    {
        float radius = g_random_14241D000.methods->RandomFloat(&g_random_14241D000, minRadius, maxRadius);
        Vector direction;
        direction.z = 0;
        float angle = g_random_14241D000.methods->RandomFloat(&g_random_14241D000, 0, 359.99f);
        SinCos_1403184D0(angle * 0.017453292f, &direction.y, &direction.x);
        Search search;
        const float originY = vecInvalid_141F06DE0.y;
        const float y = direction.y;
        const float x = _mm_cvtss_f32(_mm_load_ss(&direction.x));
        const float originX = vecInvalid_141F06DE0.x;
        const float z = direction.z;
        search.origin.x = originX;
        search.offset.x = x * radius;
        search.origin.z = vecInvalid_141F06DE0.z;
        search.origin.y = originY;
        search.offset.z = z * radius;
        search.offset.y = y * radius;
        search.minRadius = minRadius;
        Vector point;
        if (!FindPoint_140EBE4A0(nav->owner, search, point))
            continue;
        Goal goal;
        goal.position.x = point.x;
        goal.position.y = point.y;
        goal.position.z = point.z;
        goal.handles = -1;
        goal.activity = -1;
        goal.speed = -1;
        goal.type = 4;
        goal.tolerance = -1;
        goal.flags = 0;
        goal.options = g_goalOptions_141323818;
        if (nav->methods->SetGoal(nav, goal, 0))
            return true;
    }
    return false;
}

