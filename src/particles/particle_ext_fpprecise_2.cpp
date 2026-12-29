// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <cfloat>
#include <intrin.h>
#include <math.h>
#include <float.h>

// --- Merged from pt1_cull_frustum_large.cpp ---
namespace src_u0 {
// Source Engine particles: CullParticleSphere implementation.

namespace
{
struct Vector
{
    float x, y, z;

    FORCEINLINE float Dot(const Vector& other) const
    {
        return y * other.y + x * other.x + z * other.z;
    }
};

struct Frustum
{
    Vector origin;
    Vector forward;
    Vector sides[4];
};

struct ParticleView
{
    byte reserved[0x120];
    float sphereRadius;
    byte reserved124[0x70];
    float farDistance;
};

struct ParticleFrusta
{
    byte reserved[0x304];
    u32 count;
};

struct ParticleGlobals
{
    byte reserved[0x6c];
    u32 enabled;
};

extern "C" bool g_DisableParticleFrustum_142348AA0;
extern "C" ParticleGlobals* g_ParticleGlobals_142348208;
}

// @decomp va=0x140b1ae20 symbol=CullParticleSphere_140B1AE20 status=cleaned name=CullParticleSphere subsys=particles
extern "C" DECOMP_NOINLINE bool CullParticleSphere_140B1AE20(const ParticleFrusta* frusta,
    const ParticleView* config, const Vector* center)
{
    if (g_DisableParticleFrustum_142348AA0)
        return false;
    float radius;
    if (!g_ParticleGlobals_142348208->enabled || !center || !config || (radius = config->sphereRadius) == 0.0f)
        return false;

    const u32 count = frusta->count;
    const float farDistance = config->farDistance;
    for (u32 i = 0; i != count; ++i)
    {
        const auto* viewAddress = frusta->reserved + 0x2bc + size_t(i) * sizeof(Frustum);
        const Frustum& view = *reinterpret_cast<const Frustum*>(viewAddress);
        const Vector delta{center->x - view.origin.x, center->y - view.origin.y, center->z - view.origin.z};
        const float forward = delta.Dot(view.forward);
        if (forward + radius < 0.0f || forward - radius > farDistance)
            continue;
        bool outside = false;
        for (u32 side = 0; side != 4; ++side)
        {
            if (delta.Dot(view.sides[side]) + radius < 0.0f)
            {
                outside = true;
                break;
            }
        }
        if (!outside)
            return false;
    }
    return true;
}
} // namespace src_u0

