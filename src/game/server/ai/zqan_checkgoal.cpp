// @decomp-flags /fp:precise
#include <intrin.h>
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
