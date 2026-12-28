#include "tier0/platform.h"

namespace W7Physics2
{

extern "C" u32 g_CRC32Table_141315020[256];

static FORCEINLINE u32 HashBuffer(const void* buf, int len)
{
    u32 crc = 0xFFFFFFFFu;
    const u8* p = static_cast<const u8*>(buf);
    while (len--)
        crc = (crc >> 8) ^ g_CRC32Table_141315020[(static_cast<u64>(*p++) ^ crc) & 0xFF];
    return crc;
}

static FORCEINLINE u32 HashBufferKey(const void* buf, int len)
{
    return HashBuffer(buf, len) | 0x80000000u;
}

struct ObjectHashEntry { u32 hash; u32 pad0; void* key; void* value; };
struct ObjectHashTable { int count; u32 mask; u64 pad0; ObjectHashEntry* entries; };

static FORCEINLINE void* FindObjectHash(ObjectHashTable* table, void* object)
{
    u32 h = HashBufferKey(&object, 8);
    u32 mask = table->mask;
    int count = table->count;
    int slot = static_cast<int>(h & mask);
    int probes = 0;
    if (count > 0)
    {
        ObjectHashEntry* entries = table->entries;
        do
        {
            ++probes;
            void* val = entries[slot].value;
            if (!val)
                break;
            if ((entries[slot].hash | 0x80000000u) == h && entries[slot].key == object)
                return val;
            slot = (slot + 1) & static_cast<int>(mask);
        } while (probes < count);
    }
    return nullptr;
}

struct PairHashNode { void* object; u16 pad0; u16 next; u32 pad1; };
struct PairHashBucket { u16 head; u16 pad0; u16 pad1; u16 a; u16 b; };
struct ObjectPairHashVtbl { void* fn[3]; bool (*HasPair)(void*, void*, void*); };
struct ObjectPairHash
{
    ObjectPairHashVtbl* vtbl;
    u64 pad0;
    void* m_pPairHash;
    ObjectHashTable* m_pObjectHash;
    PairHashNode* m_pNodes;
    u64 pad1[2];
    PairHashBucket* m_pBuckets;
    u16 m_nBucketCount;
    u8 pad2[0x18];
    u16 m_nMaxBucket;
};

extern "C" void* HashLookup_14058a7b0(void* hash, const void* key, u32 hashVal);

struct Node16_16 { u8 data[8]; u16 prev; u16 next; u32 pad; };
struct Bucket16_10 { u16 head; u16 tail; u16 count; u16 a; u16 b; };
struct MultiList16_16
{
    Node16_16* nodes;     // 0x00
    u64 pad0[2];          // 0x08
    Bucket16_10* buckets; // 0x18
    u64 pad1[5];          // 0x20
    u16* backRefs;        // 0x48
    u32 pad2;             // 0x50
    int numAllocated;     // 0x54
};

struct ColorRGBA { u8 r, g, b, a; };

struct Vec4 { float x, y, z, w; };
struct PackedHull
{
    u8 pad0[0x10];
    Vec4** pVerts;     // 0x10
    u64 pad1;          // 0x18
    Vec4** pPlanes;    // 0x20
    int vertCount;     // 0x28
    u32 pad2;          // 0x2C
    int planeCount;    // 0x30
    u32 pad3;          // 0x34
    u64 pad4;          // 0x38
    void* pPacked;     // 0x40
};

struct PackedHeader
{
    int planeEndOffset;
    int pad0;
    u32 flags;
    u16 planeCount;
    u16 pad1;
};

struct PadBlock
{
    u8 rows[16][16]; // 0x100
    u32 count;       // 0x100
    u8 pad[0x0C];    // 0x104
};

struct PadContainer
{
    PadBlock blocks[2];
    u8 pad[0x50];
    u32 dirtyMask; // 0x270
};

struct BitPackState
{
    u8 pad0[0x02];
    u8 bits[2];
    u32 field4;
    u32 pad1;
    u32 fieldC;
};

}
using namespace W7Physics2;

// @decomp va=0x140588860 symbol=W7_HashLookup8 status=matched name=sub_140588860 subsys=physics
extern "C" DECOMP_NOINLINE void* W7_HashLookup8(void* hash, const void* key)
{
    return HashLookup_14058a7b0(hash, key, HashBufferKey(key, 8));
}

