#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise

#include <emmintrin.h>

extern "C" const __m128 g_fl4Zero_14130D870;
extern "C" const __m128 g_fl4One_14130D930;
extern "C" const __m128 g_fl4WrapMax_14130D6F0;
extern "C" const __m128 g_fl4LutScale_14131ADA0;
extern "C" const __m128 g_fl4ClampMax_14131AD90;

namespace
{
struct CurveSegment
{
    float x;
    float y;
    float slope;
};

struct ParticleControlPoint
{
    float value;
    u8 pad[0x6C];
};

struct CurveParticles
{
    u8 pad_00[0x4C];
    int count;                  // +0x4C
    float curTime;              // +0x50
    u8 pad_54[0xF8];
    int cpCount;                // +0x14C
    ParticleControlPoint *cps;  // +0x150
    u8 pad_158[0xD0];
    __m128 *attrPtrs[25];       // +0x228
    size_t attrStrides[25];     // +0x2F0
    const __m128* initPtrs[25]; // +0x3B8
    size_t initStrides[25];     // +0x480
};

struct CurveOp
{
    u8 pad_00[0xF0];
    u8 wrap;                    // +0xF0
    u8 pad_F1[0x0B];
    int outputField;            // +0xFC
    u8 pad_100[0x04];
    int cpIndex;                // +0x104
    u8 pad_108[0x0C];
    float invDuration;          // +0x114
    u8 lut[32];                 // +0x118
    CurveSegment segments[16];  // +0x138
};

static_assert(offsetof(CurveParticles, attrPtrs) == 0x228, "Attribute stream offset");
static_assert(sizeof(CurveSegment) == 0xc, "Curve segment stride");
static_assert(offsetof(CurveParticles, initPtrs) == 0x3b8, "Initial stream offset");
static_assert(offsetof(CurveOp, segments) == 0x138, "Curve segments offset");

struct CurveScratch
{
    __m128 t;
    __m128 out;
    __m128 scaled;
};

static inline int ClampCP(int idx, int cpCount)
{
    int maxIdx = cpCount - 1;
    int r = (idx >= maxIdx) ? maxIdx : idx;
    if (r < 0)
        return 0;
    return (idx < maxIdx) ? idx : maxIdx;
}

static inline float EvalSegment(const CurveOp* op, float t, float scaled)
{
    const u32 lutIdx = static_cast<u32>(static_cast<s64>(scaled)) & 31u;
    const u8 key = op->lut[lutIdx];
    // Each lookup must leave a following segment past the sample time.
    const auto* segments = op->segments;
    float dx = t - segments[key].x;
    const CurveSegment* seg = segments + key;
    for (;;)
    {
        const CurveSegment* next = seg + 1;
        float nextDx = t - next->x;
        if (nextDx < 0.0f)
            break;
        dx = nextDx;
        seg = next;
    }
    return dx * seg->slope + seg->y;
}

enum class CurveOperation
{
    Set,
    MultiplyInitial,
    AddInitial,
    MultiplyOutput,
    AddOutput
};

template <CurveOperation operation, bool useLife>
static FORCEINLINE void CurveEval_Impl(const CurveOp* op, const CurveParticles* p)
{
    constexpr bool useInitial = operation == CurveOperation::MultiplyInitial || operation == CurveOperation::AddInitial;
    int field = op->outputField;
    int cpIdx = op->cpIndex;
    __m128 cpVal = g_fl4Zero_14130D870;
    size_t ctStride = p->attrStrides[8] >> 2;
    size_t lifeStride = useLife ? (p->attrStrides[1] >> 2) : 0;
    size_t outStride = p->attrStrides[field] >> 2;
    size_t initStride = useInitial ? (p->initStrides[field] >> 2) : 0;
    const __m128* ctPtr = p->attrPtrs[8];
    const __m128* lifePtr = useLife ? p->attrPtrs[1] : nullptr;
    __m128* outPtr = p->attrPtrs[field];
    const __m128* initPtr = useInitial ? p->initPtrs[field] : nullptr;
    __m128 curTime = _mm_set1_ps(p->curTime);
    __m128 invDur = _mm_set1_ps(op->invDuration);
    const __m128 kZero = g_fl4Zero_14130D870;

    bool useCP = (cpIdx >= 0);
    if (useCP)
    {
        int c = ClampCP(cpIdx, p->cpCount);
        cpVal = _mm_set1_ps(p->cps[c].value);
    }

    const __m128 kOne = g_fl4One_14130D930;
    u8 wrap = op->wrap;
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

        if (useLife)
        {
            const __m128* prevL = lifePtr;
            lifePtr += lifeStride;
            age = _mm_div_ps(age, _mm_add_ps(_mm_set1_ps(1.1920928955078125e-07f), *prevL));
        }

        if (useLife && useInitial)
            count = IndexOps::ThroughCarry(count);

        CurveScratch s;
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

        for (unsigned lane = 0; lane < 4; ++lane)
            s.out.m128_f32[lane] = EvalSegment(op, s.t.m128_f32[lane], s.scaled.m128_f32[lane]);

        __m128 val = s.out;
        if (operation == CurveOperation::MultiplyInitial)
        {
            val = _mm_mul_ps(*initPtr, val);
            initPtr += initStride;
        }
        else if (operation == CurveOperation::AddInitial)
        {
            val = _mm_add_ps(*initPtr, val);
            initPtr += initStride;
        }
        else if (operation == CurveOperation::MultiplyOutput)
        {
            val = _mm_mul_ps(*outPtr, val);
        }
        else if (operation == CurveOperation::AddOutput)
        {
            val = _mm_add_ps(*outPtr, val);
        }

        __m128 clamped = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), g_fl4ClampMax_14131AD90), _mm_min_ps(g_fl4ClampMax_14131AD90, val));
        _mm_storeu_ps(outPtr->m128_f32, clamped);
        if ((unsigned)field == 7)
        {
            __m128 r = _mm_max_ps(kZero, _mm_min_ps(kOne, clamped));
            if (!useLife)
                _mm_storeu_ps(PointerOps::ThroughSimd(outPtr)->m128_f32, r);
            else if (operation == CurveOperation::Set)
                *PointerOps::ThroughCarry(outPtr) = r;
            else
                *outPtr = r;
        }

        outPtr += outStride;
    } while (--count != 0);
}
}

