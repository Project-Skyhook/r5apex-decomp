// Source Engine particles: SIMD 3D vector curve evaluators for particle attributes.
// @decomp-flags /fp:precise
#include "mathlib/vmatrix.h"
#include "particles/control_point_position.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"

#include <cfloat>
#include <emmintrin.h>
#include <pmmintrin.h>

extern "C" const __m128 g_fl4Zero_14130D870;
extern "C" const __m128 g_fl4One_14130D930;
extern "C" const __m128 g_fl4WrapMax_14130D6F0;
extern "C" const __m128 g_fl4LutScale_14131ADA0;
extern "C" const __m128 g_fl4ClampMax_14131AD90;

namespace
{
using ParticleStorage::ParticleCollection;

struct FourVectors
{
    __m128 x;
    __m128 y;
    __m128 z;
};
static_assert(sizeof(FourVectors) == 0x30, "FourVectors size");

struct VectorCurveSegment
{
    float x;
    float y0;
    float y1;
    float y2;
    float s0;
    float s1;
    float s2;
};
static_assert(sizeof(VectorCurveSegment) == 0x1c, "VectorCurveSegment size");

struct VectorCurveOp
{
    u8 pad_00[0x170];
    u8 wrap;                          // +0x170
    u8 pad_171[0x08];
    u8 transformByCP;                 // +0x179
    u8 pad_17a[0x02];
    int outputField;                  // +0x17C
    u8 pad_180[0x04];
    int transformCP;                  // +0x184
    int cpIndex;                      // +0x188
    u8 pad_18c[0x1C];
    float invDuration;                // +0x1A8
    u8 lut[32];                       // +0x1AC
    VectorCurveSegment segments[16];  // +0x1CC
};

static_assert(offsetof(VectorCurveOp, wrap) == 0x170, "wrap offset");
static_assert(offsetof(VectorCurveOp, transformByCP) == 0x179, "transformByCP offset");
static_assert(offsetof(VectorCurveOp, outputField) == 0x17c, "outputField offset");
static_assert(offsetof(VectorCurveOp, transformCP) == 0x184, "transformCP offset");
static_assert(offsetof(VectorCurveOp, cpIndex) == 0x188, "cpIndex offset");
static_assert(offsetof(VectorCurveOp, invDuration) == 0x1a8, "invDuration offset");
static_assert(offsetof(VectorCurveOp, lut) == 0x1ac, "lut offset");
static_assert(offsetof(VectorCurveOp, segments) == 0x1cc, "segments offset");

static inline int ClampCP(int idx, int cpCount)
{
    int maxIdx = cpCount - 1;
    int r = (idx >= maxIdx) ? maxIdx : idx;
    if (r < 0)
        return 0;
    return (idx < maxIdx) ? idx : maxIdx;
}

static FORCEINLINE void EvalSegment3(const VectorCurveOp* op, const VectorCurveSegment* segments, float t, float scaled, float& outX, float& outY, float& outZ)
{
    const u32 lutIdx = static_cast<u32>(static_cast<s64>(scaled)) & 31u;
    const u8 key = op->lut[lutIdx];
    const VectorCurveSegment* seg = segments + key;
    float dx = t - seg->x;
    for (;;)
    {
        const VectorCurveSegment* next = seg + 1;
        float nextDx = t - next->x;
        if (nextDx < 0.0f)
            break;
        dx = nextDx;
        seg = next;
    }
    outX = dx * seg->s0 + seg->y0;
    outY = dx * seg->s1 + seg->y1;
    outZ = dx * seg->s2 + seg->y2;
}

enum class CurveOperation
{
    Set,
    MultiplyInitial,
    AddInitial,
    MultiplyOutput,
    AddOutput
};

template <CurveOperation operation, bool useLife = false>
static FORCEINLINE void VectorCurveEval_Impl(const VectorCurveOp* op, const ParticleCollection* p)
{
    constexpr bool useInitial = operation == CurveOperation::MultiplyInitial || operation == CurveOperation::AddInitial;
    constexpr bool modifyOutput = operation == CurveOperation::MultiplyOutput || operation == CurveOperation::AddOutput;
    int field = op->outputField;
    if (!useLife && modifyOutput)
        field = IndexOps::ThroughCarry(field);
    size_t ctStride = p->strides[8] >> 2;
    size_t lifeStride = useLife ? p->strides[1] >> 2 : 0;
    const __m128* ctPtr = reinterpret_cast<const __m128*>(p->attributes[8]);
    const float* lifePtr = useLife ? reinterpret_cast<const float*>(p->attributes[1]) : nullptr;
    __m128 cpVal = g_fl4Zero_14130D870;
    size_t outStride = p->strides[field] / 12;
    FourVectors* outPtr = reinterpret_cast<FourVectors*>(p->attributes[field]);
    const size_t initStride = useInitial ? outStride : 0;
    const FourVectors* initPtr = useInitial ? outPtr : nullptr;
    __m128 curTime = _mm_set1_ps(p->time);
    __m128 invDur = _mm_set1_ps(op->invDuration);

    int cpIdx = op->cpIndex;
    bool useCP = (cpIdx >= 0);
    if (useCP)
    {
        int c = ClampCP(cpIdx, p->count);
        cpVal = _mm_set1_ps(p->points[c].position.x);
    }

    u8 wrap = op->wrap;
    const VectorCurveSegment* segments = PointerOps::ThroughCarry(op->segments);
    int count = p->blocks;
    if (useLife)
        count = IndexOps::ThroughCarry(count);
    do
    {
        const __m128 zeroBound = _mm_setzero_ps();
        __m128 age;
        if (useCP)
        {
            age = cpVal;
        }
        else
        {
            const __m128* prev = ctPtr;
            ctPtr += ctStride;
            age = _mm_sub_ps(curTime, *prev);
        }

        if (useLife)
        {
            const float* life = lifePtr;
            lifePtr += 4 * lifeStride;
            age = _mm_div_ps(age, _mm_add_ps(_mm_loadu_ps(life), _mm_set1_ps(FLT_EPSILON)));
        }

        __m128 sampleTime;
        __m128 scaled;
        __m128 t = _mm_max_ps(_mm_mul_ps(age, invDur), g_fl4Zero_14130D870);
        if (wrap)
        {
            t = _mm_min_ps(t, g_fl4WrapMax_14130D6F0);
            __m128i ti = _mm_cvttps_epi32(t);
            sampleTime = _mm_sub_ps(t, _mm_cvtepi32_ps(ti));
        }
        else
        {
            sampleTime = _mm_min_ps(t, g_fl4One_14130D930);
        }
        scaled = _mm_mul_ps(sampleTime, g_fl4LutScale_14131ADA0);

        FourVectors out;
        for (unsigned lane = 0; lane < 4; ++lane)
            EvalSegment3(op, segments, sampleTime.m128_f32[lane], scaled.m128_f32[lane], out.x.m128_f32[lane], out.y.m128_f32[lane], out.z.m128_f32[lane]);

        if (operation == CurveOperation::MultiplyInitial)
        {
            out.x = _mm_mul_ps(out.x, initPtr->x);
            out.y = _mm_mul_ps(out.y, initPtr->y);
            out.z = _mm_mul_ps(out.z, initPtr->z);
        }
        else if (operation == CurveOperation::AddInitial)
        {
            out.x = _mm_add_ps(out.x, initPtr->x);
            out.y = _mm_add_ps(out.y, initPtr->y);
            out.z = _mm_add_ps(out.z, initPtr->z);
        }
        else if (operation == CurveOperation::MultiplyOutput)
        {
            out.x = _mm_mul_ps(out.x, outPtr->x);
            out.y = _mm_mul_ps(out.y, outPtr->y);
            out.z = _mm_mul_ps(out.z, outPtr->z);
        }
        else if (operation == CurveOperation::AddOutput)
        {
            out.x = _mm_add_ps(out.x, outPtr->x);
            out.y = _mm_add_ps(out.y, outPtr->y);
            out.z = _mm_add_ps(out.z, outPtr->z);
        }
        if (useInitial)
            initPtr += initStride;
        __m128 vx = out.x;
        __m128 vy = out.y;
        __m128 vz = out.z;
        __m128 clampMin = _mm_sub_ps(zeroBound, g_fl4ClampMax_14131AD90);
        __m128 clampMax = g_fl4ClampMax_14131AD90;
        vx = _mm_max_ps(clampMin, _mm_min_ps(clampMax, vx));
        vy = _mm_max_ps(clampMin, _mm_min_ps(clampMax, vy));
        vz = _mm_max_ps(clampMin, _mm_min_ps(clampMax, vz));

        if (op->transformByCP)
        {
            matrix3x4_t mat;
            GetControlPointTransform_140B18020(p, op->transformCP, &mat);
            __m128 r0 = _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(mat.m_flMatVal[0])));
            __m128 r1 = _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(mat.m_flMatVal[1])));
            __m128 r2 = _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(mat.m_flMatVal[2])));
            __m128 nx = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r0, r0, 0x55), vy),
                                                         _mm_mul_ps(_mm_shuffle_ps(r0, r0, 0x00), vx)),
                                              _mm_mul_ps(_mm_shuffle_ps(r0, r0, 0xaa), vz)),
                                   _mm_set1_ps(mat.m_flMatVal[0][3]));
            __m128 ny = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(vy, _mm_shuffle_ps(r1, r1, 0x55)),
                                                         _mm_mul_ps(_mm_shuffle_ps(r1, r1, 0x00), vx)),
                                              _mm_mul_ps(_mm_shuffle_ps(r1, r1, 0xaa), vz)),
                                   _mm_set1_ps(mat.m_flMatVal[1][3]));
            __m128 nz = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vz, _mm_shuffle_ps(r2, r2, 0xaa)),
                                              _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r2, r2, 0x00), vx),
                                                         _mm_mul_ps(_mm_shuffle_ps(r2, r2, 0x55), vy))),
                                   _mm_set1_ps(mat.m_flMatVal[2][3]));
            vx = nx;
            vy = ny;
            vz = nz;
        }

        _mm_storeu_ps(outPtr->x.m128_f32, vx);
        _mm_storeu_ps(outPtr->y.m128_f32, vy);
        _mm_storeu_ps(outPtr->z.m128_f32, vz);
        outPtr += outStride;
    } while (--count != 0);
}
}

