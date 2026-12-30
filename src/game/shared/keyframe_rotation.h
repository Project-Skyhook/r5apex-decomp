#pragma once
#include <intrin.h>
#include <stddef.h>
#include "mathlib/vector.h"
#include "mathlib/quaternion_align.h"

static DECOMP_NOINLINE void Align_14042D7F0(const Quaternion* p, const Quaternion* q, Quaternion* result)
{
    QuaternionMath::Align(&p->x, &q->x, &result->x);
}

static DECOMP_NOINLINE void MultiplyDistinct_14042E2F0(const Quaternion& p, const Quaternion& q, Quaternion& qt)
{
    Quaternion qc;
    Align_14042D7F0(&p, &q, &qc);
    QuaternionMath::MultiplyAligned(p, qc, qt);
}

namespace
{
struct KeyframeTable
{
    u32 count;
    Vector pos[32];
    Vector directions[32];
    u8 pad304[0xc];
    Quaternion quats[32];
    float times[32];
};

static_assert(offsetof(KeyframeTable, directions) == 0x184, "Keyframe directions");
static_assert(offsetof(KeyframeTable, quats) == 0x310, "Keyframe rotations");
static_assert(offsetof(KeyframeTable, times) == 0x510, "Keyframe times");

template<size_t Offset>
struct KeyframeEntity
{
    byte reserved[Offset];
    KeyframeTable keys;
};
}

extern "C" void QuatSlerp_14042D9E0(const Quaternion*, const Quaternion*, float, Quaternion*);
extern "C" Vector* SampleClientDirection_14088D090(Vector* out, const KeyframeTable* keys, float time);

template<class Entity>
static FORCEINLINE Quaternion* RelativeQuat(Entity* self, Quaternion* out)
{
    u32 idx = self->keys.count;
    if (idx == 0)
    {
        *out = Quaternion{ 0.0f, 0.0f, 0.0f, 1.0f };
        return out;
    }
    Quaternion conj;
    conj.x = -self->keys.quats[0].x;
    conj.y = -self->keys.quats[0].y;
    conj.z = -self->keys.quats[0].z;
    conj.w = self->keys.quats[0].w;
    alignas(16) Quaternion res;
    MultiplyDistinct_14042E2F0(self->keys.quats[idx - 1], conj, res);
    _mm_storeu_si128(reinterpret_cast<__m128i*>(out), _mm_castps_si128(_mm_load_ps(&res.x)));
    return out;
}

template<class Entity, class Link, class Eval>
static FORCEINLINE Quaternion* EvalQuat(Entity* self, Quaternion* out, float time, Link Follow, Eval Recurse)
{
    KeyframeTable* tbl = &self->keys;
    alignas(16) Quaternion q2;
    u32 n = tbl->count;
    if (n == 0)
    {
        Entity* fb = Follow(self);
        if (fb && fb->keys.count > 0)
        {
            Quaternion& q = q2;
            Recurse(fb, &q, 3.4028234663852886e+38f);
            _mm_storeu_si128(reinterpret_cast<__m128i*>(out), _mm_castps_si128(_mm_load_ps(&q.x)));
            return out;
        }
        _mm_storeu_ps(&out->x, _mm_setzero_ps());
        return out;
    }
    const float* first = tbl->times;
    s64 count = tbl->times + n - first;
    while (count > 0)
    {
        s64 step = count >> 1;
        const float* mid = first + step;
        if (*mid < time)
        {
            first = mid + 1;
            count -= step + 1;
        }
        else
        {
            count = step;
        }
    }

    _WriteBarrier();
    u64 hi = first - tbl->times;
    u64 lo;
    float frac;
    if (hi == 0)
    {
        lo = 0;
        hi = static_cast<u32>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(lo)));
        frac = 0.0f;
    }
    else
    {
        lo = hi - 1;
        if (hi == self->keys.count)
        {
            hi = lo;
            frac = 1.0f;
        }
        else
        {
            float t0 = tbl->times[lo];
            float dt = tbl->times[hi] - t0;
            if (dt == 0.0f)
                frac = 1.0f;
            else
                frac = (time - t0) / dt;
        }
    }
    alignas(16) Quaternion res;
    Align_14042D7F0(&tbl->quats[lo], &tbl->quats[hi], &q2);
    QuatSlerp_14042D9E0(&tbl->quats[lo], &q2, frac, &res);
    _mm_storeu_si128(reinterpret_cast<__m128i*>(out), _mm_castps_si128(_mm_load_ps(&res.x)));
    return out;
}

template<class Entity, class Link, class Eval>
static FORCEINLINE Vector* EvalVector(Entity* self, Vector* out, float time, Link Follow, Eval Recurse)
{
    Vector value;
    if (self->keys.count == 0)
    {
        Entity* next = Follow(self);
        if (next && next->keys.count > 0)
        {
            Recurse(next, &value, 3.4028234663852886e+38f);
            *out = value;
            return out;
        }
        value = Vector{ 0.0f, 0.0f, 0.0f };
        *out = value;
        return out;
    }
    const Vector* v = SampleClientDirection_14088D090(&value, &self->keys, time);
    __m128d xy = _mm_load_sd(reinterpret_cast<const double*>(v));
    u32 z = *reinterpret_cast<const u32*>(&v->z);
    _ReadBarrier();
    _mm_store_sd(reinterpret_cast<double*>(out), xy);
    *reinterpret_cast<u32*>(&out->z) = z;
    return out;
}
