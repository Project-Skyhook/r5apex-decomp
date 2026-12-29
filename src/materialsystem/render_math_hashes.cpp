// Hashing, format mapping, median sorting, fixed pool, and token scanning helpers.

#include "tier0/platform.h"
#include <emmintrin.h>
#include <algorithm>
#include <intrin.h>

// --- rend2_buddy_alloc ---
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

// --- rend2_pure_batch ---
namespace SortMedian
{

struct SortItem16
{
    unsigned long long key;
    unsigned long long val;
};

static __forceinline void SwapItem16(SortItem16* a, SortItem16* b)
{
    SortItem16 tmp = *a;
    *a = *b;
    *b = tmp;
}

static __forceinline void Med3Item16(SortItem16* first, SortItem16* mid, SortItem16* last)
{
    if (mid->key < first->key)
        SwapItem16(mid, first);
    if (last->key < mid->key)
    {
        SwapItem16(last, mid);
        if (mid->key < first->key)
            SwapItem16(mid, first);
    }
}

// Selects a pivot median for 16-byte key/value entries using ninther (>40 elements) or median-of-3.
// @decomp va=0x140443540 symbol=GuessMedian16_140443540 status=cleaned name=GuessMedian16 subsys=rendering
extern "C" void GuessMedian16_140443540(SortItem16* first, SortItem16* mid, SortItem16* last)
{
    long long count = last - first;
    if (count > 40)
    {
        long long step = (count + 1) >> 3;
        long long twoStep = step * 2;
        Med3Item16(first, first + step, first + twoStep);
        Med3Item16(mid - step, mid, mid + step);
        Med3Item16(last - twoStep, last - step, last);
        Med3Item16(first + step, mid, last - step);
    }
    else
    {
        Med3Item16(first, mid, last);
    }
}

} // namespace SortMedian

// --- big_int_a ---
namespace detail_big_int_a
{
namespace W8BigIntA
{

// --- 0x1404180c0 ---
struct HandleNode
{
    u8 pad00[0x12];
    u16 val12;          // +0x12
    u8 pad14[0x06];
    u16 next1A;         // +0x1A
    u8 pad1C[0x04];
};
static_assert(sizeof(HandleNode) == 0x20, "HandleNode size");

struct HandleMeta
{
    s32 mask : 27;
    s32 shift : 5;
};

struct HandleTable
{
    HandleNode** pages; // +0x00
    u32 pad08;          // +0x08
    HandleMeta meta;    // +0x0C
    u16 head;           // +0x10
    u8 pad12[0x16];     // total 0x28

