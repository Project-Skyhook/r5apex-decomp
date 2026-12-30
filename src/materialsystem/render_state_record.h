#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace QueuedRenderBlock
{
template<size_t Count>
static FORCEINLINE void CopyWords(volatile u32* dst, const volatile u32* src)
{
    if (Count > 1)
        CopyWords<Count - 1>(dst, src);
    dst[Count - 1] = src[Count - 1];
}

template<> FORCEINLINE void CopyWords<0>(volatile u32*, const volatile u32*) {}

struct RenderRecord
{
    u32 header[3];
    u8 flag;
    u32 values[68];
};

// Copy each field in order, leaving alignment padding intact.
static FORCEINLINE RenderRecord* AssignRecord(RenderRecord* dst, const RenderRecord* src)
{
    CopyWords<3>(dst->header, src->header);
    dst->flag = src->flag;
    CopyWords<68>(dst->values, src->values);
    return dst;
}

struct RenderBlock
{
    double value;
    u32 low, high;
};

struct RenderBlockRecord
{
    double value;
    u32 field;
    u8 flag;
    RenderBlock first[3];
    u32 middle[32];
    RenderBlock last[3];
    u32 tail[12];
};

static DECOMP_FORCEINLINE void CopyBlock(RenderBlock& dst, const RenderBlock& src)
{
    _mm_store_sd(&dst.value, _mm_load_sd(&src.value));
    dst.low = src.low;
    dst.high = src.high;
}

static FORCEINLINE RenderBlockRecord* AssignBlock(RenderBlockRecord* dst, const RenderBlockRecord* src)
{
    _mm_store_sd(&dst->value, _mm_load_sd(&src->value));
    dst->field = src->field;
    dst->flag = src->flag;
    CopyBlock(dst->first[0], src->first[0]);
    CopyBlock(dst->first[1], src->first[1]);
    CopyBlock(dst->first[2], src->first[2]);
    CopyWords<32>(dst->middle, src->middle);
    CopyBlock(dst->last[0], src->last[0]);
    CopyBlock(dst->last[1], src->last[1]);
    CopyBlock(dst->last[2], src->last[2]);
    CopyWords<12>(dst->tail, src->tail);
    return dst;
}
}