// --- Merged from pt1_fade_in_simple.cpp ---
namespace src_u1 {
// Source Engine particles: C_OP_FadeInSimple::vfunc_14 (COP_FadeInSimple_Operate) implementation.


extern "C" {
extern const __m128 g_FourZeros_14130d870;
extern const __m128 g_FourOnes_14130d930;
extern const __m128 g_FourTwos_14130c860;
extern const __m128 g_FourThrees_14130d8a0;
extern const __m128 g_FourEps_14130d840;       // 1.1920929e-7f
}

namespace
{
struct CParticleCollL2
{
    byte reserved[0x30];
    __m128 m_fl4CurTime;
    byte reserved40[0xc];
    s32 m_nPaddedActiveParticles;
    byte reserved50[0x1d8];
    f32* m_pFloatAttrs[25];
    size_t m_nFloatStrides[25];
    f32* m_pInitFloatAttrs[25];
    size_t m_nInitFloatStrides[25];
};

struct COP_FadeSimple
{
    u8 _pad00[0x70];
    f32 m_flFadeTime;    // +0x70
    f32 m_flInvFadeTime; // +0x74
};

}

// @decomp va=0x140acf520 symbol=COP_FadeInSimple_Operate status=cleaned name=C_OP_FadeInSimple::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_FadeInSimple_Operate(COP_FadeSimple* pOp, CParticleCollL2* pParticles)
{
    size_t nCreateStep = pParticles->m_nFloatStrides[8] / 4;
    size_t nLifeStep = pParticles->m_nFloatStrides[1] / 4;
    size_t nInitAlphaStep = pParticles->m_nInitFloatStrides[7] / 4;
    size_t nAlphaStep = pParticles->m_nFloatStrides[7] / 4;
    __m128* pCreate = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[8]);
    __m128* pLife = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[1]);
    __m128* pInitAlpha = reinterpret_cast<__m128*>(pParticles->m_pInitFloatAttrs[7]);
    __m128* pAlpha = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[7]);

    __m128 one = g_FourOnes_14130d930;
    __m128 zero = g_FourZeros_14130d870;
    __m128 fl4Start = _mm_set1_ps(pOp->m_flFadeTime);
    __m128 fl4CurTime = pParticles->m_fl4CurTime;
    s32 nBlocks = pParticles->m_nPaddedActiveParticles;
    __m128 fl4InvFade = _mm_set1_ps(pOp->m_flInvFadeTime);
    const __m128 exactZero = _mm_setzero_ps();
    do
    {
        __m128 fl4IsZero = _mm_cmpeq_ps(*pLife, exactZero);
        __m128 fl4Denom = _mm_or_ps(_mm_and_ps(fl4IsZero, g_FourEps_14130d840), *pLife);
        __m128 fl4Frac = _mm_mul_ps(_mm_rcp_ps(fl4Denom), _mm_sub_ps(fl4CurTime, *pCreate));
        fl4Frac = _mm_max_ps(zero, _mm_min_ps(one, fl4Frac));
        __m128 fl4Mask = _mm_cmplt_ps(fl4Frac, fl4Start);
        if (_mm_movemask_ps(fl4Mask))
        {
            __m128 t = _mm_min_ps(one, _mm_max_ps(exactZero, _mm_mul_ps(_mm_sub_ps(fl4Frac, zero), fl4InvFade)));
            __m128 s = _mm_mul_ps(_mm_sub_ps(g_FourThrees_14130d8a0, _mm_mul_ps(t, g_FourTwos_14130c860)), _mm_mul_ps(t, t));
            __m128 val = _mm_add_ps(_mm_mul_ps(s, *pInitAlpha), zero);
            *pAlpha = _mm_or_ps(_mm_and_ps(val, fl4Mask), _mm_andnot_ps(fl4Mask, *pAlpha));
            one = g_FourOnes_14130d930;
            zero = g_FourZeros_14130d870;
        }
        pCreate += nCreateStep;
        pLife += nLifeStep;
        pInitAlpha += nInitAlphaStep;
        pAlpha += nAlphaStep;
    } while (--nBlocks);
}
} // namespace src_u1

// --- Merged from pt1_graph_scalar_large.cpp ---
namespace src_u2 {
// Source Engine particles: C_OP_GraphScalar::vfunc_1 (GraphScalar_InitParams) implementation.

namespace
{
struct Point
{
    float time;
    float value;
};

struct Definition
{
    byte reserved[0x1E8];
    const char* name;
    byte storage[16];
    size_t length;
};

struct Graph
{
    byte base[0x70];
    Point points[16];
    bool loop;
    int interpolation;
    bool invert;
    int input;
    int mode;
    byte options[4];
    float minimum, maximum;
    int count;
    byte curve[0x10c];
    void* sample;
};

extern "C" const char Empty_141324120[];
extern "C" void* Samplers_14131AD40[];
extern "C" void CompileGraph_140AF0500(void*, const char*, int*, Point*, int*, float, float, bool);
}

// @decomp va=0x140acfc50 symbol=GraphScalar_InitParams_140ACFC50 status=cleaned name=C_OP_GraphScalar::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void GraphScalar_InitParams_140ACFC50(Graph* op, const Definition* def)
{
    op->count = 16;
    while (op->count != 1 && op->points[op->count - 1].time == 0)
        --op->count;

    Point points[16];
    for (u32 i = 0; i < op->count; ++i)
    {
        points[i].time = op->points[i].time;
        points[i].value = op->points[i].value;
    }
    const char* name = Empty_141324120;
    if (def->length)
        name = def->name;
    CompileGraph_140AF0500(op->curve, name, &op->count,
        points, &op->interpolation, op->minimum, op->maximum, op->loop);
    op->sample = Samplers_14131AD40[op->mode + (op->invert ? 5 : 0)];
}
} // namespace src_u2

