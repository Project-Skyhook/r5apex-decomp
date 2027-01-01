#include "tier0/pointer_bits.h"
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <intrin.h>

#include <stddef.h>

namespace
{
struct Entity;
struct Missile;
struct EntityMethods
{
    void* reserved[0x230/8];
    bool (*IsNpc)(Entity*);
    void* gap[0x2e8/8-0x238/8];
    bool (*IsPlayer)(Entity*);
};

struct Entity
{
    EntityMethods* methods;
    byte pad08[0x310-8];
    u32 parent;
    byte pad314[0x499-0x314];
    byte exempt;
    byte pad49a[0x15b4-0x49a];
    float windowStart, windowEnd;
};

struct WeaponData
{
    byte pad[0x270];
    float parameter;
};

struct Weapon
{
    byte pad00[0x11f0];
    u32 owner;
    byte pad11f4[0x158c-0x11f4];
    int projectileModel;
    byte pad1590[0x15a8-0x1590];
    WeaponData* data;
    byte pad15b0[0x1a84-0x15b0];
    bool allowDuringWindow;
    byte pad1a85[0x1b98-0x1a85];
    int launchValue;
    byte pad1b9c[0x1ba8-0x1b9c];
    float rangeStart, rangeEnd;
    byte pad1bb0[0x1bc0-0x1bb0];
    float launchParameter;
    byte pad1bc4[0x1c28-0x1bc4];
    float speed;
    byte pad1c2c[0x1fa8-0x1c2c];
    int projectileFlags;
    byte pad1fac[0x293c-0x1fac];
    int targetMode;
};

struct Missile
{
    struct Methods
    {
        void* reserved[0x4a0/8];
        void (*SetLaunchValue)(Missile*, float);
    }* methods;
    byte pad08[0x2470-8];
    float speed;
    byte pad2474[4];
    int target, targetMode, flags;
    byte pad2484[4];
    float rangeStart, rangeEnd;
    int ownerType;
    byte pad2494[0x24e8-0x2494];
    float initialSpeed;
};

struct Globals { byte pad[0x28]; float time; };
struct ConVar { byte pad[0x68]; float value; };
static_assert(offsetof(Weapon, targetMode) == 0x293c, "Weapon targeting");
static_assert(offsetof(Missile, initialSpeed) == 0x24e8, "Missile launch speed");
static_assert(offsetof(Entity, windowStart) == 0x15b4, "Player timing");

struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" Globals* g_WeaponGlobals_14D4EC368;
struct Vec3 { float components[3]; };
static_assert(sizeof(Entry) == 0x30, "Entity slot stride");
extern "C" ConVar* g_MaxVelocity_14231BBB8;
extern "C" Vec3 g_Zero_167215060;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" bool CanFire_141014920(Weapon*, const char*, bool);
extern "C" void FireEvent_14100D7A0(int, Weapon*, Vec3*, Vec3*, Vec3*, float, bool, int, int, bool);
extern "C" {
    extern const __m128 g_Sign_141312B70;
    extern const __m128 g_Quarter_141312C50;
    extern const __m128 g_Eighth_1415BD340;
    extern const __m128d C15_1415BDE20, C13_1415BD6C0, C11_1415BDE90, C9_1415BD890;
    extern const __m128d C7_1415BDEA0, C5_1415BD8A0, C3_1415BDEC0, C1_1415BD8D0;
}

static DECOMP_NOINLINE __m128 Atan2Turns_1402FE780(const float* input)
{
    __m128 y = _mm_loadu_ps(input);
    __m128 x = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(y), 0x4e));
    __m128 signY = _mm_and_ps(g_Sign_141312B70, y);
    __m128 sign = _mm_xor_ps(_mm_and_ps(g_Sign_141312B70, x), signY);
    x = _mm_xor_ps(sign, x);
    __m128d t = _mm_cvtps_pd(_mm_div_ps(_mm_sub_ps(y, x), _mm_add_ps(x, y)));
    __m128d t2 = _mm_mul_pd(t, t);
    __m128d t4 = _mm_mul_pd(t2, t2);
    __m128d t8 = _mm_mul_pd(t4, t4);
    __m128d a = _mm_add_pd(_mm_mul_pd(C15_1415BDE20, t2), C13_1415BD6C0);
    __m128d b = _mm_add_pd(_mm_mul_pd(C11_1415BDE90, t2), C9_1415BD890);
    __m128d c = _mm_add_pd(_mm_mul_pd(C7_1415BDEA0, t2), C5_1415BD8A0);
    __m128d d = _mm_add_pd(_mm_mul_pd(C3_1415BDEC0, t2), C1_1415BD8D0);
    __m128d hi = _mm_add_pd(_mm_mul_pd(a, t4), b);
    __m128d lo = _mm_add_pd(_mm_mul_pd(c, t4), d);
    __m128d value = _mm_mul_pd(_mm_add_pd(_mm_mul_pd(hi, t8), lo), t);
    __m128 angle = _mm_sub_ps(_mm_cvtpd_ps(value), g_Eighth_1415BD340);
    return _mm_add_ps(_mm_xor_ps(angle, sign), _mm_xor_ps(g_Quarter_141312C50, signY));
}

