// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

struct SeqPathOp
{
    u8  pad_00[0x74];
    s32 f74, f78, f7c, f80, f84;
    u8  pad_88[0x14];
    s32 f9c, fa0, fa4, fa8, fac;
};

// @decomp va=0x140adee00 symbol=C_OP_MaintainSequentialPath_vfunc_1 status=cleaned name=C_OP_MaintainSequentialPath::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_MaintainSequentialPath_vfunc_1(SeqPathOp* op)
{
    const s32 upper = 63;
    const s32 count = op->f74;
    const s32 initial = op->f78;
    op->fa8 = count;
    op->fa0 = op->f7c;
    op->fa4 = op->f80;
    op->fac = op->f84;
    op->f9c = initial;
    s32 first;
    if (initial <= upper && _mm_cvtsi128_si32(_mm_cvtsi32_si128(initial)) < 0)
    {
        first = 0;
    }
    else
        first = _mm_cvtsi128_si32(_mm_cvtsi32_si128(initial)) > upper ? upper : _mm_cvtsi128_si32(_mm_cvtsi32_si128(initial));
    op->f9c = first;
    _ReadBarrier();
    const s32 last = op->fa0;
    if (last <= upper)
    {
        if (last < 0)
        {
            op->fa0 = 0;
            return;
        }
        _ReadBarrier();
        op->fa0 = last;
        return;
    }
    op->fa0 = upper;
}
