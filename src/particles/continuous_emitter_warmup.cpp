#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Point3 { float v[3]; };

struct ControlPoint
{
    Point3 position;
    Point3 previous;
    byte remaining[0x70 - 24];
};

struct WarmupDefinition
{
    byte pad[0x1a0];
    float startDelay;
};

struct ParticleCollection
{
    byte pad[0x30];
    float timeLanes[4];
    byte pad40[12];
    int blocks;
    float time;
    byte pad54[4];
    float sampleTime;
    byte pad5c[16];
    float interval;
    byte pad70[0x28];
    WarmupDefinition* definition;
    byte padA0[0x14c - 0xa0];
    int count;
    ControlPoint* points;
    byte pad158[0x90];
    int highestControlPoint;

    FORCEINLINE int ClampPoint(int index) const
    {
        return 0 > (index < count - 1 ? index : count - 1)
            ? 0 : (index < count - 1 ? index : count - 1);
    }
};

static FORCEINLINE void LerpPoint(const Point3& previous, const Point3& current, float frac, Point3* out)
{
    out->v[0] = (current.v[0] - previous.v[0]) * frac + previous.v[0];
    out->v[1] = (current.v[1] - previous.v[1]) * frac + previous.v[1];
    out->v[2] = (current.v[2] - previous.v[2]) * frac + previous.v[2];
}
}

static DECOMP_NOINLINE void GetControlPointAtTime_140B17CA0(ParticleCollection* self, int index, float time, Point3* out)
{
    if (time >= self->time || self->interval == 0.0f)
    {
        const auto& src = self->points[self->ClampPoint(index)].position;
        out->v[0] = src.v[0];
        out->v[1] = src.v[1];
        out->v[2] = src.v[2];
        return;
    }
    float start = self->time - self->interval;
    if (time <= start)
    {
        const auto& src = self->points[self->ClampPoint(index)].previous;
        out->v[0] = src.v[0];
        out->v[1] = src.v[1];
        out->v[2] = src.v[2];
        return;
    }
    float frac = (time - start) / self->interval;
    LerpPoint(self->points[self->ClampPoint(index)].previous, self->points[self->ClampPoint(index)].position, frac, out);
}

namespace
{
struct EmitterDefinition
{
    struct Methods
    {
        void* reserved[6];
        bool (*UseDefaultStrength)(EmitterDefinition*);
    }* methods;
};

struct ContinuousEmitter
{
    byte reserved[0x58];
    EmitterDefinition* definition;
    byte reserved60[0x10];
    float start, rate, duration, scaleFactor;
    byte reserved80[4];
    int controlPoint, axis;
    bool disabled;
};

struct EmitterContext
{
    float initialCount, accumulated;
    byte reserved8[4];
    float offset;
};

extern "C" bool GetParticleOperatorStrength_140B14330(const ParticleCollection*, const ContinuousEmitter*, float*, bool);
extern "C" void SimulateParticleStep_140B15D70(ParticleCollection*, float);
extern "C" bool g_SkipEmitterWarmup_14D4E6D4C;
}

// @decomp va=0x140ac91a0 symbol=WarmContinuousEmitter_140AC91A0 status=cleaned name=C_OP_ContinuousEmitter::vfunc_40 subsys=particles
extern "C" DECOMP_NOINLINE void WarmContinuousEmitter_140AC91A0(const ContinuousEmitter* op, float window,
    ParticleCollection* collection, EmitterContext* context)
{
    const float start = op->start + context->offset;
    if (start >= window || op->disabled)
        return;

    float rate = op->rate;
    op = PointerOps::ThroughCarry(op);
    const float scale = float(collection->highestControlPoint) * op->scaleFactor;
    float strength, applied;
    bool hasStrength;
    if (op->definition->methods->UseDefaultStrength(op->definition))
    {
        applied = 1.0f;
        hasStrength = true;
    }
    else
    {
        hasStrength = GetParticleOperatorStrength_140B14330(collection, op, &strength, false);
        if (hasStrength)
            applied = strength;
    }
    if (hasStrength)
        rate *= applied;

    const int cp = op->controlPoint;
    if (cp >= 0)
    {
        Point3 position;
        GetControlPointAtTime_140B17CA0(collection, cp, collection->time, &position);
        rate *= 0.0f > position.v[op->axis] ? 0.0f : position.v[op->axis];
    }
    if (scale != 0.0f)
        rate *= scale;

    const float now = collection->time;
    float begin = now - window;
    if (op->duration != 0.0f)
        begin = start > begin ? start : begin;
    const float delta = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(now - begin), _mm_set_ss(4.0f)));
    float tick = now - delta;
    context->accumulated = 0.0f;
    context->initialCount = delta * rate;

    if (!g_SkipEmitterWarmup_14D4E6D4C)
    {
        const float elapsed = now - collection->definition->startDelay;
        if (!(tick > _mm_cvtss_f32(_mm_set_ss(elapsed))))
            tick = _mm_cvtss_f32(_mm_set_ss(elapsed));
        collection->time = tick;
        _mm_storeu_ps(collection->timeLanes, _mm_set1_ps(tick));
        collection->sampleTime = tick;
        for (; now > tick; tick += 0.1f)
            SimulateParticleStep_140B15D70(collection, 0.1f);
    }
}