// @decomp va=0x140aecb80 symbol=VectorCurveEval_Set status=cleaned name=VectorCurveEval_Set subsys=particles
extern "C" void VectorCurveEval_Set(const VectorCurveOp* op, const ParticleCollection* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::Set>(op, particles);
}

// @decomp va=0x140aed110 symbol=VectorCurveEval_MulInit status=cleaned name=VectorCurveEval_MulInit subsys=particles
extern "C" void VectorCurveEval_MulInit(const VectorCurveOp* op, const ParticleCollection* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::MultiplyInitial>(op, particles);
}

// @decomp va=0x140aed6c0 symbol=VectorCurveEval_AddInit status=cleaned name=VectorCurveEval_AddInit subsys=particles
extern "C" void VectorCurveEval_AddInit(const VectorCurveOp* op, const ParticleCollection* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::AddInitial>(op, particles);
}

// @decomp va=0x140aedc70 symbol=VectorCurveEval_MulOut status=cleaned name=VectorCurveEval_MulOut subsys=particles
extern "C" void VectorCurveEval_MulOut(const VectorCurveOp* op, const ParticleCollection* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::MultiplyOutput>(op, particles);
}

// @decomp va=0x140aee210 symbol=VectorCurveEval_AddOut status=cleaned name=VectorCurveEval_AddOut subsys=particles
extern "C" void VectorCurveEval_AddOut(const VectorCurveOp* op, const ParticleCollection* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::AddOutput>(op, particles);
}

