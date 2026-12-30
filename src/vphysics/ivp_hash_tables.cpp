// IVP hash tables, VHash lifecycle, object pair hashing, and binary search helpers.

#include "tier0/platform.h"
#include <cstring>

namespace PhysHashLookupImpl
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

struct CollisionSet { byte data[0x88]; };
struct PhysicsInterface
{
    void** methods;
    CollisionSet* sets;
    byte pad10[0x10];
    int count;
    ObjectHashTable* table;
};

// @decomp va=0x14058f4b0 symbol=CPhysicsInterface_FindCollisionSet status=cleaned name=CPhysicsInterface::FindCollisionSet subsys=physics
extern "C" DECOMP_NOINLINE CollisionSet* CPhysicsInterface_FindCollisionSet(PhysicsInterface* self, u32 id)
{
    if (self->table)
    {
        void* key = reinterpret_cast<void*>(static_cast<size_t>(id));
        void* value = FindObjectHash(self->table, key);
        const int index = static_cast<int>(reinterpret_cast<ptrdiff_t>(value));
        if (index > 0 && index <= self->count)
            return &self->sets[index - 1];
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
namespace PhysHashLookupImpl {

// @decomp va=0x140588860 symbol=PhysHash_Lookup8 status=cleaned name=PhysHash::Lookup8 subsys=physics
extern "C" DECOMP_NOINLINE void* PhysHash_Lookup8(void* hash, const void* key)
{
    return HashLookup_14058a7b0(hash, key, HashBufferKey(key, 8));
}

// @decomp va=0x14054e810 symbol=PhysHash_Buffer12 status=cleaned name=PhysHash::Buffer12 subsys=physics
extern "C" DECOMP_NOINLINE u32 PhysHash_Buffer12(void* unused, const void* key)
{
    (void)unused;
    return HashBufferKey(key, 12);
}

// @decomp va=0x14058e5e0 symbol=CObjectPairHash_HasObject status=cleaned name=CObjectPairHash::HasObject subsys=physics
extern "C" DECOMP_NOINLINE bool CObjectPairHash_HasObject(ObjectPairHash* self, void* object)
{
    return FindObjectHash(self->m_pObjectHash, object) != nullptr;
}

// @decomp va=0x1405aa3f0 symbol=Phys_PadBlockRows status=cleaned name=PadContainer::PadBlockRows subsys=physics
extern "C" DECOMP_NOINLINE void Phys_PadBlockRows(PadContainer* self, u32 blockIdx)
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

namespace PhysSearchImpl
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
namespace PhysSearchImpl {

// @decomp va=0x140545f50 symbol=CMatSystemSurface_FindFontEntry status=cleaned name=CMatSystemSurface::FindFontEntry subsys=physics
extern "C" DECOMP_NOINLINE void* CMatSystemSurface_FindFontEntry(const MatSystemSurfacePart* self, void* key)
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

// @decomp va=0x1405a28a0 symbol=Phys_BinSearch24 status=cleaned name=BinTable::Find24BitKey subsys=physics
extern "C" DECOMP_NOINLINE BinEntry* Phys_BinSearch24(const BinTable* self, u32 key)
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
} // namespace PhysSearchImpl
} // namespace PhysHashLookupImpl

// ---------------------------------------------------------------------------

namespace PhysPairHashImpl
{

extern "C" void* g_pMemAlloc_14d40b538;
extern "C" u32 g_CRC32Table_141315020[256];
extern "C" void* CreateGlobalMemAlloc_140462930();
extern "C" void* HashLookup_140588860(void* hash, const void* key);
extern "C" void* HashRemove_14058a640(void* hash, const void* key, u32 hashVal);
extern "C" void HashInsert_14058a570(void* hash, const void* key, u32 hashVal);
extern "C" void FreeSmall_14117fcf0(void* ptr, int size);
extern "C" void PairUnlink_14058da80(void* self, void* a, void* b);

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

static FORCEINLINE int FindObjectHashU32(ObjectHashTable* table, u32 key)
{
    u32 h = HashBufferKey(&key, 4);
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
            if ((entries[slot].hash | 0x80000000u) == h && entries[slot].key == reinterpret_cast<void*>(static_cast<u64>(key)))
                return static_cast<int>(reinterpret_cast<s64>(val));
            slot = (slot + 1) & static_cast<int>(mask);
        } while (probes < count);
    }
    return 0;
}

struct PairNode { void* object; u16 pad0; u16 next; u32 pad1; };
struct PairBucket { u16 head; u16 pad0; u16 pad1; u16 prev; u16 next; };
struct PairHashVtbl { void* fn[3]; bool (*HasPair)(void*, void*, void*); };
struct ObjectPairHash
{
    PairHashVtbl* vtbl;
    u64 pad0;
    void* m_pPairHash;              // 0x10
    ObjectHashTable* m_pObjectHash; // 0x18
    PairNode* m_pNodes;             // 0x20
    u64 pad1[2];                    // 0x28
    PairBucket* m_pBuckets;         // 0x38
    u16 m_nBucketCount;             // 0x40
    u8 pad2[0x18];                  // 0x42
    u16 m_nMaxBucket;               // 0x5A
};

struct PhysIface
{
    u8 pad0[0x08];
    void* m_pItems;                 // 0x08
    u8 pad1[0x10];                  // 0x10
    int m_nItemCount;               // 0x20
    u32 pad2;
    ObjectHashTable* m_pHash;       // 0x28
};

struct PairKey { void* a; void* b; };
struct PairMgr { u64 pad; void* m_pHash; };

}
namespace PhysPairHashImpl {

// @decomp va=0x14058e220 symbol=CObjectPairHash_GetPairCount status=cleaned name=CObjectPairHash::GetPairCount subsys=physics
extern "C" DECOMP_NOINLINE int CObjectPairHash_GetPairCount(ObjectPairHash* self, void* object)
{
    void* found = FindObjectHash(self->m_pObjectHash, object);
    u16 bucket = found ? static_cast<u16>(reinterpret_cast<u64>(found)) : 0xFFFF;
    if (bucket < self->m_nBucketCount && bucket <= self->m_nMaxBucket)
    {
        PairBucket* b = &self->m_pBuckets[bucket];
        if (b->prev != bucket || b->next == bucket)
        {
            int count = 0;
            for (u16 idx = b->head; idx != 0xFFFF; idx = self->m_pNodes[idx].next)
                ++count;
            return count;
        }
    }
    return 0;
}
} // namespace PhysPairHashImpl

