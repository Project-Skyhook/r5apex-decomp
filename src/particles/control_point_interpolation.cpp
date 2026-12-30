// @decomp-ltcg
#include <intrin.h>
// @decomp-flags /fp:precise
#include "mathlib/vmatrix.h"

namespace
{
struct ControlPoint
{
    Vector position;
    Vector previous;
    Vector forward;
    Vector up;
    Vector right;
    byte remaining[0x70 - 60];
};

struct ParticleCollection
{
    byte pad[0x4c];
    int blocks;
    float time;
    byte gap[0x18];
    float interval;
    byte pad70[0x14c - 0x70];
    int count;
    ControlPoint* points;
    byte pad158[0x10];
    ParticleCollection* nextSibling;
    byte pad170[0x30];
    ParticleCollection* firstChild;
    byte pad1a8[8];
    u16 handle;
    u64 changedPoints;
    byte pad1c0[0x28];
    int highestControlPoint;
    byte pad1ec[0x228 - 0x1ec];
    byte* attributes[25];
    size_t strides[25];

    FORCEINLINE int ClampPoint(int index) const
    {
        return 0 > (index < count - 1 ? index : count - 1)
            ? 0 : (index < count - 1 ? index : count - 1);
    }
};

static FORCEINLINE void LerpPoint(const Vector& previous, const Vector& current, float frac, Vector* out)
{
    out->x = (current.x - previous.x) * frac + previous.x;
    out->y = (current.y - previous.y) * frac + previous.y;
    out->z = (current.z - previous.z) * frac + previous.z;
}
}

// @decomp va=0x140b17ca0 symbol=GetControlPointAtTime_140B17CA0 linkage=internal status=cleaned subsys=particles
static DECOMP_NOINLINE void GetControlPointAtTime_140B17CA0(ParticleCollection* self, int index, float time, Vector* out)
{
    if (time >= self->time || self->interval == 0.0f)
    {
        const auto& src = self->points[self->ClampPoint(index)].position;
        out->x = src.x;
        out->y = src.y;
        out->z = src.z;
        return;
    }
    float start = self->time - self->interval;
    if (time <= start)
    {
        const auto& src = self->points[self->ClampPoint(index)].previous;
        out->x = src.x;
        out->y = src.y;
        out->z = src.z;
        return;
    }
    float frac = (time - start) / self->interval;
    LerpPoint(self->points[self->ClampPoint(index)].previous, self->points[self->ClampPoint(index)].position, frac, out);
}

namespace
{
struct BeamParameters
{
    byte reserved[0x70];
    float time;
    byte pad74[0x10];
    int countControlPoint;
    int countComponent;
    byte pad8c[4];
    float segmentLength;
    int minimum;
    int startControlPoint;
    int endControlPoint;
    bool useLength;
};

struct SegInfo
{
    s32   count;    // +0x00
    s32   fallback; // +0x04
    u8    valid;    // +0x08
    u8    pad09[3];
    float timeOff;  // +0x0c
};
}

// @decomp va=0x140ac8d50 symbol=Beam_ComputeSegments_140AC8D50 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void Beam_ComputeSegments_140AC8D50(BeamParameters* self, ParticleCollection* ctx, SegInfo* out, bool force)
{
    if (!force && out->valid)
        return;
    Vector endpoints[2];
    s32 count;
    if (self->useLength)
    {
        float t = self->time + out->timeOff;
        GetControlPointAtTime_140B17CA0(ctx, self->startControlPoint, t, &endpoints[0]);
        GetControlPointAtTime_140B17CA0(ctx, self->endControlPoint, t, &endpoints[1]);
        float dx = endpoints[1].x - endpoints[0].x;
        float dy = endpoints[1].y - endpoints[0].y;
        float dz = endpoints[1].z - endpoints[0].z;
        float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx + dz * dz)));
        s32 segs = static_cast<s32>(len / self->segmentLength) + 2;
        int minimum = self->minimum;
        count = Max(segs, minimum);
    }
    else
    {
        s32 attr = self->countControlPoint;
        count = out->fallback;
        if (attr >= 0)
        {
            GetControlPointAtTime_140B17CA0(ctx, attr, self->time + out->timeOff, &endpoints[0]);
            count = static_cast<s32>(static_cast<float>(count) * (&endpoints[0].x)[self->countComponent]);
        }
    }
    out->valid = 1;
    out->count = (count < 0) ? 0 : count;
}

namespace
{
static FORCEINLINE void BuildTransform(matrix3x4_t* out, const Vector& forward,
                                       const Vector& left, const Vector& up, const Vector& origin)
{
    out->m_flMatVal[0][0] = forward.x;
    out->m_flMatVal[0][1] = left.x;
    out->m_flMatVal[0][2] = up.x;
    out->m_flMatVal[0][3] = origin.x;
    out->m_flMatVal[1][0] = forward.y;
    out->m_flMatVal[1][1] = left.y;
    out->m_flMatVal[1][2] = up.y;
    out->m_flMatVal[1][3] = origin.y;
    out->m_flMatVal[2][0] = forward.z;
    out->m_flMatVal[2][1] = left.z;
    out->m_flMatVal[2][2] = up.z;
    out->m_flMatVal[2][3] = origin.z;
}

static FORCEINLINE Vector Negate(const Vector& v)
{
    return {v.x * -1.0f, v.y * -1.0f, v.z * -1.0f};
}
}

