// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" float g_MinLength_163FEA524;
extern "C" const float g_One_1415BB7F4;

struct Vector
{
    float x, y, z;

    __forceinline void Copy(const Vector& v) { x = v.x; y = v.y; z = v.z; }
    __forceinline void Normalize()
    {
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
        __m128 clamped = _mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524));
        float denom = _mm_cvtss_f32(_mm_set_ss(_mm_cvtss_f32(clamped)));
        float one = _mm_cvtss_f32(_mm_load_ss(&g_One_1415BB7F4));
        float inv = _mm_cvtss_f32(_mm_set_ss(one / denom));
        x *= inv;
        y *= inv;
        z *= inv;
    }
};
struct Entity
{
    struct Methods
    {
        void* slots[70];
        bool (*IsNPC)(Entity*);
        void* pad[93 - 71];
        bool (*IsPlayer)(Entity*);
        void* pad2[168 - 94];
        Vector* (*EyePosition)(Entity*, Vector*);
    }* methods;
};
struct Actor
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(Actor*);
        void* pad[307 - 128];
        bool (*InViewCone)(Actor*, Vector*);
        bool (*CanSee)(Actor*, Entity*);
        void* pad2[326 - 309];
        Vector* (*WeaponShootPosition)(Actor*, Vector*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0x6658 - 0x45c];
    unsigned lookFlags;
    byte pad4[0x6740 - 0x665c];
    unsigned target, previous;
    Vector lookAt;
    bool hasPosition;
};
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
struct alignas(16) Ray
{
    byte pad[0x50];
    void* transform;
    byte pad2[0x64 - 0x58];
    int flags;
};
struct Filter
{
    void* methods;
    int type;
    Actor* skip;
    void* callback;
    int flags;
};
struct Trace
{
    byte pad[0x30];
    float fraction;
    byte pad2[0x60 - 0x34];
    Entity* hit;
    byte pad3[0x180 - 0x68];
};
struct EngineTrace
{
    struct Methods
    {
        void* slots[3];
        void (*TraceRay)(EngineTrace*, Ray*, int, Filter*, Trace*);
    }* methods;
};
struct ConVar { byte pad[0x6c]; int enabled; };
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Vector g_Invalid_167215060;
extern "C" EngineTrace* g_EngineTrace_14D4EC380;
extern "C" void* g_Filter_1414F5BE0[];
extern "C" void* g_FilterBase_14132A030[];
extern "C" ConVar* g_Debug_142394A18;
extern "C" void CalcAbsolutePosition_140D00790(Actor*);
extern "C" void AimAt_140E8A240(Actor*, Vector*, bool);
extern "C" void InitLineRay_1401D1EB0(Ray*, Vector*, Vector*);
extern "C" void Particles_ApplyFade_140B37D60(Trace*, Vector*);
extern "C" void BaseAim_140E8A800(Actor*, Vector*, bool);

__forceinline Entity* Resolve(unsigned h)
{
    if (h == ~0u)
        return nullptr;
    int index = static_cast<unsigned short>(h);
    unsigned serial = h >> 16;
    if (g_Entities_14241F1A8[index].serial != serial)
        return nullptr;
    return g_Entities_14241F1A8[index].entity;
}

__forceinline void Clear(Actor* actor)
{
    actor->target = actor->previous = ~0u;
    _ReadWriteBarrier();
    actor->lookFlags &= ~1;
    actor->hasPosition = true;
    _ReadWriteBarrier();
    actor->lookAt.x = g_Invalid_167215060.x;
    _ReadWriteBarrier();
    actor->lookAt.y = g_Invalid_167215060.y;
    _ReadWriteBarrier();
    actor->lookAt.z = g_Invalid_167215060.z;
}
}

// @decomp va=0x140e82ac0 symbol=ActorAimGun_140E82AC0 status=cleaned name=ActorAimGun subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ActorAimGun_140E82AC0(Actor* actor, Vector* fallback, bool immediate)
{
    if (!actor->methods->GetEnemy(actor))
    {
        Entity* target = Resolve(actor->target);
        Vector pos;
        if (target && actor->methods->CanSee(actor, target))
        {
            Vector eye;
            pos.Copy(*target->methods->EyePosition(target, &eye));
        }
        else if (actor->hasPosition && actor->methods->InViewCone(actor, &actor->lookAt))
            pos.Copy(actor->lookAt);
        else
        {
            if (target)
                Clear(actor);
            goto useBase;
        }
        if (static_cast<byte>(actor->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(actor);
        float dx = pos.x - actor->origin.x;
        float dy = pos.y - actor->origin.y;
        if (dy*dy + dx*dx < 576.0f)
        {
            Clear(actor);
            return;
        }
        {
            Vector dir;
            Vector* start = actor->methods->WeaponShootPosition(actor, &dir);
            pos.x -= start->x;
            pos.y -= start->y;
            pos.z -= start->z;
            pos.Normalize();
            dir.x = pos.x;
            dir.y = pos.y;
            dir.z = pos.z;
            AimAt_140E8A240(actor, &dir, immediate);
        }
        if (target)
        {
            Vector temp, eye;
            Vector* end = target->methods->EyePosition(target, &eye);
            Vector* start = actor->methods->WeaponShootPosition(actor, &temp);
            Trace trace;
            Filter filter;
            filter.type = 0;
            filter.methods = g_Filter_1414F5BE0;
            filter.skip = actor;
            filter.flags = 0;
            filter.callback = nullptr;
            Ray ray;
            ray.transform = nullptr;
            InitLineRay_1401D1EB0(&ray, start, end);
            ray.flags = 0;
            filter.type = 0;
            g_EngineTrace_14D4EC380->methods->TraceRay(g_EngineTrace_14D4EC380, &ray, 0x46404033, &filter, &trace);
            if (g_Debug_142394A18->enabled)
                Particles_ApplyFade_140B37D60(&trace, end);
            filter.methods = g_FilterBase_14132A030;
            if (trace.fraction < 0.5f || (trace.hit && (trace.hit->methods->IsNPC(trace.hit) || trace.hit->methods->IsPlayer(trace.hit))))
                Clear(actor);
        }
        return;
    }
useBase:
    BaseAim_140E8A800(actor, fallback, immediate);
}