// ---------------------------------------------------------------------------

// IVP hash table constructor and destructor


namespace IvpVHashImpl
{
    struct IMemAlloc
    {
        virtual void V00();
        virtual void* Alloc(u64 sz);       // +0x08
        virtual void V02();
        virtual void V03();
        virtual void V04();
        virtual void Free(void* p);        // +0x28
    };

    extern IMemAlloc* g_pMemAlloc;
    extern IMemAlloc* CreateGlobalMemAlloc();

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return g_pMemAlloc;
    }

    struct IVP_VHash_Store_Elem
    {
        u32 hash_index;
        u32 _pad;
        void* elem;
    };

    struct IVP_VHash
    {
        s32 buffersize_minus_one;   // +0x08
        u32 nelems;                 // +0x0C (low 24 bits = nelems, high 8 bits = dont_free)
        IVP_VHash_Store_Elem* elems;// +0x10

        virtual ~IVP_VHash();
        IVP_VHash(s32 size);
    };

    // @decomp va=0x14058a400 symbol=??1IVP_VHash@IvpVHashImpl@@UEAA@XZ status=cleaned name=IVP_VHash::~IVP_VHash subsys=physics
    IVP_VHash::~IVP_VHash()
    {
        if (!(nelems & 0xFF000000u))
        {
            IVP_VHash_Store_Elem* p = elems;
            if (p)
            {
                MemAlloc()->Free(p);
                elems = nullptr;
            }
        }
    }

    // @decomp va=0x14058a330 symbol=??0IVP_VHash@IvpVHashImpl@@QEAA@H@Z status=cleaned name=IVP_VHash::IVP_VHash subsys=physics
    IVP_VHash::IVP_VHash(s32 size)
    {
        nelems &= 0xFF000000u;
        buffersize_minus_one = size - 1;
        s32 byteSize = size * static_cast<s32>(sizeof(IVP_VHash_Store_Elem));
        IMemAlloc* a = g_pMemAlloc;
        reinterpret_cast<u8*>(&nelems)[3] = 0;
        if (!a)
        {
            a = CreateGlobalMemAlloc();
            g_pMemAlloc = a;
        }
        void* mem = a->Alloc(static_cast<s64>(byteSize));
        std::memset(mem, 0, static_cast<s64>(byteSize));
        elems = static_cast<IVP_VHash_Store_Elem*>(mem);
    }
}

