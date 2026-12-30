#include "tier0/platform.h"
#include <intrin.h>

namespace
{
static FORCEINLINE u64 ByteOffset(const void* ptr, const void* base)
{
    return reinterpret_cast<u64>(ptr) - reinterpret_cast<u64>(base);
}

struct MemBlock
{
    u8 pad00[0x30];
    u32 m_size; // 0x30
};
}

// @decomp va=0x140462330 size=147 status=cleaned symbol=CStdMemAlloc_vfunc6 name=CStdMemAlloc::GetSize subsys=engine_core
extern "C" DECOMP_NOINLINE u64 CStdMemAlloc_vfunc6(u8* self, u8* ptr)
{
    u8* poolA = *reinterpret_cast<u8**>(self + 0x10d0);
    u8* baseA = *reinterpret_cast<u8**>(poolA + 0xf0048);
    if (reinterpret_cast<u64>(ptr) >= reinterpret_cast<u64>(baseA) &&
        static_cast<s64>(ByteOffset(ptr, baseA)) < 0xf000000)
    {
        const size_t idx = _mm_cvtsi128_si64(_mm_cvtsi64_si128(ByteOffset(ptr, baseA) >> 14));
        MemBlock* blk = (idx < 0x3c00) ? *reinterpret_cast<MemBlock**>(poolA + (idx << 6) + 0x50) : nullptr;
        return blk->m_size;
    }
    u8* poolB = *reinterpret_cast<u8**>(self + 0x21a0);
    u8* baseB = *reinterpret_cast<u8**>(poolB + 0x8048);
    if (reinterpret_cast<u64>(ptr) >= reinterpret_cast<u64>(baseB) &&
        static_cast<s64>(ByteOffset(ptr, baseB)) < 0x2000000)
    {
        size_t idx = ByteOffset(ptr, baseB) >> 16;
        MemBlock* blk = (idx < 0x200) ? *reinterpret_cast<MemBlock**>(poolB + (idx << 6) + 0x50) : nullptr;
        return blk->m_size;
    }
    if (ptr)
    {
        u64 hdr = *reinterpret_cast<u64*>(ptr - 8);
        if (hdr & 2)
            return (hdr & ~7ull) - 0x10;
    }
    return 0;
}
