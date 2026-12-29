// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

// --- Merged from zqce_status.cpp ---
namespace src_m0 {
// Client status effect get severities.

namespace ClientStatusEffect
{
struct Entity;
struct Methods
{
    void* reserved[118];
    Entity* (*Next)(Entity*);
    void* gap[32];
    bool (*IsPlayer)(Entity*);
    void* gap2;
    bool (*HasInlineEffects)(Entity*);
    void* gap3[25];
    bool (*IsNPC)(Entity*);
};
struct Entity
{
    Methods* methods;
    byte reserved[0x9d0 - 8];
    Entity* plugin;
};
struct Globals
{
    u8 pad[0x28];
    float time;
};
extern "C" Globals* g_globals_14171F448;

struct Effect
{
    void* methods;
    u32 id;
};

struct Timed
{
    void* methods;
    u32 id;
    float end, easeOut, remaining;
};

struct Effects
{
    Timed* timed;
    Effect* endless;
    size_t timedCount, endlessCount;

    FORCEINLINE bool Get(Entity* entity)
    {
        if (entity->methods->IsPlayer(entity))
        {
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x1d20);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0x1e10);
            timedCount = 10;
            endlessCount = 10;
        }
        else if (entity->methods->IsNPC(entity))
        {
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x1940);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0x1988);
            timedCount = 3;
            endlessCount = 6;
        }
        else if (entity->methods->HasInlineEffects(entity))
        {
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0xa10);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0xb00);
            timedCount = 10;
            endlessCount = 10;
        }
        else
        {
            timedCount = 1;
            endlessCount = 1;
            Entity* plugin = entity->plugin;
            if (!plugin)
                return false;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(plugin) + 0xa00);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(plugin) + 0xa18);
        }
        return true;
    }
};

static FORCEINLINE float Ease(float x)
{
    __m128 phase = _mm_add_ps(_mm_set1_ps(x * 3.141592654f), _mm_set_ss(1.570796327f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197467f), phase));
    __m128 q = _mm_cvtepi32_ps(quadrant);
    __m128 mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(quadrant, _mm_set1_epi32(1)), _mm_setzero_si128()));
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(quadrant, _mm_set1_epi32(2)), 30));
    phase = _mm_sub_ps(phase, _mm_mul_ps(_mm_set1_ps(1.57080078125f), q));
    phase = _mm_sub_ps(phase, _mm_mul_ps(_mm_set1_ps(-4.453584552e-6f), q));
    phase = _mm_sub_ps(phase, _mm_mul_ps(_mm_set1_ps(-8.705515198e-10f), q));
    __m128 z = _mm_mul_ps(phase, phase);
    __m128 c = _mm_set1_ps(2.468598905e-5f);
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(-0.001388881588f));
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(0.04166666046f));
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, z), _mm_set1_ps(1.0f));
    __m128 s = _mm_set1_ps(-0.0001958646171f);
    s = _mm_add_ps(_mm_mul_ps(s, z), _mm_set1_ps(0.008332686499f));
    s = _mm_add_ps(_mm_mul_ps(s, z), _mm_set1_ps(-0.1666666269f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(z, phase)), phase);
    __m128 wave = _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(mask, c), _mm_and_ps(mask, s)), sign);
    return (1.0f - _mm_cvtss_f32(wave)) * 0.5f;
}

static FORCEINLINE int EffectType(int id)
{
    return (id >> 25) & 127;
}
static FORCEINLINE float Severity(int id)
{
    return float((id >> 7) & 255) / 255.0f;
}

static DECOMP_NOINLINE float TimedSeverity_14089D640(const Timed* timed)
{
    float now = g_globals_14171F448->time;
    bool paused = timed->remaining > 0;
    float remaining = paused ? timed->remaining : timed->end - now;
    if (now >= timed->end && !paused)
        return 0;
    float amount = Severity(timed->id);
    if (remaining > timed->easeOut)
        return amount;
    return Ease(remaining / timed->easeOut) * amount;
}
}
using namespace ClientStatusEffect;