    FORCEINLINE HandleNode* Get(u32 h) const
    {
        return &pages[h >> meta.shift][h & meta.mask];
    }
};
static_assert(sizeof(HandleTable) == 0x28, "HandleTable size");

extern "C" HandleTable g_HandleTables_163f15200[6];

// --- 0x140443280 ---
struct SortItem
{
    u8 pad00[0x10];
    int key10;          // +0x10
    u32 key14;          // +0x14
};

struct SortCtx
{
    u8 pad00[0x0C];
    int base0C;         // +0x0C
    u8 pad10[0x85E];
    u16 wrap86E;        // +0x86E
};

struct SortPred
{
    const SortCtx* ctx;
    bool operator()(const SortItem* a, const SortItem* b) const
    {
        int ka = a->key10;
        int kb = b->key10;
        if (ka != kb)
        {
            int da = ka - ctx->base0C;
            if (da < 0)
                da += ctx->wrap86E;
            int db = kb - ctx->base0C;
            if (db < 0)
                db += ctx->wrap86E;
            return static_cast<u32>(da) < static_cast<u32>(db);
        }
        return a->key14 < b->key14;
    }
};

// --- 0x140416c50 ---
extern "C" u16 g_HashT0_14130a980[16];
extern "C" u16 g_HashT1_14130a9a0[16];
extern "C" u16 g_HashT2_14130a9c0[16];
extern "C" u16 g_HashT3_14130a9e0[16];
extern "C" u8 g_HashSlots_163f103d0[1024];
extern "C" u64 g_HashKeys_163f0f3d0[256];

static FORCEINLINE u64 HashStep16(u64 h)
{
    return g_HashT0_14130a980[(h >> 12) & 0xF] ^
           g_HashT1_14130a9a0[(h >> 8) & 0xF] ^
           g_HashT2_14130a9c0[(h >> 4) & 0xF] ^
           g_HashT3_14130a9e0[h & 0xF];
}

// --- 0x14042a080 ---
struct BlockCipherCtx
{
    u32 pad00;
    int rounds04;       // +0x04
    const u32* keys08;  // +0x08
};

extern "C" u32 g_SBox_167210bc0[4][1024];

static FORCEINLINE u32 CipherRound(u32 x, u32 k0, u32 k1, u32 mask)
{
    u32 a = (((x >> 16) & 0x3FFu) | (((x >> 14) | (x << 18)) & 0xFFC00u));
    u32 b = ((x & 0x3FFu) | ((x & 0x3FF00u) << 2));
    u32 ra = k0 ^ a;
    u32 rb = k1 ^ b;
    u32 d = (a ^ b) & mask;
    ra ^= d;
    rb ^= d;
    return g_SBox_167210bc0[0][ra >> 10] |
           g_SBox_167210bc0[1][ra & 0x3FFu] |
           g_SBox_167210bc0[2][rb >> 10] |
           g_SBox_167210bc0[3][rb & 0x3FFu];
}

} // namespace W8BigIntA
using namespace W8BigIntA;

// Open-addressed 1024-slot hash lookup mapping a 64-bit key to an index in g_HashKeys (or 0xFF if absent).
// @decomp va=0x140416c50 symbol=HashLookup64_140416c50 status=cleaned name=HashLookup64 subsys=rendering
extern "C" DECOMP_NOINLINE u8 HashLookup64_140416c50(u64 key, u64* outSlot)
{
    u64 h = HashStep16((key >> 48) ^ 0x9FCAu);
    h = HashStep16(h ^ static_cast<u16>(key >> 32));
    h = HashStep16(h ^ static_cast<u16>(key >> 16));
    h ^= static_cast<u16>(key);
    u64 slot = (h ^ (h >> 8)) & 0x3FFu;
    u8 idx = g_HashSlots_163f103d0[slot];
    while (idx != 0xFF)
    {
        if (g_HashKeys_163f0f3d0[idx] == key)
            return idx;
        slot = (slot + 1) & 0x3FFu;
        idx = g_HashSlots_163f103d0[slot];
    }
    if (outSlot)
        *outSlot = slot;
    return 0xFF;
}
} // namespace detail_big_int_a