// @decomp va=0x14054e810 symbol=W7_HashBuffer12 status=matched name=sub_14054e810 subsys=physics
extern "C" DECOMP_NOINLINE u32 W7_HashBuffer12(void* unused, const void* key)
{
    (void)unused;
    return HashBufferKey(key, 12);
}

// @decomp va=0x14058e5e0 symbol=W7_PairHash_HasObject status=matched name=CObjectPairHash::vfunc_5 subsys=physics
extern "C" DECOMP_NOINLINE bool W7_PairHash_HasObject(ObjectPairHash* self, void* object)
{
    return FindObjectHash(self->m_pObjectHash, object) != nullptr;
}

// @decomp va=0x1405aa3f0 symbol=W7_PadBlockRows status=matched name=sub_1405aa3f0 subsys=physics
extern "C" DECOMP_NOINLINE void W7_PadBlockRows(PadContainer* self, u32 blockIdx)
{
    PadBlock& blk = self->blocks[blockIdx];
    u32 count = blk.count;
    if (!count)
        return;

    u32 pad = (0u - count) & 3u;
    for (u32 i = 0; i < pad; ++i)
    {
        *reinterpret_cast<Vec4*>(blk.rows[blk.count + i]) = *reinterpret_cast<Vec4*>(blk.rows[blk.count - 1]);
    }
    u32 base = static_cast<u32>(blockIdx * 4);
    u32 chunks = (blk.count + pad) >> 2;
    self->dirtyMask |= (1u << (base + chunks)) - (1u << base);
}

namespace W7PhysB2
{
struct Node16_10 { u8 data[6]; u16 prev; u16 next; };
struct UtlLL16_10
{
    Node16_10* memory;
    u16 allocCount;
    u16 growSize;
    u8 pad0[0x0C];
    u16 head;
    u16 tail;
    u16 firstFree;
    u16 elemCount;
    u16 numAlloc;
    u16 maxElem;
};

struct SurfacePropEntry
{
    u8 pad0[0x10];
    u16 handle;
    u8 pad1[0x66];
};

struct PhysicsSurfaceProps
{
    u8 pad0[0x70];
    SurfacePropEntry* entries;
    u64 pad1[2];
    int count;
    u8 pad2[0x140];
    int defaultIndex;
};

struct SurfaceFontEntry
{
    void* key;
    u8 data[0x100];
};

struct MatSystemSurfacePart
{
    u8 pad0[0x101B0];
    SurfaceFontEntry* entries;
    u64 pad1[2];
    int count;
};

struct CVarBucket
{
    u8 pad0[0x18];
    void* next;
};
struct CVarList
{
    void** items;
    u64 pad0[2];
    int count;
};
struct CVarIter
{
    void* vtbl;
    u64 pad0;
    CVarList* list;
    int index;
    u32 pad1;
    CVarBucket* current;
};
struct CVarPair { int index; u32 pad; void* ptr; };

struct BinEntry { u32 key; u32 val; };
struct BinTable
{
    u8 pad0[0xA0];
    BinEntry* items;
    u64 pad1[2];
    int count;
};
}
using namespace W7PhysB2;

// @decomp va=0x140545f50 symbol=W7_Surface_FindFontEntry status=matched name=CMatSystemSurface::vfunc_130 subsys=physics
extern "C" DECOMP_NOINLINE void* W7_Surface_FindFontEntry(const MatSystemSurfacePart* self, void* key)
{
    for (int i = 0; i < self->count; ++i)
    {
        if (self->entries[i].key == key)
        {
            if (i != -1)
                return self->entries[i].data;
            return nullptr;
        }
    }
    return nullptr;
}

// @decomp va=0x1405a28a0 symbol=W7_BinSearch24 status=matched name=sub_1405a28a0 subsys=physics
extern "C" DECOMP_NOINLINE BinEntry* W7_BinSearch24(const BinTable* self, u32 key)
{
    BinEntry* bounds[2];
    bounds[0] = self->items;
    bounds[1] = self->items + self->count;
    while (bounds[0] != bounds[1])
    {
        BinEntry* mid = bounds[0] + (bounds[1] - bounds[0]) / 2;
        int diff = static_cast<int>(mid->key & 0xFFFFFFu) - static_cast<int>(key);
        if (diff == 0)
            return mid;
        bounds[diff > 0] = mid + (diff <= 0);
    }
    return nullptr;
}
