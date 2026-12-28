#include "tier0/platform.h"
#include <utility>

#include <emmintrin.h>

struct RenderRecord
{
    u32 header[3];
    u8 flag;
    u32 values[68];
};

// Preserve scalar access order instead of letting MSVC form a vectorized copy.
template<size_t... I>
static DECOMP_FORCEINLINE void CopyWords(volatile u32* dst, const volatile u32* src, std::index_sequence<I...>)
{
    int unused[] = { (dst[I] = src[I], 0)... };
}

// @decomp va=0x1403cb1d0 symbol=RenderRecord_Assign status=matched name=RenderRecord_Assign subsys=rendering
extern "C" DECOMP_NOINLINE RenderRecord* RenderRecord_Assign(RenderRecord* dst, const RenderRecord* src)
{
    CopyWords(dst->header, src->header, std::make_index_sequence<3>{});
    dst->flag = src->flag;
    CopyWords(dst->values, src->values, std::make_index_sequence<68>{});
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

// @decomp va=0x1403caf40 symbol=RenderBlockRecord_Assign status=matched name=RenderBlockRecord_Assign subsys=rendering
extern "C" DECOMP_NOINLINE RenderBlockRecord* RenderBlockRecord_Assign(RenderBlockRecord* dst, const RenderBlockRecord* src)
{
    _mm_store_sd(&dst->value, _mm_load_sd(&src->value));
    dst->field = src->field;
    dst->flag = src->flag;
    CopyBlock(dst->first[0], src->first[0]);
    CopyBlock(dst->first[1], src->first[1]);
    CopyBlock(dst->first[2], src->first[2]);
    CopyWords(dst->middle, src->middle, std::make_index_sequence<32>{});
    CopyBlock(dst->last[0], src->last[0]);
    CopyBlock(dst->last[1], src->last[1]);
    CopyBlock(dst->last[2], src->last[2]);
    CopyWords(dst->tail, src->tail, std::make_index_sequence<12>{});
    return dst;
}