// --- Merged from pt1_graph_vector_large.cpp ---
namespace src_u3 {
// Source Engine particles: C_OP_GraphVector::vfunc_1 (GraphVector_InitParams) implementation.

namespace
{
struct Vector { float x, y, z; };
struct Point
{
    float time;
    Vector value;
};

struct Definition
{
    byte reserved[0x1E8];
    const char* name;
    byte storage[16];
    size_t length;
};

struct Graph
{
    byte base[0x70];
    Point points[16];
    bool loop;
    int interpolation;
    bool invert;
    int input;
    int mode;
    byte options[8];
    Vector minimum, maximum;
    int count;
    byte curve[0x238];
    void* sample;
};

extern "C" const char Empty_141324120[];
extern "C" void* Samplers_14131ACF0[];
extern "C" void CompileGraph_140AEC550(void*, const char*, int*, Point*, int*, const Vector&, const Vector&, bool);
}

// @decomp va=0x140acfa30 symbol=GraphVector_InitParams_140ACFA30 status=cleaned name=C_OP_GraphVector::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void GraphVector_InitParams_140ACFA30(Graph* op, const Definition* def)
{
    op->count = 16;
    while (op->count != 1 && op->points[op->count - 1].time == 0)
        --op->count;

    Point points[16];
    for (u32 i = 0; i < op->count; ++i)
    {
        points[i].time = op->points[i].time;
        points[i].value.x = op->points[i].value.x;
        points[i].value.y = op->points[i].value.y;
        points[i].value.z = op->points[i].value.z;
    }
    const char* name = Empty_141324120;
    Vector maximum = op->maximum;
    Vector minimum = op->minimum;
    if (def->length)
        name = def->name;
    CompileGraph_140AEC550(op->curve, name, &op->count,
        points, &op->interpolation, minimum, maximum, op->loop);
    op->sample = Samplers_14131ACF0[op->mode + (op->invert ? 5 : 0)];
}
} // namespace src_u3

// --- Merged from pt1_remap_average_scalar_large.cpp ---
namespace src_u4 {
// Source Engine particles: C_OP_RemapAverageScalarValuetoCP::vfunc_14 (RemapAverageScalarToControlPoint) implementation.

namespace
{
struct RemapAverageScalar
{
    byte reserved[0x70];
    int input;
    float inputMin, inputMax;
    int controlPoint;
    float outputMin, outputMax;
};
struct ParticleCollection
{
    byte reserved00[0x5c];
    int count;
    byte reserved60[0x1c8];
    float* attributes[25];
    size_t strides[25];
};
struct Vec3
{
    float x, y, z;
};
extern "C" void SetParticleControlPoint_1405A8B20(ParticleCollection*, int, const Vec3*);

FORCEINLINE float ReadScalar(const ParticleCollection* collection, int attribute, int index)
{
    const size_t block = u32(index) >> 2;
    const size_t lane = index & 3;
    return collection->attributes[attribute][block * collection->strides[attribute] + lane];
}
}

// @decomp va=0x140ad26a0 symbol=RemapAverageScalarToControlPoint_140AD26A0 status=cleaned name=C_OP_RemapAverageScalarValuetoCP::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void RemapAverageScalarToControlPoint_140AD26A0(const RemapAverageScalar* op, ParticleCollection* collection)
{
    const int count = collection->count;
    int index = 0;
    float sum = 0.0f;
    for (; index < count; ++index)
        sum += ReadScalar(collection, op->input, index);

    const float value = sum / static_cast<float>(count);
    const float inputMin = op->inputMin;
    const float inputMax = op->inputMax;
    float result = op->outputMax;
    const float outputMin = op->outputMin;
    if (inputMin == inputMax)
    {
        if (!(value - inputMax >= 0.0f))
            result = outputMin;
    }
    else
    {
        const __m128 fraction = _mm_set_ss((value - inputMin) / (inputMax - inputMin));
        const __m128 clamped = _mm_min_ss(_mm_max_ss(fraction, _mm_setzero_ps()), _mm_set_ss(1.0f));
        const __m128 delta = _mm_set_ss(result - outputMin);
        result = _mm_cvtss_f32(_mm_mul_ss(delta, clamped)) + outputMin;
    }

    const Vec3 position{result, 0.0f, 0.0f};
    SetParticleControlPoint_1405A8B20(collection, op->controlPoint, &position);
}
} // namespace src_u4