// @decomp va=0x140b18020 symbol=GetControlPointTransform_140B18020 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void GetControlPointTransform_140B18020(ParticleCollection* self, int index, matrix3x4_t* out)
{
    const auto& origin = self->points[self->ClampPoint(index)].position;
    BuildTransform(out, self->points[self->ClampPoint(index)].forward, Negate(self->points[self->ClampPoint(index)].right),
                   self->points[self->ClampPoint(index)].up, origin);
}

// @decomp va=0x140b18150 symbol=GetControlPointTransformAtTime_140B18150 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void GetControlPointTransformAtTime_140B18150(ParticleCollection* self, int index, float time, matrix3x4_t* out)
{
    Vector origin;
    GetControlPointAtTime_140B17CA0(self, index, time, &origin);
    BuildTransform(out, self->points[self->ClampPoint(index)].forward, Negate(self->points[self->ClampPoint(index)].right),
                   self->points[self->ClampPoint(index)].up, origin);
}

// @decomp va=0x140b17f50 symbol=GetControlPointSpeed_140B17F50 status=cleaned linkage=internal subsys=particles
static DECOMP_NOINLINE float GetControlPointSpeed_140B17F50(ParticleCollection* self, int index)
{
    float dt = self->interval;
    if (dt == 0.0f)
        return 0.0f;
    Vector pos = self->points[self->ClampPoint(index)].position;
    const auto& prev = self->points[self->ClampPoint(index)].previous;
    float x = prev.x - pos.x;
    float y = prev.y - pos.y;
    float z = prev.z - pos.z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y * y + x * x + z * z))) / dt;
}

namespace
{
struct RemapSpeed
{
    byte prefix[0x70];
    int input;
    float inMin, inMax;
    int output, component;
    float outMin, outMax;
};
extern "C" void SetControlPoint_1405A8B20(ParticleCollection*, int, const Vector*);
}

static FORCEINLINE float Remap(float speed, float minIn, float maxIn, float minOut, float maxOut)
{
    float value;
    if (minIn == maxIn)
        value = speed - maxIn >= 0.0f ? maxOut : minOut;
    else
    {
        float t = (speed - minIn) / (maxIn - minIn);
        t = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()), _mm_set_ss(1.0f)));
        value = (maxOut - minOut) * t + minOut;
    }
    return value;
}

// @decomp va=0x140ad2330 symbol=RemapControlPointSpeed_140AD2330 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void RemapControlPointSpeed_140AD2330(const RemapSpeed* op, ParticleCollection* self)
{
    int output = op->output;
    if (output < 0)
        return;
    float speed = GetControlPointSpeed_140B17F50(self, op->input);
    float value = Remap(speed, op->inMin, op->inMax, op->outMin, op->outMax);
    int last = self->count - 1;
    int point = output >= last ? last : output;
    Vector pos = self->points[Max(0, point)].position;
    (&pos.x)[op->component] = value;
    SetControlPoint_1405A8B20(self, output, &pos);
}

namespace
{
struct RemapDirection
{
    byte pad[0x70];
    int field;
    int index;
    float scale;
};
struct VectorBlock
{
    float x[4], y[4], z[4];
};
}

// @decomp va=0x140ae1e80 symbol=RemapControlPointDirection_140AE1E80 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void RemapControlPointDirection_140AE1E80(RemapDirection* op, ParticleCollection* self)
{
    int field = op->field;
    int index = op->index;
    size_t stride = self->strides[field] / 12;
    VectorBlock* dst = reinterpret_cast<VectorBlock*>(self->attributes[field]);
    int blocks = self->blocks;
    auto& forward = self->points[self->ClampPoint(index)].forward;
    Vector dir = {op->scale * forward.x, op->scale * forward.y, op->scale * forward.z};
    __m128 x = _mm_set1_ps(dir.x);
    __m128 y = _mm_set1_ps(dir.y);
    __m128 z = _mm_set1_ps(dir.z);
    do
    {
        _mm_storeu_ps(dst->x, x);
        _mm_storeu_ps(dst->y, y);
        _mm_storeu_ps(dst->z, z);
        dst += stride;
    } while (--blocks);
}

// @decomp va=0x140aa8bc0 symbol=TransformControlPointVector_140AA8BC0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE Vector* TransformControlPointVector_140AA8BC0(
    const ParticleCollection* self, Vector* __restrict out, const Vector* input, int index)
{
    const Vector& up = self->points[self->ClampPoint(index)].up;
    const Vector z = { input->z * up.x, input->z * up.y, input->z * up.z };
    const Vector& forward = self->points[self->ClampPoint(index)].forward;
    const Vector y = { input->y * forward.x, input->y * forward.y, input->y * forward.z };
    const Vector& right = self->points[self->ClampPoint(index)].right;
    const Vector x = { input->x * right.x, input->x * right.y, input->x * right.z };
    out->x = x.x + y.x + z.x;
    out->y = x.y + y.y + z.y;
    out->z = x.z + y.z + z.z;
    return out;
}

// @decomp va=0x140acdca0 symbol=SetControlPointForward_140ACDCA0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void SetControlPointForward_140ACDCA0(ParticleCollection* self, int index, const Vector* forward)
{
    if (index < self->count)
    {
        Vector& dst = self->points[self->ClampPoint(index)].forward;
        dst.x = forward->x;
        dst.y = forward->y;
        dst.z = forward->z;
        self->highestControlPoint = self->highestControlPoint > index ? self->highestControlPoint : index;
    }
    for (auto* child = self->firstChild; child; child = child->nextSibling)
        SetControlPointForward_140ACDCA0(child, index, forward);

    // The x64 shift wraps the control point index modulo 64.
    if (self->handle != 0xffff)
        self->changedPoints |= __ll_lshift(1, index);
}