// --- leaf_b ---
namespace detail_leaf_b
{
namespace W8LeafB
{

// --- 0x14041b290 ---
struct BlendStateDesc
{
    u8 enabled;             // +0x00
    u8 pad01[3];
    u32 a04;                // +0x04
    u32 b08;                // +0x08
    u32 c0C;                // +0x0C
    u32 d10;                // +0x10
    u8 e14;                 // +0x14
    u8 pad15[3];
    u8 f18;                 // +0x18
    u8 pad19[3];
    u8 g1C;                 // +0x1C
};

extern "C" volatile u64 g_BlendKey_163fea320;
extern "C" u32 g_BlendFlag_163fea314;

// --- 0x140437a00 ---
static FORCEINLINE void Med3(u64* first, u64* mid, u64* last)
{
    if (*mid < *first)
    {
        u64 t = *mid;
        *mid = *first;
        *first = t;
    }
    if (*last < *mid)
    {
        u64 t = *last;
        *last = *mid;
        *mid = t;
        if (*mid < *first)
        {
            u64 t2 = *mid;
            *mid = *first;
            *first = t2;
        }
    }
}

// --- 0x1403d1900 ---
extern "C" u32 g_HashCount_1671fe3f0;
extern "C" u32 g_HashCap_1671fe3f4;
extern "C" u32* g_HashKeys_1671fe3f8;
extern "C" int* g_HashBuckets_1671fe400;
extern "C" u32 g_HashFree_1671fe408;
extern "C" u32 g_HashHigh_1671fe40c;
extern "C" u32 g_HashLastIdx_1671fe410;
extern "C" u32 g_HashLastBucket_1671fe414;
extern "C" u32 g_HashMask_1671fe418;

// --- 0x14043cca0 ---
struct LogEntry
{
    u64 key;
    u64 val;
};

struct LogBuf
{
    volatile long count;
    u32 pad04;
    LogEntry entries[1];
};

struct HashSlot20
{
    u64 key;                // +0x00
    u64 pad08;              // +0x08
    u64 val;                // +0x10
    u64 pad18;              // +0x18
};
static_assert(sizeof(HashSlot20) == 0x20, "HashSlot20 size");

struct RefPair
{
    u32 arrIdx;             // +0x00
    u32 byteOff;            // +0x04
};

struct FixupDesc
{
    u64 val;                // +0x00
    u8 pad08[0x30];
    u32 start38;            // +0x38
    u32 pad3C;
    u32 count40;            // +0x40
};

struct Lookup50
{
    u64 key;                // +0x00
    u8 pad08[0x48];
};
static_assert(sizeof(Lookup50) == 0x50, "Lookup50 size");

struct FrameCtx
{
    u8 pad00[0x578];
    u32 frame578;           // +0x578
    u32 pad57C;
    u32* remap580;          // +0x580
    u8** bases588;          // +0x588
    u8 pad590[0x38];
    Lookup50* lookup5C8;    // +0x5C8
    RefPair* refs5D0;       // +0x5D0
    u8 pad5D8[0x2A0];
    u32 lookupCount878;     // +0x878
};

struct GlobalTable
{
    u8 pad00[0x1000];
    HashSlot20 slots[0x40000]; // +0x1000 (size 0x800000)
    u8 pad801000[0x300090];
    u8 logPtrsB01090[1];       // +0xB01090 (stride 0xB8)
};

extern "C" GlobalTable g_Table_16723fb30;

} // namespace W8LeafB
using namespace W8LeafB;

// Ninther (for count > 40) or median-of-three pivot selection for u64 arrays.
// @decomp va=0x140437a00 symbol=GuessMedian_140437a00 status=cleaned name=GuessMedianU64 subsys=rendering
extern "C" DECOMP_NOINLINE void GuessMedian_140437a00(u64* first, u64* mid, u64* last)
{
    s64 count = last - first;
    if (count > 40)
    {
        s64 step = (count + 1) >> 3;
        s64 step2 = step * 2;
        Med3(first, first + step, first + step2);
        Med3(mid - step, mid, mid + step);
        Med3(last - step2, last - step, last);
        Med3(first + step, mid, last - step);
    }
    else
    {
        Med3(first, mid, last);
    }
}
} // namespace detail_leaf_b

// --- leaf_c ---
namespace detail_leaf_c
{
namespace W8LeafC
{

// --- 0x1404192a0 & 0x140418fc0: Paged doubly-linked list unlink ---
template<size_t Stride, size_t PrevOff>
struct PagedList
{
    u8** pages;             // +0x00
    int pageCount;          // +0x08
    int pageBitsAndMask;    // +0x0C (top 5 bits = shift, low 27 bits = mask)
    u16 head;               // +0x10
    u16 tail;               // +0x12
    u16 pad14;
    u16 freeCount;          // +0x16
    u16 pad18;
    u16 maxIdx;             // +0x1A

    static FORCEINLINE u16& Prev(u8* elem)
    {
        return *reinterpret_cast<u16*>(elem + PrevOff);
    }

    static FORCEINLINE u16& Next(u8* elem)
    {
        return *reinterpret_cast<u16*>(elem + PrevOff + 2);
    }

    FORCEINLINE u8* At(u16 idx)
    {
        int packed = pageBitsAndMask;
        int shift = packed >> 27;
        s64 mask = static_cast<s64>(packed << 5) >> 5;
        return pages[static_cast<u32>(idx) >> shift] + (static_cast<u64>(idx) & mask) * Stride;
    }

