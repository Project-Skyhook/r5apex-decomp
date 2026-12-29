#include "tier0/platform.h"

namespace PhysPairHashImpl
{

extern "C" u32 g_CRC32Table_141315020[256];
extern "C" void* g_pMemAlloc_14d40b538;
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
using namespace PhysPairHashImpl;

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