// @decomp va=0x14089db10 symbol=ClientStatusEffect_GetSeverities_14089DB10 status=cleaned name=ClientStatusEffect_GetSeverities subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientStatusEffect_GetSeverities_14089DB10(Entity* entity, float* out)
{
    do
    {
        Effects list;
        if (!list.Get(entity))
            return;
        float now = g_globals_14171F448->time;
        for (size_t i = 0; i < list.timedCount; ++i)
        {
            Timed& timed = list.timed[i];
            if (!(now > timed.end) || timed.remaining > 0)
            {
                float value = TimedSeverity_14089D640(&timed);
                int type = EffectType(timed.id);
                if (value > out[type])
                    out[type] = value;
            }
        }
        for (size_t i = 0; i < list.endlessCount; ++i)
        {
            int id = list.endless[i].id;
            if (id)
            {
                int type = EffectType(id);
                float value = Severity(id);
                if (value > out[type])
                    out[type] = value;
            }
        }
        entity = entity->methods->Next(entity);
    } while (entity);
}

// @decomp va=0x14089d7c0 symbol=ClientStatusEffect_GetSeverity_14089D7C0 status=cleaned name=ClientStatusEffect_GetSeverity subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientStatusEffect_GetSeverity_14089D7C0(
    Entity* entity, int type, float* out, float* duration, bool skipPaused)
{
    do
    {
        Effects list;
        if (!list.Get(entity))
            return;
        float now = g_globals_14171F448->time;
        for (size_t i = 0; i < list.timedCount; ++i)
        {
            Timed& timed = list.timed[i];
            float left = timed.remaining;
            bool paused = left > 0;
            if (skipPaused && paused)
                continue;
            float end = timed.end;
            if (now > end && !paused)
                continue;
            if (type != EffectType(timed.id))
                continue;
            float value = TimedSeverity_14089D640(&timed);
            if (value > *out)
                *out = value;
            float remaining = paused ? left : end - now;
            if (remaining > *duration)
                *duration = remaining;
        }
        for (size_t i = 0; i < list.endlessCount; ++i)
        {
            int id = list.endless[i].id;
            if (id && type == EffectType(id))
            {
                float value = Severity(id);
                if (value > *out)
                    *out = value;
                *duration = 3.402823466e+38f;
            }
        }
        entity = entity->methods->Next(entity);
    } while (entity);
}
} // namespace src_m0

// --- Merged from zqnt_camangle.cpp ---
namespace src_m1 {
struct Vec3
{
    float x, y, z;

    FORCEINLINE void Copy(const Vec3& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

struct Quat
{
    float x, y, z, w;
    FORCEINLINE bool CloseTo(const Quat& v) const
    {
        if ((float)fabs((double)(x - v.x)) > 0.001f) return false;
        if ((float)fabs((double)(y - v.y)) > 0.001f) return false;
        if ((float)fabs((double)(z - v.z)) > 0.001f) return false;
        return (float)fabs((double)(w - v.w)) <= 0.001f;
    }
};

struct CameraOrientation
{
    void **vtable;
    byte pad[0xA40];
    int easing, direction;
    float elapsed, duration;
    float start, delta;
    float fov, fraction;
    Vec3 to, from;
};

extern "C" void AngleQuaternion_14042EB10(const Vec3&, Quat&);
extern "C" void SetAbsAngles_14061ECA0(CameraOrientation*, const Vec3&);

// @decomp va=0x14068fe40 symbol=SetAngles_14068FE40 status=cleaned name=SetAngles subsys=client_entities
extern "C" void SetAngles_14068FE40(CameraOrientation *camera, const Vec3& angles, bool interpolate,
                                   int easing, float duration)
{
    if (interpolate)
    {
        Quat a, b;
        AngleQuaternion_14042EB10(camera->from, a);
        AngleQuaternion_14042EB10(angles, b);
        if (a.CloseTo(b) && camera->elapsed < camera->duration)
        {
            camera->direction = -1;
            return;
        }
        camera->fraction = 0.0f;
        using AnglesFn = const Vec3&(*)(CameraOrientation*);
        camera->from.Copy(reinterpret_cast<AnglesFn>(camera->vtable[9])(camera));
        camera->to.Copy(angles);
        camera->start = *reinterpret_cast<volatile float*>(&camera->fraction);
        camera->delta = _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(1.0f), _mm_load_ss(&camera->fraction)));
        camera->elapsed = 0.0f;
        camera->duration = duration;
        camera->direction = 1;
        camera->easing = easing;
    }
    else
    {
        SetAbsAngles_14061ECA0(camera, angles);
        camera->start = 1.0f;
        camera->delta = 0.0f;
        camera->elapsed = 0.0f;
        camera->duration = 0.0f;
        camera->easing = easing;
        camera->direction = 1;
    }
}
} // namespace src_m1
