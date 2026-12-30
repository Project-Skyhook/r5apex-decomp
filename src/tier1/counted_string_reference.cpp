#include <intrin.h>
#include "tier0/memalloc.h"
#include <string.h>

namespace
{
struct PoolEntry
{
    char* value;
    unsigned next : 24;
    unsigned refs : 8;
};
template<typename T> struct PoolVector
{
    T* data;
    ptrdiff_t capacity, grow;
    int count;
};
struct RefPool
{
    void* vtable;
    PoolVector<int> buckets;
    PoolVector<PoolEntry> entries;
    int freeHead;
};
}

extern "C" void AddPoolEntry_140481800(PoolVector<PoolEntry>*);

extern "C" unsigned HashAligned_14046CB70(const char*);
extern "C" unsigned HashUnaligned_14046CC50(const char*);
#include "tier1/stricmp.h"

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

// @decomp va=0x14047c220 symbol=RefPool_Reference status=cleaned name=CCountedStringPool::ReferenceStringHandle subsys=engine_core
extern "C" DECOMP_NOINLINE int RefPool_Reference(RefPool* p, const char* text)
{
    auto hash = (uintptr_t(text) & 3) ? HashUnaligned_14046CC50 : HashAligned_14046CB70;
    int bucket = hash(text) % p->buckets.count;
    int i = p->buckets.data[bucket];
    while (i)
    {
        const PoolEntry* entries = p->entries.data;
        if (!Compare_140466D30(text, entries[i].value))
            break;
        i = entries[i].next;
    }
    if (i)
    {
        if (p->entries.data[i].refs < 255)
            ++p->entries.data[i].refs;
        return i;
    }

    unsigned slotBits;
    _addcarry_u32(0, p->freeHead, 0, &slotBits);
    int slot = static_cast<int>(slotBits);
    if (slot)
        p->freeHead = p->entries.data[slot].next;
    else
    {
        slot = p->entries.count;
        AddPoolEntry_140481800(&p->entries);
    }
    PoolEntry& entry = p->entries.data[slot];
    entry.refs = 1;
    entry.next = p->buckets.data[bucket];
    p->buckets.data[bucket] = slot;
    size_t n = strlen(text);
    entry.value = static_cast<char*>(MemAlloc_Get()->AllocImpl(n + 1));
    strcpy(entry.value, text);
    return slot;
}