    FORCEINLINE void Unlink(u16 idx)
    {
        int shift = pageBitsAndMask >> 27;
        if (static_cast<int>(static_cast<u32>(idx) >> shift) >= pageCount)
            return;
        if (idx > maxIdx)
            return;

        s64 mask = static_cast<s64>(pageBitsAndMask << 5) >> 5;
        u8* elem = pages[static_cast<u32>(idx) >> shift] + (static_cast<u64>(idx) & mask) * Stride;
        u16 prev = Prev(elem);
        if (prev == idx)
            return;

        if (prev != 0xFFFF)
        {
            u8* prevElem = pages[static_cast<u32>(prev) >> shift] + (static_cast<u64>(prev) & mask) * Stride;
            Next(prevElem) = Next(elem);
        }
        else
        {
            head = Next(elem);
        }

        u16 next = Next(elem);
        if (next != 0xFFFF)
        {
            u8* nextElem = At(next);
            Prev(nextElem) = Prev(elem);
        }
        else
        {
            tail = Prev(elem);
        }

        Next(elem) = idx;
        Prev(elem) = idx;
        freeCount -= 1;
    }
};

// --- 0x1403ed840 ---
struct TexFormatInfo
{
    u8 bpp;
    u8 blockSize;
};

extern "C" TexFormatInfo g_FmtTable_14130a860[];

struct TexMeta
{
    u8 pad00[0x10];
    u16 width10;            // +0x10
    u16 height12;           // +0x12
    u16 pad14;
    u16 fmt16;              // +0x16
    u8 pad18[0x05];
    u8 mipBias1D;           // +0x1D
    u8 sampleCount1E;       // +0x1E
    u8 pad1F[0x02];
    u8 mipExtra21;          // +0x21
    u8 mipTotal22;          // +0x22
    u8 pad23[0x14D];
    u8 mipSkip170;          // +0x170
};

// --- 0x1404436d0 & 0x140443400 ---
struct SortItem
{
    u8 pad00[0x10];
    int key10;              // +0x10
    u32 tie14;              // +0x14
};

struct SortCtx
{
    u8 pad00[0x0C];
    int base0C;             // +0x0C
    u8 pad10[0x85E];
    u16 wrap86E;            // +0x86E
};

static FORCEINLINE bool SortLess(const SortItem* a, const SortItem* b, const SortCtx* ctx)
{
    int ka = a->key10;
    int kb = b->key10;
    if (ka != kb)
    {
        int da = ka - ctx->base0C;
        if (da < 0)
            da += ctx->wrap86E;
        int db = kb - ctx->base0C;
        if (db < 0)
            db += ctx->wrap86E;
        return static_cast<u32>(da) < static_cast<u32>(db);
    }
    return a->tie14 < b->tie14;
}

} // namespace W8LeafC
using namespace W8LeafC;

// Median-of-three ordering helper for wrap-around SortItem pointer arrays.
// @decomp va=0x1404436d0 symbol=SortMed3_1404436d0 status=cleaned name=SortMedianOfThree subsys=rendering
extern "C" DECOMP_NOINLINE void SortMed3_1404436d0(SortItem** first, SortItem** mid, SortItem** last, const SortCtx* ctx)
{
    if (SortLess(*mid, *first, ctx))
    {
        SortItem* t = *mid;
        *mid = *first;
        *first = t;
    }
    if (SortLess(*last, *mid, ctx))
    {
        SortItem* t = *last;
        *last = *mid;
        *mid = t;
        if (SortLess(*mid, *first, ctx))
        {
            SortItem* t2 = *mid;
            *mid = *first;
            *first = t2;
        }
    }
}
} // namespace detail_leaf_c

// --- leaf_d ---
namespace detail_leaf_d
{
namespace W8LeafD
{

// --- 0x140436180 ---
extern "C" u64 g_CrcTable_14130e9c0[];

// --- 0x140412c50 ---
extern "C" u64** g_RTTable_167200588;
extern "C" s16 g_RTIndexBias_141322f68;
extern "C" u64 g_RTPageAvail_167200568[];

// --- 0x14043cf10 ---
struct HashEntry20
{
    u64 key;                // +0x00
    u8 pad08[0x18];
};
static_assert(sizeof(HashEntry20) == 0x20, "HashEntry20 size");

extern "C" u32* g_HIdx_167d57b78;
extern "C" int* g_HBuckets_167d57b80;
extern "C" u32 g_HMask_167d57b98;
extern "C" HashEntry20 g_HEntries_167240b40[];
extern "C" HashEntry20 g_HEntriesBase_167240b30[];

// --- 0x1403f4960 ---
struct PoolAlloc
{
    void* vtbl0;            // +0x00
    void* vtbl8;            // +0x08
    u8* base10;             // +0x10
    u32 tag18;              // +0x18
    u32 kind1C;             // +0x1C
    u32 bins20;             // +0x20
    u32 used24;             // +0x24
    u8* data28;             // +0x28
    u8* end30;              // +0x30
    u64 q38;                // +0x38
    u64 q40;                // +0x40
    u64 q48;                // +0x48
    void* fn50;             // +0x50
};

extern "C" void Vtbl0_1402edec0();
extern "C" void Vtbl8_1402ede70();
extern "C" void Fn50_1401e3990();
extern "C" void* Clear_14119ffd0(void*, int, size_t);

} // namespace W8LeafD
using namespace W8LeafD;

// Slicing-by-8 CRC64 tail processing for the remaining 0..7 bytes (4, 2, 1 chunks).
// @decomp va=0x140436180 symbol=HashTail_140436180 status=cleaned name=Crc64HashTail subsys=rendering
extern "C" DECOMP_NOINLINE u64 HashTail_140436180(const u8* data, size_t len, u64 crc)
{
    u64* t = g_CrcTable_14130e9c0;
    if (len & 4)
    {
        u64 v = *reinterpret_cast<const u32*>(data);
        crc = t[0x700 + ((crc >> 24) & 0xFF)] ^
              t[0x600 + ((crc >> 16) & 0xFF)] ^
              t[0x500 + ((crc >> 8) & 0xFF)] ^
              t[0x400 + (crc & 0xFF)] ^
              (v << 32) ^
              (crc >> 32);
        data += 4;
    }
    if (len & 2)
    {
        u64 v = *reinterpret_cast<const u16*>(data);
        crc = t[0x700 + ((crc >> 8) & 0xFF)] ^
              t[0x600 + (crc & 0xFF)] ^
              (v << 48) ^
              (crc >> 16);
        data += 2;
    }
    if (len & 1)
    {
        u64 v = *data;
        crc = t[0x700 + (crc & 0xFF)] ^
              (v << 56) ^
              (crc >> 8);
    }
    return crc;
}
} // namespace detail_leaf_d

