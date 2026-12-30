#include <intrin.h>
// @decomp-flags /fp:precise /Ob2
// Chunk node pool allocator.
#include "tier0/platform.h"
#include <cstring>

struct ChunkPoolCtx
{
    u8 pad_00[0x08];
    void* m_pHeap;          // +0x08
};

struct ChunkListOwner
{
    void* m_pTag;           // +0x00
    u8 pad_08[0xe0 - 0x08];
    void* m_pHead;          // +0xe0
};

struct ChunkStat
{
    u8 pad_00[0x44];
    s32 m_nCount;           // +0x44
};

struct ChunkBody
{
    void* m_p00;            // +0x00
    s32 m_nCount;           // +0x08
    s32 m_Pad0c;            // +0x0c
    void* m_p10;            // +0x10
    u8 pad_18[0x08];
    u8 m_Items[1];          // +0x20
};

struct ChunkItem
{
    void* m_pStat;          // +0x00
    u8 pad_08[0x28 - 0x08];
    void* m_pType;          // +0x28
    s32 m_nActive;          // +0x30
    u8 pad_34[0x150 - 0x34];
};
static_assert(sizeof(ChunkItem) == 0x150, "ChunkItem size");

struct SentinelHolder
{
    u8 pad_00[0x10];
    void* m_pSentinel;      // +0x10
};

extern "C" void* PoolAlloc_140A8CD80(void* heap, s32 size);
extern "C" SentinelHolder* g_pSentinel_14172C018;
extern "C" SentinelHolder* g_pSentinel_1417242E8;
extern "C" u8 g_ItemType_14172C118[];

struct ChunkLink
{
    ChunkLink* m_pNext;
    ChunkBody* m_pBody;
};

static FORCEINLINE ChunkBody* AllocateChunk(SentinelHolder*& sentinel,
    ChunkListOwner* ownerA,
    ChunkListOwner* ownerB,
    void* p00,
    void* p10,
    ChunkStat* stat,
    ChunkPoolCtx* poolCtx,
    s32 unused,
    s32 count)
{
    const __m128i owner = _mm_cvtsi64_si128(reinterpret_cast<s64>(ownerA));
    ownerA = reinterpret_cast<ChunkListOwner*>(_mm_cvtsi128_si64(owner));
    const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(ownerB));
    ownerB = reinterpret_cast<ChunkListOwner*>(_mm_cvtsi128_si64(address));
    s32 bytes = count * static_cast<s32>(sizeof(ChunkItem));
    auto* mem = static_cast<ChunkLink*>(PoolAlloc_140A8CD80(poolCtx->m_pHeap, bytes + 0x40));
    if (!mem)
        return nullptr;
    memset(mem, 0, static_cast<size_t>(bytes) + 0x40);
    const __m128i start = _mm_cvtsi64_si128(reinterpret_cast<s64>(mem));
    auto* linkA = reinterpret_cast<ChunkLink*>(_mm_cvtsi128_si64(start));
    u64 next;
    _addcarry_u64(0, sizeof(ChunkLink), reinterpret_cast<u64>(mem), &next);
    auto* linkB = reinterpret_cast<ChunkLink*>(next);
    auto* body = reinterpret_cast<ChunkBody*>(linkB + 1);
    linkA->m_pBody = body;
    linkB->m_pBody = body;
    body->m_p00 = p00;
    body->m_p10 = p10;
    body->m_nCount = count;
    if (ownerA)
    {
        linkA->m_pNext = static_cast<ChunkLink*>(ownerA->m_pHead);
        ownerA->m_pHead = linkA;
    }
    if (ownerB && ownerB->m_pTag != sentinel->m_pSentinel)
    {
        linkB->m_pNext = static_cast<ChunkLink*>(ownerB->m_pHead);
        ownerB->m_pHead = linkB;
    }
    stat->m_nCount += count;
    auto* item = reinterpret_cast<ChunkItem*>(body->m_Items);
    for (s32 i = 0; i < count; ++i, ++item)
    {
        item->m_pStat = stat;
        item->m_pType = g_ItemType_14172C118;
        item->m_nActive = 1;
    }
    return body;
}

// @decomp va=0x140f65bf0 symbol=ChunkNode_Alloc_140F65BF0 status=cleaned name=ChunkNode_Alloc subsys=particles
extern "C" DECOMP_NOINLINE ChunkBody* ChunkNode_Alloc_140F65BF0(
    ChunkListOwner* ownerA,
    ChunkListOwner* ownerB,
    void* p00,
    void* p10,
    ChunkStat* stat,
    ChunkPoolCtx* poolCtx,
    s32 unused,
    s32 count)
{
    return AllocateChunk(g_pSentinel_14172C018, ownerA, ownerB, p00, p10, stat, poolCtx, unused, count);
}

// @decomp va=0x140a8d1a0 symbol=ChunkNode_Alloc_140A8D1A0 status=cleaned name=ChunkNode_Alloc subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE ChunkBody* ChunkNode_Alloc_140A8D1A0(
    ChunkListOwner* ownerA,
    ChunkListOwner* ownerB,
    void* p00,
    void* p10,
    ChunkStat* stat,
    ChunkPoolCtx* poolCtx,
    s32 unused,
    s32 count)
{
    return AllocateChunk(g_pSentinel_1417242E8, ownerA, ownerB, p00, p10, stat, poolCtx, unused, count);
}