// ---------------------------------------------------------------------------

// IVP hash initialization and QHull set replace helpers

namespace PhysIvpQHullImpl
{
    struct IMemAlloc
    {
        virtual void V00();
        virtual void* Alloc(u64 sz); // +0x08
    };
    extern IMemAlloc* g_pMemAlloc;
    extern IMemAlloc* CreateGlobalMemAlloc();
    extern void* MemSet(void* dst, int val, u64 n);

    struct HashTable8
    {
        s32 mask;     // +0x00
        s32 capacity; // +0x04
        void** table; // +0x08
    };

    struct HashStore18
    {
        s32 capacity; // +0x00
        s32 mask;     // +0x04
        s32 count;    // +0x08
        s32 pad0C;
        void** table; // +0x10
        void* extra;  // +0x18
    };

    struct SetT
    {
        s32 maxsize; // +0x00
        u32 pad04;
        union
        {
            void* p[1];
            struct
            {
                s32 actualsize;
            } s;
        } e; // +0x08
    };

    extern "C" void QHull_PrintFunc(const char* fmt, ...);
    extern "C" void QHull_PrintSet(void* fp, const char* str, SetT* set);
    extern "C" [[noreturn]] void QHull_ErrExit(int exitcode, void* facet, void* ridge);
    extern "C" void* g_qh_ferr;
}

namespace PhysIvpQHullImpl {

// @decomp va=0x1405898d0 symbol=IVP_HashTable_Init status=cleaned name=IVP_HashTable_Init subsys=physics
extern "C" DECOMP_NOINLINE HashTable8* IVP_HashTable_Init(HashTable8* self, s32 size, s32 mask, void** tablePtr)
{
    IMemAlloc* alloc = g_pMemAlloc;
    s32 bytes = size * 8;
    self->capacity = size;
    self->mask = mask;
    self->table = tablePtr;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(bytes);
    MemSet(mem, 0, bytes);
    *reinterpret_cast<void**>(&self[1]) = mem;
    return self;
}

// @decomp va=0x14058a850 symbol=IVP_HashStore_Init status=cleaned name=IVP_HashStore_Init subsys=physics
extern "C" DECOMP_NOINLINE HashStore18* IVP_HashStore_Init(HashStore18* self, s32 size)
{
    self->capacity = size;
    self->mask = size - 1;
    s32 bytes = size * 24;
    self->count = 0;
    self->extra = nullptr;
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* mem = g_pMemAlloc->Alloc(bytes);
    MemSet(mem, 0, bytes);
    self->table = static_cast<void**>(mem);
    return self;
}

// @decomp va=0x140584550 symbol=qh_setreplace status=cleaned name=qh_setreplace subsys=physics
extern "C" DECOMP_NOINLINE void qh_setreplace(SetT* set, void* oldelem, void* newelem)
{
    void** elemp = &set->e.p[0];
    void* elem = *elemp;
    while (elem != oldelem)
    {
        if (!elem)
            goto not_found;
        elem = *++elemp;
    }
    if (elem)
    {
        *elemp = newelem;
        return;
    }
not_found:
    QHull_PrintFunc("qhull internal error (qh_setreplace): elem %p not found in set\n", oldelem);
    QHull_PrintSet(g_qh_ferr, "", set);
    QHull_ErrExit(5, nullptr, nullptr);
}
} // namespace PhysIvpQHullImpl