// --- Merged from pt1_rope_context_large.cpp ---
namespace src_u5 {
// Source Engine particles: C_OP_RenderRope::vfunc_5 (InitParticleRopeContext) implementation.

namespace
{
struct Material
{
    struct Methods
    {
        void* reserved[6];
        int (*Width)(Material*);
        void* reserved38[15];
        bool (*UsesVertexLighting)(Material*);
        void* reservedB8[69];
        byte (*RopeFlags)(Material*);
    }* methods;
};

struct Definition
{
    byte reserved[0x30];
    Material* primary;
    byte reserved38[8];
    Material* fallback;
    byte reserved48[0x15f];
    bool requiresNormal, requiresTangent;
    byte reserved1A9[0x22f];
    byte flags;
};

struct ParticleCollection
{
    byte reserved[0x98];
    Definition* definition;
    byte reservedA0[0x660];
    u32 randomIndex;
    u32 seed;
};

struct RopeOperator
{
    struct Methods
    {
        void* reserved[20];
        bool (*UsesLighting)(RopeOperator*);
    }* methods;
    byte reserved08[0xa8];
    int subdivisions;
    byte reservedB4[4];
    float textureScale;
    byte reservedBC[0x28];
    float animationOffset, textureRate;
};

struct RopeContext
{
    int count;
    float minX, minY, minZ;
    int reserved10;
    byte reserved14[0x14];
    int previousSegment;
    float animationOffset;
    byte flags;
    byte reserved31[7];
};

extern "C" const float g_ParticleRandomTable_14131BD50[4096];
extern "C" const float g_One_1415BB7F4;
}

// @decomp va=0x140af6fc0 symbol=InitParticleRopeContext_140AF6FC0 status=cleaned name=C_OP_RenderRope::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void InitParticleRopeContext_140AF6FC0(RopeOperator* op, ParticleCollection* collection,
    RopeContext* context)
{
    auto& previousSegment = context->previousSegment;
    previousSegment = -1;
    auto& count = context->count;
    auto& minX = context->minX;
    count = 0;
    minX = FLT_MAX;
    context->minY = FLT_MAX;
    context->minZ = FLT_MAX;
    context->reserved10 = 0;
    auto* fraction = reinterpret_cast<float*>(reinterpret_cast<byte*>(context) + 0x38);
    for (int i = 0; i < op->subdivisions; ++i)
        *fraction++ = float(i) / float(op->subdivisions);

    const u32 index = collection->randomIndex;
    const float span = op->animationOffset - 0.0f;
    collection->randomIndex = index + 1;
    context->animationOffset = span * g_ParticleRandomTable_14131BD50[(collection->seed + index) & 4095] + 0.0f;

    Material* material = nullptr;
    float rate;
    Definition* definition = collection->definition;
    if (!(definition->flags & 2))
        rate = g_One_1415BB7F4;
    else
    {
        material = definition->primary;
        if (!material)
            material = definition->fallback;
        rate = g_One_1415BB7F4;
        if (material)
            rate /= material->methods->Width(material) * op->textureScale;
    }
    op->textureRate = rate;

    definition = collection->definition;
    byte flags = definition->requiresTangent || definition->requiresNormal ? 2 : 0;
    context->flags &= ~2;
    context->flags |= flags;
    flags = !op->methods->UsesLighting(op) && !material->methods->UsesVertexLighting(material) ? 4 : 0;
    context->flags &= ~4;
    context->flags |= flags;
    const byte materialFlags = material->methods->RopeFlags(material);
    context->flags &= ~8;
    context->flags |= (materialFlags & 1) << 3;
}
} // namespace src_u5

