#include "tier0/platform.h"
#include <emmintrin.h>

namespace PoolAndMath
{

struct PoolBlock
{
    u32 freeList;
    u32 activeCount;
};

struct PoolAllocatorVtbl
{
    void* (*Alloc)(void* self, size_t size, size_t align);
    void (*Free)(void* self, void* ptr);
};

struct FixedPool
{
    u8 pad00[0x10];
    u32 elemSize;              // +0x10
    u32 elemsPerBlock;         // +0x14
    u32 headerShift;           // +0x18
    u32 blockCount;            // +0x1C
    u32 pad20;
    u32 firstFreeBlock;        // +0x24
    PoolBlock** blocks;        // +0x28
    PoolAllocatorVtbl* alloc;  // +0x30
};

// Locates the owning slab by binary+linear search, returns ptr to its freelist, or frees and compacts the slab when empty.
// @decomp va=0x14043c0f0 symbol=FixedPool_Free_14043C0F0 status=cleaned name=FixedPool::Free subsys=rendering
extern "C" void FixedPool_Free_14043C0F0(FixedPool* pool, void* ptr)
{
    if (!ptr)
        return;

    u32 lo = 0;
    u32 hi = pool->blockCount;
    if (hi > 8)
    {
        PoolBlock** blocks = pool->blocks;
        do
        {
            u32 mid = (hi + lo) >> 1;
            if (ptr < blocks[mid])
                hi = mid;
            else
                lo = mid;
        } while (hi - lo > 8);
    }

    u32 hdrSize = 1u << pool->headerShift;
    u32 blockSpan = pool->elemsPerBlock * pool->elemSize;
    if (hdrSize < 8)
        hdrSize = 8;
    blockSpan += hdrSize;

    for (u32 i = lo; i < hi; ++i)
    {
        PoolBlock* blk = pool->blocks[i];
        u64 diff = reinterpret_cast<u8*>(ptr) - reinterpret_cast<u8*>(blk);
        if (diff < blockSpan)
        {
            if (--blk->activeCount == 0)
            {
                PoolAllocatorVtbl* alloc = pool->alloc;
                if (blk)
                    alloc->Free(alloc, blk);
                --pool->blockCount;
                for (u32 j = i; j < pool->blockCount; ++j)
                    pool->blocks[j] = pool->blocks[j + 1];
                if (pool->firstFreeBlock > i)
                    --pool->firstFreeBlock;
            }
            else
            {
                u32 rel = static_cast<u32>(reinterpret_cast<u8*>(ptr) - reinterpret_cast<u8*>(blk)) >> pool->headerShift;
                *reinterpret_cast<u32*>(ptr) = blk->freeList;
                blk->freeList = rel;
                if (pool->firstFreeBlock > i)
                    pool->firstFreeBlock = i;
            }
            return;
        }
    }
}

extern "C" __m128 g_FastLogMask_1672151B0;

// Computes an SSE polynomial approximation of natural log(x) using exponent/mantissa extraction.
// @decomp va=0x140427100 symbol=FastLogf_140427100 status=cleaned name=FastLogf subsys=rendering
extern "C" float FastLogf_140427100(float x)
{
    __m128 vx = _mm_set1_ps(x);
    __m128 one = _mm_set1_ps(1.0f);
    __m128 m = _mm_or_ps(_mm_castsi128_ps(_mm_and_si128(_mm_set1_epi32(0x007FFFFF), _mm_castps_si128(vx))), one);

    __m128 p = _mm_set1_ps(-0.03443600609898567f);
    p = _mm_add_ps(_mm_mul_ps(p, m), _mm_set1_ps(0.3182133734226227f));
    p = _mm_add_ps(_mm_mul_ps(p, m), _mm_set1_ps(-1.2315303087234497f));
    p = _mm_add_ps(_mm_mul_ps(p, m), _mm_set1_ps(2.5988452434539795f));
    p = _mm_add_ps(_mm_mul_ps(p, m), _mm_set1_ps(-3.3241989612579346f));
    p = _mm_add_ps(_mm_mul_ps(p, m), _mm_set1_ps(3.1157898902893066f));
    p = _mm_mul_ps(p, _mm_sub_ps(m, one));

    __m128i e = _mm_srli_epi32(_mm_and_si128(_mm_set1_epi32(0x7F800000), _mm_castps_si128(vx)), 23);
    e = _mm_sub_epi32(e, _mm_set1_epi32(127));
    __m128 res = _mm_add_ps(p, _mm_cvtepi32_ps(e));
    res = _mm_and_ps(res, g_FastLogMask_1672151B0);
    return _mm_cvtss_f32(res) * 0.6931471824645996f;
}

} // namespace PoolAndMath
