// Source Engine particles: SIMD 3D vector curve evaluators for particle attributes.
// @decomp-flags /fp:precise
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"

#include <emmintrin.h>
#include <pmmintrin.h>

extern "C" const __m128 g_fl4Zero_14130D870;
extern "C" const __m128 g_fl4One_14130D930;
extern "C" const __m128 g_fl4WrapMax_14130D6F0;
extern "C" const __m128 g_fl4LutScale_14131ADA0;
extern "C" const __m128 g_fl4ClampMax_14131AD90;

namespace
{
struct Matrix3x4
{
    float m[3][4];
};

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

struct ParticleControlPoint
{
    float value;
    u8 pad[0x6C];
};

struct CurveParticles
{
    u8 pad_00[0x4C];
    int count;                   // +0x4C
    float curTime;               // +0x50
    u8 pad_54[0xF8];
    int cpCount;                 // +0x14C
    ParticleControlPoint* cps;   // +0x150
    u8 pad_158[0xD0];
    __m128* attrPtrs[25];        // +0x228
    size_t attrStrides[25];      // +0x2F0
    const __m128* initPtrs[25];  // +0x3B8
    size_t initStrides[25];      // +0x480
};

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

extern "C" void GetControlPointTransform_140B18020(const CurveParticles* self, int index, Matrix3x4* out);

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
    AddInitial
};

struct VectorCurveScratch
{
    __m128 t;
    __m128 scaled;
};

static FORCEINLINE const __m128* GetM128AttributePtr(const CurveParticles* p, int attr, size_t* stride)
{
    *stride = p->attrStrides[attr] >> 2;
    return p->attrPtrs[attr];
}

static FORCEINLINE FourVectors* Get4VAttributePtrForWrite(const CurveParticles* p, int attr, size_t* stride)
{
    *stride = p->attrStrides[attr] / 12;
    return reinterpret_cast<FourVectors*>(p->attrPtrs[attr]);
}

template <CurveOperation operation>
static FORCEINLINE void VectorCurveEval_Impl(const VectorCurveOp* op, const CurveParticles* p)
{
    constexpr bool useInitial = operation == CurveOperation::MultiplyInitial || operation == CurveOperation::AddInitial;
    int field = op->outputField;
    size_t ctStride;
    const __m128* ctPtr = GetM128AttributePtr(p, 8, &ctStride);
    size_t outStride;
    FourVectors* outPtr = Get4VAttributePtrForWrite(p, field, &outStride);
    size_t initStride = 0;
    const FourVectors* initPtr = useInitial ? Get4VAttributePtrForWrite(p, field, &initStride) : nullptr;
    __m128 cpVal = g_fl4Zero_14130D870;
    __m128 curTime = _mm_set1_ps(p->curTime);
    __m128 invDur = _mm_set1_ps(op->invDuration);

    int cpIdx = op->cpIndex;
    bool useCP = (cpIdx >= 0);
    if (useCP)
    {
        int c = ClampCP(cpIdx, p->cpCount);
        cpVal = _mm_set1_ps(p->cps[c].value);
    }

    u8 wrap = op->wrap;
    const VectorCurveSegment* segments = PointerOps::ThroughCarry(op->segments);
    int count = p->count;
    do
    {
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

        VectorCurveScratch s;
        __m128 t = _mm_max_ps(_mm_mul_ps(age, invDur), g_fl4Zero_14130D870);
        if (wrap)
        {
            t = _mm_min_ps(t, g_fl4WrapMax_14130D6F0);
            __m128i ti = _mm_cvttps_epi32(t);
            s.t = _mm_sub_ps(t, _mm_cvtepi32_ps(ti));
        }
        else
        {
            s.t = _mm_min_ps(t, g_fl4One_14130D930);
        }
        s.scaled = _mm_mul_ps(s.t, g_fl4LutScale_14131ADA0);

        FourVectors out;
        for (unsigned lane = 0; lane < 4; ++lane)
            EvalSegment3(op, segments, s.t.m128_f32[lane], s.scaled.m128_f32[lane], out.x.m128_f32[lane], out.y.m128_f32[lane], out.z.m128_f32[lane]);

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
        if (useInitial)
            initPtr += initStride;
        __m128 vx = out.x;
        __m128 vy = out.y;
        __m128 vz = out.z;
        __m128 clampMax = g_fl4ClampMax_14131AD90;
        __m128 clampMin = _mm_sub_ps(_mm_setzero_ps(), clampMax);
        vx = _mm_max_ps(clampMin, _mm_min_ps(clampMax, vx));
        vy = _mm_max_ps(clampMin, _mm_min_ps(clampMax, vy));
        vz = _mm_max_ps(clampMin, _mm_min_ps(clampMax, vz));

        if (op->transformByCP)
        {
            Matrix3x4 mat;
            GetControlPointTransform_140B18020(p, op->transformCP, &mat);
            __m128 r0 = _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(mat.m[0])));
            __m128 r1 = _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(mat.m[1])));
            __m128 r2 = _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(mat.m[2])));
            __m128 nx = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r0, r0, 0x55), vy),
                                                         _mm_mul_ps(_mm_shuffle_ps(r0, r0, 0x00), vx)),
                                              _mm_mul_ps(_mm_shuffle_ps(r0, r0, 0xaa), vz)),
                                   _mm_set1_ps(mat.m[0][3]));
            __m128 ny = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(vy, _mm_shuffle_ps(r1, r1, 0x55)),
                                                         _mm_mul_ps(_mm_shuffle_ps(r1, r1, 0x00), vx)),
                                              _mm_mul_ps(_mm_shuffle_ps(r1, r1, 0xaa), vz)),
                                   _mm_set1_ps(mat.m[1][3]));
            __m128 nz = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vz, _mm_shuffle_ps(r2, r2, 0xaa)),
                                              _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r2, r2, 0x00), vx),
                                                         _mm_mul_ps(_mm_shuffle_ps(r2, r2, 0x55), vy))),
                                   _mm_set1_ps(mat.m[2][3]));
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
extern "C" void VectorCurveEval_Set(const VectorCurveOp* op, const CurveParticles* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::Set>(op, particles);
}

// @decomp va=0x140aed110 symbol=VectorCurveEval_MulInit status=cleaned name=VectorCurveEval_MulInit subsys=particles
extern "C" void VectorCurveEval_MulInit(const VectorCurveOp* op, const CurveParticles* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::MultiplyInitial>(op, particles);
}

// @decomp va=0x140aed6c0 symbol=VectorCurveEval_AddInit status=cleaned name=VectorCurveEval_AddInit subsys=particles
extern "C" void VectorCurveEval_AddInit(const VectorCurveOp* op, const CurveParticles* particles, float strength, void* context)
{
    VectorCurveEval_Impl<CurveOperation::AddInitial>(op, particles);
}