// --- Merged from pt1_validate_emitter.cpp ---
namespace src_u6 {
// Source Engine particles: C_OP_ContinuousEmitter::vfunc_1 (ValidateContinuousEmitter) implementation.

namespace
{
struct ContinuousEmitter
{
    byte reserved[0x74];
    float emitRate, emissionDuration;
};
}

// @decomp va=0x140ac90d0 symbol=ValidateContinuousEmitter_140AC90D0 status=cleaned name=C_OP_ContinuousEmitter::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void ValidateContinuousEmitter_140AC90D0(ContinuousEmitter* emitter)
{
    float rate = emitter->emitRate;
    if (0.f > rate)
    {
        emitter->emitRate = 0.f;
        rate = 0.f;
    }
    emitter->emitRate = rate;
    if (0.f > emitter->emissionDuration)
        emitter->emissionDuration = 0.f;
}
} // namespace src_u6

// --- Merged from pt2_angular_velocity_large.cpp ---
namespace src_u7 {
// Source Engine particles: dDQfromW implementation.

// @decomp va=0x140f79ad0 symbol=dDQfromW_140F79AD0 status=cleaned name=dDQfromW subsys=particles
extern "C" DECOMP_NOINLINE void dDQfromW_140F79AD0(const float* w, const float* q, float* __restrict dq)
{
    dq[0] = 0.5f * (-(w[0] * q[1]) - w[1] * q[2] - w[2] * q[3]);
    dq[1] = 0.5f * ( w[0] * q[0] + w[1] * q[3] - w[2] * q[2]);
    dq[2] = 0.5f * (w[1] * q[0] - w[0] * q[3] + w[2] * q[1]);
    dq[3] = 0.5f * ( w[0] * q[2] - w[1] * q[1] + w[2] * q[0]);
}
} // namespace src_u7

// --- Merged from pt2_build_direction_large.cpp ---
namespace src_u8 {
// Source Engine particles: BuildDirection implementation.

namespace
{
struct Vector
{
    float x, y, z;
};

struct Direction
{
    float magnitude;
    Vector normal;
};
extern "C" volatile Vector g_ZeroDirection_167215060;
extern "C" const float g_One_1415BB7F4;
}

// @decomp va=0x140b38ac0 symbol=BuildDirection_140B38AC0 status=cleaned name=BuildDirection subsys=particles
extern "C" DECOMP_NOINLINE void BuildDirection_140B38AC0(Direction* output, const Vector* input)
{
    const float squared = input->x * input->x + input->y * input->y + input->z * input->z;
    if (squared == 0.0f)
    {
        output->magnitude = 0.0f;
        output->normal.x = g_ZeroDirection_167215060.x;
        output->normal.y = g_ZeroDirection_167215060.y;
        output->normal.z = g_ZeroDirection_167215060.z;
    }
    else
    {
        const float one = g_One_1415BB7F4;
        const float magnitude = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
        output->magnitude = magnitude;
        _ReadWriteBarrier();
        const float inverse = one / magnitude;
        const float x = inverse * input->x;
        const float y = inverse * input->y;
        const float z = inverse * input->z;
        _ReadWriteBarrier();
        output->normal.x = x;
        output->normal.y = y;
        output->normal.z = z;
    }
}
} // namespace src_u8

// --- Merged from pt2_highlight_parameters_large.cpp ---
namespace src_u9 {
// Source Engine particles: SetHighlightParameterA, SetHighlightParameterB, and SetHighlightParameterC implementations.

namespace
{
struct DirtyList
{
    byte reserved[0x40];
    volatile short flags[65536];
};

struct Server
{
    byte reserved[0x78];
    DirtyList* dirty;
};

extern "C" Server* g_Server_14D4EC368;

struct Entity
{
    byte reserved[0x58];
    short index;
    byte padding[0xcfd - 0x5a];
    volatile bool suppressNotifications;


