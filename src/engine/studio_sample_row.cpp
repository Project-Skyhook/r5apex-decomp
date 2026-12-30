#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct StudioSampleTable
{
    float vals[4];
    s32 stride;
    u32 offsets[1];
};

struct StudioSampleRow
{
    s16 offs[4];
};

extern "C" void DecodeSample_1401C93C0(int, const void*, float, float*);
}

// @decomp va=0x1401caed0 symbol=Studio_EvalSampleRow status=cleaned name=Studio_EvalSampleRow subsys=engine_core
extern "C" DECOMP_NOINLINE void Studio_EvalSampleRow(const StudioSampleTable* tbl, s32 idx, float* outVec, float* outW)
{
    u64 rowIndex;
    _addcarry_u64(0, idx / tbl->stride, 0, &rowIndex);
    s32 rem = idx % tbl->stride;
    const StudioSampleRow* row = reinterpret_cast<const StudioSampleRow*>(reinterpret_cast<const byte*>(tbl) + tbl->offsets[static_cast<s64>(rowIndex)]);
    for (s32 i = 0; i < 3; ++i)
    {
        s16 off = row->offs[i];
        const u8* p = off > 0 ? reinterpret_cast<const byte*>(row) + off : nullptr;
        if (p)
            DecodeSample_1401C93C0(rem, p, tbl->vals[i], &outVec[i]);
        else
            outVec[i] = 0.0f;
    }
    s16 offW = row->offs[3];
    const byte* w = offW > 0 ? reinterpret_cast<const byte*>(row) + offW : nullptr;
    if (w)
        DecodeSample_1401C93C0(rem, w, tbl->vals[3], outW);
    else
        *outW = 0.0f;
}