// @decomp va=0x140aef960 symbol=VectorCurveEval_Life_MulOut status=cleaned name=VectorCurveEval_Life_MulOut subsys=particles
extern "C" void VectorCurveEval_Life_MulOut(const VectorCurveOp* op, const ParticleCollection* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::MultiplyOutput, true>(op, particles);
}

// @decomp va=0x140aeff30 symbol=VectorCurveEval_Life_AddOut status=cleaned name=VectorCurveEval_Life_AddOut subsys=particles
extern "C" void VectorCurveEval_Life_AddOut(const VectorCurveOp* op, const ParticleCollection* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::AddOutput, true>(op, particles);
}

// @decomp va=0x140aeed80 symbol=VectorCurveEval_Life_MulInit status=cleaned name=VectorCurveEval_Life_MulInit subsys=particles
extern "C" void VectorCurveEval_Life_MulInit(const VectorCurveOp* op, const ParticleCollection* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::MultiplyInitial, true>(op, particles);
}

// @decomp va=0x140aef370 symbol=VectorCurveEval_Life_AddInit status=cleaned name=VectorCurveEval_Life_AddInit subsys=particles
extern "C" void VectorCurveEval_Life_AddInit(const VectorCurveOp* op, const ParticleCollection* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::AddInitial, true>(op, particles);
}

// @decomp va=0x140aee7b0 symbol=VectorCurveEval_Life_Set status=cleaned name=VectorCurveEval_Life_Set subsys=particles
extern "C" void VectorCurveEval_Life_Set(const VectorCurveOp* op, const ParticleCollection* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::Set, true>(op, particles);
}