// @decomp va=0x140af0870 symbol=CurveEval_Set status=cleaned name=CurveEval_Set subsys=particles
extern "C" void CurveEval_Set(const CurveOp* op, const CurveParticles* particles)
{
    CurveEval_Impl<CurveOperation::Set, false>(op, particles);
}

// @decomp va=0x140af0c00 symbol=CurveEval_MulInit status=cleaned name=CurveEval_MulInit subsys=particles
extern "C" void CurveEval_MulInit(const CurveOp* op, const CurveParticles* particles)
{
    CurveEval_Impl<CurveOperation::MultiplyInitial, false>(op, PointerOps::ThroughCarry(particles));
}

// @decomp va=0x140af0fa0 symbol=CurveEval_AddInit status=cleaned name=CurveEval_AddInit subsys=particles
extern "C" void CurveEval_AddInit(const CurveOp* op, const CurveParticles* particles)
{
    CurveEval_Impl<CurveOperation::AddInitial, false>(op, PointerOps::ThroughCarry(particles));
}

// @decomp va=0x140af1340 symbol=CurveEval_MulOut status=cleaned name=CurveEval_MulOut subsys=particles
extern "C" void CurveEval_MulOut(const CurveOp* op, const CurveParticles* particles)
{
    CurveEval_Impl<CurveOperation::MultiplyOutput, false>(op, PointerOps::ThroughCarry(particles));
}

// @decomp va=0x140af16e0 symbol=CurveEval_AddOut status=cleaned name=CurveEval_AddOut subsys=particles
extern "C" void CurveEval_AddOut(const CurveOp* op, const CurveParticles* particles)
{
    CurveEval_Impl<CurveOperation::AddOutput, false>(op, PointerOps::ThroughCarry(particles));
}

// @decomp va=0x140af1a80 symbol=CurveEval_Life_Set status=cleaned name=CurveEval_Life_Set subsys=particles
extern "C" void CurveEval_Life_Set(const CurveOp* op, const CurveParticles* particles)
{
    CurveEval_Impl<CurveOperation::Set, true>(op, PointerOps::ThroughSimd(particles));
}

// @decomp va=0x140af1e60 symbol=CurveEval_Life_MulInit status=cleaned name=CurveEval_Life_MulInit subsys=particles
extern "C" void CurveEval_Life_MulInit(const CurveOp* op, const CurveParticles* particles)
{
    CurveEval_Impl<CurveOperation::MultiplyInitial, true>(op, PointerOps::ThroughCarry(particles));
}

// @decomp va=0x140af2260 symbol=CurveEval_Life_AddInit status=cleaned name=CurveEval_Life_AddInit subsys=particles
extern "C" void CurveEval_Life_AddInit(const CurveOp* op, const CurveParticles* particles)
{
    CurveEval_Impl<CurveOperation::AddInitial, true>(op, PointerOps::ThroughCarry(particles));
}

// @decomp va=0x140af2660 symbol=CurveEval_Life_MulOut status=cleaned name=CurveEval_Life_MulOut subsys=particles
extern "C" void CurveEval_Life_MulOut(const CurveOp* op, const CurveParticles* particles)
{
    CurveEval_Impl<CurveOperation::MultiplyOutput, true>(PointerOps::ThroughCarry(op), PointerOps::ThroughCarry(particles));
}

// @decomp va=0x140af2a40 symbol=CurveEval_Life_AddOut status=cleaned name=CurveEval_Life_AddOut subsys=particles
extern "C" void CurveEval_Life_AddOut(const CurveOp* op, const CurveParticles* particles)
{
    CurveEval_Impl<CurveOperation::AddOutput, true>(PointerOps::ThroughCarry(op), PointerOps::ThroughCarry(particles));
}