// --- leaf_e ---
namespace detail_leaf_e
{
namespace W8LeafE
{

// --- 0x140400c70 ---
struct SlotBlock
{
    u32 vals[8];            // +0x00..+0x1C
    u32 flags20;            // +0x20
    u8 flags24;             // +0x24
    u8 pad25;
    u16 bits26;             // +0x26
};

// --- 0x140436280 ---
extern "C" char g_PathBuf_16a184820[];

// --- 0x1403ccd10 ---
struct RTEntry
{
    u8 pad00[0x4E];
    u16 bits4E;             // +0x4E
    u8 pad50[0x08];
};
static_assert(sizeof(RTEntry) == 0x58, "RTEntry size");

struct TexHandles
{
    int count;              // +0x00
    u8 pad04[0x0C];
    u16* handles;           // +0x10
    u8 pad18[0x08];
    void* extra20;          // +0x20
};

extern "C" s16 g_RTIndexBias_141322f68;
extern "C" RTEntry** g_RTTable_167200588;

// --- 0x14041b460 ---
extern "C" u64 g_MaskTable_1413626d0[];

// --- 0x1403ddbd0 ---
struct DescEntry
{
    u8 pad00[0x02];
    u16 offset;             // +0x02
    u8 kind;                // +0x04
    u8 pad05;
};
static_assert(sizeof(DescEntry) == 0x06, "DescEntry size");

struct MatrixHolder
{
    DescEntry* descs;       // +0x00
    u8* bases[1];           // +0x08
};

struct Mat4x4
{
    float m[4][4];
};

extern "C" Mat4x4 g_TmpMats_1699ef290[];

// --- 0x1403d5890 ---
struct TextureCtor
{
    void* vtbl;             // +0x00
    u16 handle08;           // +0x08
    u8 pad0A[0x0A];
    u64 q14;                // +0x14
    long lock1C;            // +0x1C
    long lock20;            // +0x20
    u32 d24;                // +0x24
    u32 d28;                // +0x28
    u16 w2C;                // +0x2C
    u16 pad2E;
    u32 d30;                // +0x30
    u32 d34;                // +0x34
    u32 d38;                // +0x38
    u16 w3C;                // +0x3C
    u64 q3E;                // +0x3E
    u8 pad46[0x02];
    u64 q48;                // +0x48
    u64 q50;                // +0x50
    u64 q58;                // +0x58
    u64 q60;                // +0x60
    u64 q68;                // +0x68
    u64 q70;                // +0x70
    u64 q78;                // +0x78
    u64 q80;                // +0x80
    u32 d88;                // +0x88
};

extern "C" void g_TexVtbl_14135c9a0();

} // namespace W8LeafE
using namespace W8LeafE;

// Maps a typed DXGI_FORMAT enum value to its typeless base format ID (or 0 if unsupported).
// @decomp va=0x140410cb0 symbol=MapFormatBase_140410cb0 status=cleaned name=MapFormatToTypelessBase subsys=rendering
extern "C" DECOMP_NOINLINE int MapFormatBase_140410cb0(int fmt)
{
    if (static_cast<u32>(fmt - 1) <= 3u) return 1;
    if (static_cast<u32>(fmt - 9) <= 5u) return 9;
    if (static_cast<u32>(fmt - 0x0F) <= 3u) return 0x0F;
    if (static_cast<u32>(fmt - 0x17) <= 2u) return 0x17;
    if (fmt == 0x1A) return fmt;
    if (static_cast<u32>(fmt - 0x1B) <= 5u) return 0x1B;
    if (static_cast<u32>(fmt - 0x21) <= 5u) return 0x21;
    if (static_cast<u32>(fmt - 0x27) <= 4u) return 0x27;
    if (fmt == 0x2D) return 0x2C;
    if (static_cast<u32>(fmt - 0x30) <= 4u) return 0x30;
    if (static_cast<u32>(fmt - 0x35) <= 6u) return 0x35;
    if (fmt == 0x37) return 0x35;
    if (static_cast<u32>(fmt - 0x3C) <= 4u) return 0x3C;
    if (fmt == 0x41) return fmt;
    if (static_cast<u32>(fmt - 0x46) <= 0x0Eu) return fmt;
    if (static_cast<u32>(fmt - 0x5E) <= 5u) return fmt;
    return 0;
}
} // namespace detail_leaf_e