    FORCEINLINE void MarkDirty()
    {
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_Server_14D4EC368->dirty->flags[id], 0x200);
    }
};

struct Highlight
{
    byte reserved[8];
    int index;
    byte padding[0x28 - 0xc];
    Entity* volatile owner;
};

extern "C" void Notify_140B5DFD0(Entity*, int);

template<unsigned Offset>
FORCEINLINE void SetParameter(Highlight* highlight, float value)
{
    ptrdiff_t index = highlight->index;
    Entity* owner = highlight->owner;
    float* values = reinterpret_cast<float*>(reinterpret_cast<byte*>(owner) + Offset);
    if (values[index] != value)
    {
        owner->MarkDirty();
        values[index] = value;
        Entity* target = highlight->owner;
        if (!target->suppressNotifications)
            Notify_140B5DFD0(target, 8);
    }
}
}

// @decomp va=0x140b42670 symbol=SetHighlightParameterA_140B42670 status=cleaned name=SetHighlightParameterA subsys=particles
extern "C" DECOMP_NOINLINE void SetHighlightParameterA_140B42670(Highlight* highlight, float value)
{
    SetParameter<0x1498>(highlight, value);
}

// @decomp va=0x140b426e0 symbol=SetHighlightParameterB_140B426E0 status=cleaned name=SetHighlightParameterB subsys=particles
extern "C" DECOMP_NOINLINE void SetHighlightParameterB_140B426E0(Highlight* highlight, float value)
{
    SetParameter<0x1504>(highlight, value);
}

// @decomp va=0x140b42750 symbol=SetHighlightParameterC_140B42750 status=cleaned name=SetHighlightParameterC subsys=particles
extern "C" DECOMP_NOINLINE void SetHighlightParameterC_140B42750(Highlight* highlight, float value)
{
    SetParameter<0x1528>(highlight, value);
}
} // namespace src_u9

