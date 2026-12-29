// @decomp-flags /std:c++17 /volatile:iso /d2SSAOptimizer-
// Source Engine: Volatile-preserving copy assignment for EngineRecord headers and fixed lists.
#include "tier0/platform.h"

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

template<size_t Count, typename T>
static FORCEINLINE void CopyFields(volatile T* dst, const volatile T* src)
{
    if constexpr (Count > 1)
        CopyFields<Count - 1>(dst, src);
    dst[Count - 1] = src[Count - 1];
}
}

// @decomp va=0x140244650 symbol=EngineRecord_Assign status=cleaned name=EngineRecord_Assign subsys=engine_core
extern "C" DECOMP_NOINLINE EngineRecord* EngineRecord_Assign(EngineRecord* dst, const EngineRecord* src)
{
    CopyFields<7>(dst->header, src->header);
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
    CopyFields<64>(dst->values, src->values);
    return dst;
}
