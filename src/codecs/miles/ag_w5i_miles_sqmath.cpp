// @decomp-flags /fp:precise
// Squirrel math library bindings (asin, acos, min, max).
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct SQVal
{
    u32 type;
    u32 pad;
    union
    {
        f32 f;
        s32 i;
        u64 raw;
    };
};
static_assert(sizeof(SQVal) == 16, "SQVal size");

struct SQVM
{
    u8 pad_00[0x58];
    SQVal* stackbase;
};

static FORCEINLINE f32 ReadFloatArg(SQVal* base, s32 idx)
{
    if (base[idx].type == 0x5000004u)
        return base[idx].f;
    return static_cast<f32>(base[idx].i);
}

static FORCEINLINE f32 ClampVal(f32 x, f32 lo, f32 hi)
{
    f32 r = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(x), _mm_set_ss(lo)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(r), _mm_set_ss(hi)));
}

extern "C"
{
    void SQ_PushFloat_141061DA0(SQVM* vm, f32 v);
    s32 Miles_RaiseError_1410651E0(SQVM* vm, const char* msg);
    f32 asinf(f32 x);
    f32 acosf(f32 x);
}
} // namespace

// @decomp va=0x14105d3d0 size=138 symbol=SQ_MathAsin_14105D3D0 status=cleaned name=sub_14105d3d0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_MathAsin_14105D3D0(SQVM* vm)
{
    f32 x = ReadFloatArg(vm->stackbase, 1);
    f32 sq = x * x;
    if (sq > 1.0f)
    {
        if (sq > 1.1f)
            return Miles_RaiseError_1410651E0(vm, "Arc sine of a number outside [-1, 1] is not defined");
        x = ClampVal(x, -1.0f, 1.0f);
    }
    SQ_PushFloat_141061DA0(vm, asinf(x));
    return 1;
}

// @decomp va=0x14105d460 size=138 symbol=SQ_MathAcos_14105D460 status=cleaned name=sub_14105d460 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_MathAcos_14105D460(SQVM* vm)
{
    f32 x = ReadFloatArg(vm->stackbase, 1);
    f32 sq = x * x;
    if (sq > 1.0f)
    {
        if (sq > 1.1f)
            return Miles_RaiseError_1410651E0(vm, "Arc cosine of a number outside [-1, 1] is not defined");
        x = ClampVal(x, -1.0f, 1.0f);
    }
    SQ_PushFloat_141061DA0(vm, acosf(x));
    return 1;
}

// @decomp va=0x14105cf30 size=79 symbol=SQ_MathMin_14105CF30 status=cleaned name=sub_14105cf30 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_MathMin_14105CF30(SQVM* vm)
{
    f32 a = ReadFloatArg(vm->stackbase, 1);
    f32 b = ReadFloatArg(vm->stackbase, 2);
    f32 r = a;
    if (!(b > a))
        r = b;
    SQ_PushFloat_141061DA0(vm, r);
    return 1;
}

// @decomp va=0x14105cf80 size=79 symbol=SQ_MathMax_14105CF80 status=cleaned name=sub_14105cf80 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE s32 SQ_MathMax_14105CF80(SQVM* vm)
{
    f32 a = ReadFloatArg(vm->stackbase, 1);
    f32 b = ReadFloatArg(vm->stackbase, 2);
    f32 r = a;
    if (!(a > b))
        r = b;
    SQ_PushFloat_141061DA0(vm, r);
    return 1;
}
