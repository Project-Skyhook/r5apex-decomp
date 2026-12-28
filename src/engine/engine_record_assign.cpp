// @decomp-flags /volatile:iso /d2SSAOptimizer-
#include "tier0/platform.h"
#include <utility>

namespace
{
struct FixedList
{
    volatile u64 entries[64];
    volatile s64 size;
};

struct EngineRecord
{
    u32 header[7];
    u64 tag;
    FixedList list;
    u64 values[64];
};

template<typename T, size_t... I>
static FORCEINLINE void CopyFields(volatile T* dst, const volatile T* src, std::index_sequence<I...>)
{
    int unused[] = { (dst[I] = src[I], 0)... };
}
}

// @decomp va=0x140244650 symbol=EngineRecord_Assign status=matched name=sub_140244650 subsys=engine_core
extern "C" DECOMP_NOINLINE EngineRecord* EngineRecord_Assign(EngineRecord* dst, const EngineRecord* src)
{
    CopyFields(dst->header, src->header, std::make_index_sequence<7>{});
    dst->tag = src->tag;
    FixedList& target = dst->list;
    const FixedList& source = src->list;
    if (&source != &target)
    {
        const s64 count = source.size;
        target.size = 0;
        const s64 retained = target.size;
        target.size = count ? count : retained;
        for (s64 i = 0; i < count; ++i)
            target.entries[i] = source.entries[i];
    }
    CopyFields(dst->values, src->values, std::make_index_sequence<64>{});
    return dst;
}