// --- leaf_f ---
namespace detail_leaf_f
{
namespace W8LeafF
{

// --- 0x1404363f0 ---
struct FixedArray
{
    u32 freeHead;           // +0x00
    u32 pad04;              // +0x04
    u32 elemSize;           // +0x08
    u32 capacity;           // +0x0C
    u8* data;               // +0x10
    u32 pad14;              // +0x14 (8B aligned)
    u32 count;              // +0x18
};

// --- 0x1403e89d0 ---
struct Item38
{
    u8 pad00[0x38];
    u16 tag38;              // +0x38
    u8 pad3A[0x0A];
    int state44;            // +0x44
};

struct ItemList
{
    u8 pad00[0x58];
    Item38** ptrs58;        // +0x58
    u16 count60;            // +0x60
};

// --- 0x14041c120 ---
struct ParamInfo28
{
    u8 data[0x28];
};
static_assert(sizeof(ParamInfo28) == 0x28, "ParamInfo28 size");

extern "C" ParamInfo28 g_ShaderParamsA_14130af60[];
extern "C" ParamInfo28 g_ShaderParamsB_14d403230[];
extern "C" ParamInfo28 g_ShaderParamsC_14d4030a8[];

// --- 0x1403f3730 ---
struct Slot28
{
    struct { u8 pad[0x78]; int v78; }* p00;
    u64 pad08[2];
    struct { u8 pad[0x14]; int v14; }* p18;
    u64 pad20;
};
static_assert(sizeof(Slot28) == 0x28, "Slot28 size");

struct ClearSys
{
    u8 pad00[0x30];
    Slot28* slots30;        // +0x30
};
extern "C" ClearSys* g_pClearSys_14c1df458;

// --- 0x140443900 ---
struct TokenBuf
{
    u8 pad00[0x10];
    char text[1];           // +0x10
};

// --- 0x1403c65b0 & 0x1403c6500 ---
extern "C" void Fn_1403f9790();
extern "C" void Fn_1403f99e0();
extern "C" void Fn_1403f95f0();
extern "C" void Fn_1403f8bc0();
extern "C" void Fn_1403f9870();
extern "C" void Fn_1403f9a40();
extern "C" void Fn_1403f9a70();
extern "C" void Fn_1403f9aa0();
extern "C" void Fn_1403f7f00();
extern "C" void Fn_1403f8040();
extern "C" void Fn_1403f8110();
extern "C" void Fn_1403f8970();
extern "C" void Fn_1403f8990();
extern "C" void Fn_1403f8130();
extern "C" void Fn_1403f8270();

// --- 0x1403ea1a0 ---
struct Slot18
{
    int id;                 // +0x00
    u8 pad04[0x0C];
    int stamp10;            // +0x10
    u8 flag14;              // +0x14
    u8 pad15[3];
};
static_assert(sizeof(Slot18) == 0x18, "Slot18 size");

extern "C" int g_CurID_14171ac60;
extern "C" Slot18 g_Slots_1635a7850[4];
extern "C" int g_Stamp_1635a78f8;

// --- 0x1403d3690 ---
struct Ctx120
{
    u8 pad00[0x120];
    void* cur120;           // +0x120
    u16 w128;               // +0x128
    u8 pad12A[0x06];
    void* prev130;          // +0x130
    u16 prevW138;           // +0x138
};
extern "C" void* g_DefaultCtx_14c1df3a8;
extern "C" u8 g_TexReady_14d3f143c;
extern "C" void BindCtx_14040be10(void*);

// --- 0x1403c7280 ---
extern "C" u32 g_Flags_14c1db0a8;

// --- 0x140411200 ---
struct RTEntry
{
    u8 pad00[0x48];
    u8 mode48;              // +0x48
    u8 pad49[0x05];
    u16 bits4E;             // +0x4E
    u8 pad50[0x08];
};
static_assert(sizeof(RTEntry) == 0x58, "RTEntry size");
extern "C" s16 g_RTIndexBias_141322f68;
extern "C" RTEntry** g_RTTable_167200588;

// --- 0x1403d37d0 ---
struct StackNode
{
    u8 pad00[0x88];
    u16 tag;                // +0x88 (at r9 - 0x18 where r9 = base + (idx+1)*0xA0)
    u8 pad8A[0x16];
};
static_assert(sizeof(StackNode) == 0xA0, "StackNode size");

struct StackCtx
{
    u8 pad00[0x58];
    StackNode* nodes;       // +0x58
    u8 pad60[0x10];
    int top;                // +0x70
};
extern "C" u16 g_RTBase_141322df8;
extern "C" void CommitCtx_1403d3320(StackCtx*);

// --- 0x140442170 ---
struct HSlot20
{
    u64 key;                // +0x00
    u64 pad08;              // +0x08
    u64 val;                // +0x10
    u64 pad18;              // +0x18
};
static_assert(sizeof(HSlot20) == 0x20, "HSlot20 size");

struct HTable
{
    u8 pad00[0x1000];
    HSlot20 slots[0x40000];
};
extern "C" HTable g_Table_16723fb30;

// --- 0x14043e240 ---
struct BufReader
{
    u8 pad00[0x2A0];
    u64 pos2A0;             // +0x2A0
    u8 pad2A8[0x2B8];
    u64 avail560;           // +0x560
};

// --- 0x140444af0 ---
extern "C" void g_ErrCtx_141367ec0();
extern "C" void ReportPos_140437b60(void*, const char*, int, int);

// --- 0x1403d11f0 ---
extern "C" u8 g_RenderContextBase_141989be0[];
extern "C" u32 g_MaxLightSlot_141cfab80;
extern "C" void UpdateLight_1404097f0(void*, void*);

// --- 0x1403d0cf0 ---
extern "C" u32 g_DirtyMask_14198a154;
extern "C" int g_StackTops_14198a158[];
extern "C" u8 g_StackData_14198a170[];
extern "C" void CopyState_1404092d0(void*, void*);

// --- 0x1403d06b0 ---
extern "C" u8 g_ImageBase_140000000[];
extern "C" u32 g_CurSlot_1671fcff8;
extern "C" int g_SlotMap_1671fcfb8[];
extern "C" u32 g_Divisors_14d3fc4d0[];
extern "C" u8 g_DirtyA_14d3fc4e0[];
extern "C" u8 g_DirtyB_14d3fc4e4[];
extern "C" void SetDiv_140408d00(u32, void*);

} // namespace W8LeafF
using namespace W8LeafF;

// Scans a single '%' token or an ASCII alphanumeric identifier into out->text and returns its length.
// @decomp va=0x140443900 symbol=ScanTokenIdent_140443900 status=cleaned name=ScanTokenIdent subsys=rendering
extern "C" DECOMP_NOINLINE int ScanTokenIdent_140443900(TokenBuf* out, const char* src)
{
    int n = 0;
    if (*src == '%')
    {
        out->text[0] = '%';
        n = 1;
    }
    else
    {
        for (int i = 0; ; ++i)
        {
            char c = src[i];
            if (static_cast<u32>((c | 0x20) - 'a') >= 26u && static_cast<u32>(c - '0') >= 10u)
                break;
            out->text[i] = c;
            ++n;
        }
    }
    out->text[n] = 0;
    return n;
}
} // namespace detail_leaf_f