static FORCEINLINE float Atan2Degrees(float y, float x)
{
    __m128 v = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
    return (_mm_cvtss_f32(Atan2Turns_1402FE780((const float*)&v)) * 6.2831854820251465f) * 180.0f / 3.1415927410125732f;
}

static DECOMP_NOINLINE void Angles_14042C5D0(const Vec3* direction, Vec3* result)
{
    const float* forward = direction->components;
    float* angles = result->components;
    float yaw, pitch;
    if (forward[1] == 0.0f && forward[0] == 0.0f)
    {
        yaw = 0.0f;
        if (forward[2] > 0.0f)
            pitch = 270.0f;
        else
            pitch = 90.0f;
    }
    else
    {
        yaw = Atan2Degrees(forward[1], forward[0]);
        if (yaw < 0.0f)
            yaw += 360.0f;
        float tmp = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(forward[0] * forward[0] + forward[1] * forward[1])));
        pitch = Atan2Degrees(-forward[2], tmp);
        if (pitch < 0.0f)
            pitch += 360.0f;
    }
    angles[0] = pitch;
    angles[1] = yaw;
    angles[2] = 0.0f;
}

extern "C" void Adjust_1410145C0(Weapon*, Vec3*, Entity*, Vec3*);
extern "C" Missile* Create_140FC9DA0(Vec3*, Vec3*, Entity*, float, float, bool, int, int, bool, int, Weapon*);
extern "C" void Enable_140FAA560(Missile*);
extern "C" void Start_140FC9010(Missile*);

static FORCEINLINE bool IsPlayer(Entity* entity)
{
    return entity->methods->IsPlayer(entity);
}
}

// @decomp va=0x1410168c0 symbol=FireMissile_1410168C0 status=cleaned name=FireMissile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Missile* FireMissile_1410168C0(Weapon* self, Vec3* origin, Vec3* direction,
    float scale, int flags, int target, bool guided, bool notify, int mods)
{
    float speed = scale * self->speed;
    float limit = g_MaxVelocity_14231BBB8->value;
    if (speed > limit)
    {
        Warning_1408DDB70("Speed(%f) is greater than sv_maxvelocity(%f)", speed, limit);
        speed = limit;
    }
    // Projectile validation requires a live owner and an assigned projectile model.
    if (!CanFire_141014920(self, "FireWeaponMissile", notify))
        return nullptr;
    if (notify)
        FireEvent_14100D7A0(2, self, origin, direction, &g_Zero_167215060, speed, guided, 0, mods, false);
    Vec3 angles;
    Angles_14042C5D0(direction, &angles);
    // The synchronous event writer reads the validated owner handle.
    Entity* owner = Resolve(self->owner);
    if (owner && IsPlayer(PointerOps::ThroughSimd(owner)) && !owner->exempt)
    {
        float now = g_WeaponGlobals_14D4EC368->time;
        if (now >= owner->windowStart && now <= owner->windowEnd &&
            !self->allowDuringWindow)
            return nullptr;
    }

    Vec3 start;
    if (Resolve(owner->parent))
        start = *origin;
    else
        Adjust_1410145C0(self, &start, owner, origin);
    Missile* missile = Create_140FC9DA0(&start, &angles, owner, self->launchParameter,
        self->data->parameter, guided, self->projectileFlags,
        self->projectileModel, notify, mods, self);
    missile->target = target;
    missile->targetMode = self->targetMode;
    missile->flags = flags;
    int type = 2;
    if (!static_cast<EntityMethods* volatile&>(owner->methods)->IsNpc(PointerOps::ThroughSimd(owner)))
        type = IsPlayer(owner) ? 1 : 0;
    missile->ownerType = type;
    missile->methods->SetLaunchValue(missile, float(self->launchValue));
    missile->rangeStart = self->rangeStart;
    float end = self->rangeEnd;
    missile->rangeEnd = end != 0.f ? end : self->rangeStart;
    if (notify)
        Enable_140FAA560(missile);
    missile->speed = speed;
    missile->initialSpeed = speed;
    Start_140FC9010(missile);
    return missile;
}