// --- Merged from pt2_line_large.cpp ---
namespace src_u10 {
// Source Engine particles: LineClosestApproach implementation.

namespace
{
struct Vector
{
    float x, y, z;
};

static FORCEINLINE float Dot(const Vector& a, const Vector& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
}

// @decomp va=0x140f70530 symbol=LineClosestApproach_140F70530 status=cleaned name=LineClosestApproach subsys=particles
extern "C" DECOMP_NOINLINE void LineClosestApproach_140F70530(const Vector& pa, const Vector& ua,
    const Vector& pb, const Vector& ub, float* alpha, float* beta)
{
    Vector p = { pb.x - pa.x, pb.y - pa.y, pb.z - pa.z };
    float dot = Dot(ua, ub);
    float q1 = Dot(ua, p);
    float q2 = -Dot(ub, p);
    float d = 1.0f - dot * dot;
    if (d <= 0.0001f)
    {
        *alpha = 0;
        *beta = 0;
    }
    else
    {
        d = 1.0f / d;
        *alpha = (q1 + dot * q2) * d;
        *beta = (dot * q1 + q2) * d;
    }
}
} // namespace src_u10

// --- Merged from pt2_mesh_mass_large.cpp ---
namespace src_u11 {
// Source Engine particles: SetMeshMass implementation.

namespace
{
struct Mass
{
    float mass;
    float reserved[3];
    float center[4];
    float inertia[3][4];
};
extern "C" bool Integrate_140F78790(Mass*, const void*, int, const void*, int);
extern "C" bool CheckMass_140F782F0(const Mass*);
}

// @decomp va=0x140f78eb0 symbol=SetMeshMass_140F78EB0 status=cleaned name=SetMeshMass subsys=particles
extern "C" DECOMP_NOINLINE bool SetMeshMass_140F78EB0(Mass* m, float density, const void* vertices,
    int vertexCount, const void* faces, int faceCount)
{
    if (faceCount <= 0 || density <= 0.0f)
        return false;
    if (!Integrate_140F78790(m, vertices, vertexCount, faces, faceCount))
        return false;
    m->mass *= density;
    m->inertia[0][0] *= density;
    m->inertia[0][1] *= density;
    m->inertia[0][2] *= density;
    m->inertia[1][0] *= density;
    m->inertia[1][1] *= density;
    m->inertia[1][2] *= density;
    m->inertia[2][0] *= density;
    m->inertia[2][1] *= density;
    m->inertia[2][2] *= density;
    CheckMass_140F782F0(m);
    return true;
}
} // namespace src_u11

// --- Merged from pt2_player_bounds_large.cpp ---
namespace src_u12 {
// Source Engine particles: GetPlayerMinBounds, GetPlayerMaxBounds, and CPlayer::vfunc_362 (GetPlayerBoundsHeight) implementations.

namespace
{
struct Vector
{
    float x, y, z;
};

struct Player
{
    byte reserved[0x234];
    volatile unsigned flags;
    byte padding[0x5f08 - 0x238];
    byte* external;
    byte padding2[0x6280 - 0x5f10];
    int type;
    byte padding3[0x65fc - 0x6284];
    Vector mins;
    Vector maxs;
    Vector alternateMins;
    Vector alternateMaxs;
};

extern "C" unsigned g_MinOffset_142387D60;
extern "C" unsigned g_MaxOffset_142387E38;
extern "C" unsigned g_BoundsOffset_1423864AC;
}

// @decomp va=0x140bf76c0 symbol=GetPlayerMinBounds_140BF76C0 status=cleaned name=GetPlayerMinBounds subsys=particles
extern "C" DECOMP_NOINLINE Vector* GetPlayerMinBounds_140BF76C0(Player* player)
{
    if (player->type && player->type != 5)
        return reinterpret_cast<Vector*>(player->external + g_BoundsOffset_1423864AC + g_MinOffset_142387D60);
    if (byte(player->flags >> 1) & 1)
        return &player->alternateMins;
    return &player->mins;
}

// @decomp va=0x140bf7710 symbol=GetPlayerMaxBounds_140BF7710 status=cleaned name=GetPlayerMaxBounds subsys=particles
extern "C" DECOMP_NOINLINE Vector* GetPlayerMaxBounds_140BF7710(Player* player)
{
    if (player->type && player->type != 5)
        return reinterpret_cast<Vector*>(player->external + g_BoundsOffset_1423864AC + g_MaxOffset_142387E38);
    if (byte(player->flags >> 1) & 1)
        return &player->alternateMaxs;
    return &player->maxs;
}

// @decomp va=0x140bf7760 symbol=GetPlayerBoundsHeight_140BF7760 status=cleaned name=CPlayer::vfunc_362 subsys=particles
extern "C" DECOMP_NOINLINE float GetPlayerBoundsHeight_140BF7760(Player* player)
{
    const Vector* maxs;
    const Vector* mins;
    const int type = player->type;
    const unsigned offset = g_BoundsOffset_1423864AC;
    if (type && type != 5)
        maxs = reinterpret_cast<Vector*>(player->external + g_MaxOffset_142387E38 + offset);
    else if (byte(player->flags >> 1) & 1)
        maxs = &player->alternateMaxs;
    else
        maxs = &player->maxs;
    if (type && type != 5)
        mins = reinterpret_cast<Vector*>(player->external + g_MinOffset_142387D60 + offset);
    else if (byte(player->flags >> 1) & 1)
        mins = &player->alternateMins;
    else
        mins = &player->mins;
    const float x = (maxs->x - mins->x) * 0.0f;
    const float y = (maxs->y - mins->y) * 0.0f;
    const float z = maxs->z - mins->z;
    return float(fabs(double(x + y + z)));
}
} // namespace src_u12

// --- Merged from pt2_quaternion_large.cpp ---
namespace src_u13 {
// Source Engine particles: dQtoR implementation.

// @decomp va=0x140f797a0 symbol=dQtoR_140F797A0 status=cleaned name=dQtoR subsys=particles
extern "C" DECOMP_NOINLINE void dQtoR_140F797A0(const float* q, float* matrix)
{
    float xx = 2.0f * q[1] * q[1];
    float yy = 2.0f * q[2] * q[2];
    float zz = 2.0f * q[3] * q[3];

    matrix[0] = 1.0f - yy - zz;
    matrix[1] = 2.0f * (q[1] * q[2] - q[0] * q[3]);
    matrix[2] = 2.0f * (q[1] * q[3] + q[0] * q[2]);

    matrix[4] = 2.0f * (q[1] * q[2] + q[0] * q[3]);
    matrix[5] = 1.0f - xx - zz;
    matrix[6] = 2.0f * (q[2] * q[3] - q[0] * q[1]);

    matrix[8] = 2.0f * (q[1] * q[3] - q[0] * q[2]);
    matrix[9] = 2.0f * (q[2] * q[3] + q[0] * q[1]);
    matrix[10] = 1.0f - xx - yy;
}
} // namespace src_u13

// --- Merged from pt2_rotation_large.cpp ---
namespace src_u14 {
// Source Engine particles: IsRotation implementation.

// @decomp va=0x140f79130 symbol=IsRotation_140F79130 status=cleaned name=IsRotation subsys=particles
extern "C" DECOMP_NOINLINE bool IsRotation_140F79130(const float* m)
{
    float det = (m[4] * m[9] - m[5] * m[8]) * m[2]
              + (m[1] * m[8] - m[0] * m[9]) * m[6]
              + (m[0] * m[5] - m[1] * m[4]) * m[10];
    return float(fabs(double(det - 1.0f))) < 20.0f * FLT_EPSILON &&
        m[3] == 0.0f && m[7] == 0.0f && m[11] == 0.0f;
}
} // namespace src_u14

// --- Merged from pt2_team_visibility_large.cpp ---
namespace src_u15 {
// Source Engine particles: CheckTeamVisibility implementation.

namespace
{
struct Player
{
    byte reserved[0x499];
    bool suppress;
    byte pad[0x594 - 0x49a];
    unsigned team;
    byte reserved2[0xae8 - 0x598];
    u64 groups;
    byte pad2[0x15b4 - 0xaf0];
    float startTime;
    volatile float endTime;
    byte reserved3[0x5b40 - 0x15bc];
    int index;
    byte pad3[0x63f4 - 0x5b44];
    bool matchMode;
};
struct Settings
{
    byte reserved[0x23f8];
    bool sameTeam;
    bool otherTeam;
    bool unassigned;
    bool outsideGroup;
};
struct Server
{
    byte reserved[0x28];
    float time;
};
struct Client
{
    byte reserved[0x10e8];
    int mode;
    byte padding[0x1e10 - 0x10ec];
};
extern "C" Server* g_Server_14D4EC368;
extern "C" Client* g_Clients_165E4B850;
}

// @decomp va=0x140b3d7e0 symbol=CheckTeamVisibility_140B3D7E0 status=cleaned name=CheckTeamVisibility subsys=particles
extern "C" DECOMP_NOINLINE bool CheckTeamVisibility_140B3D7E0(
    const Player* source, const Player* viewer, const Settings* settings, int mode)
{
    if (source->team <= 1)
    {
        if (!settings->unassigned)
            return false;
    }
    else if (viewer->team == source->team)
    {
        if (settings->sameTeam)
            goto checkGroups;
        return false;
    }
    else if (!settings->otherTeam)
    {
        return false;
    }

checkGroups:
    const u64 viewerGroups = static_cast<const volatile Player*>(viewer)->groups;
    if (!(viewerGroups & source->groups))
    {
        if (source->suppress)
            return false;
        const float time = g_Server_14D4EC368->time;
        if (!(time >= source->startTime))
            return false;
        if (!(source->endTime >= time))
            return false;
        if (settings->outsideGroup)
            goto allow;
        return false;
    }

    {
        const int sourceMode = g_Clients_165E4B850[source->index].mode;
        if (sourceMode == 3)
        {
            if (mode != sourceMode)
                return false;
        }
        else if (sourceMode == 4)
        {
            goto allow;
        }
        _ReadWriteBarrier();
        if (mode == 4)
            goto allow;
        if (!source->matchMode)
            return false;
        return sourceMode == mode;
    }
allow:
    return true;
}
} // namespace src_u15
