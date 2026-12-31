#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct SRWLock
{
    void* state;
};
struct Entry
{
    u64 key;
    void* value;
};
struct ResourceTable
{
    u64 reserved;
    Entry* entries;
    s32* volatile slots;
    u32 freeIndex;
    u32 entryCount;
    u32 insertedIndex;
    u32 insertedSlot;
    u32 slotMask;
    u32 padding;
    SRWLock lock;
};

static_assert(offsetof(ResourceTable, lock) == 0x30, "Resource lock offset");
static_assert(sizeof(Entry) == 16, "Resource entry stride");

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(SRWLock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(SRWLock*);
}

// @decomp va=0x14043b9a0 symbol=FindOrReserveResource_14043B9A0 status=cleaned name=FindOrReserveResource subsys=rendering
extern "C" DECOMP_NOINLINE Entry* FindOrReserveResource_14043B9A0(ResourceTable* table, u64 key, bool* inserted)
{
    u32 slot = static_cast<u32>(key);
    u32 candidate = 0;
    u32 firstFreeMask = ~0u;
    Entry* entries = table->entries;
    for (;;)
    {
        slot &= table->slotMask;
        const s32 index = table->slots[slot];
        if (index >= 0)
        {
            Entry* entry = &entries[index];
            if (entry->key == key)
            {
                *inserted = false;
                return entry;
            }
        }
        else
        {
            firstFreeMask &= slot;
            candidate |= firstFreeMask;
            if (index == -1)
                break;
            firstFreeMask = 0;
        }
        ++slot;
    }

    // Recheck the key under the lock before reserving the first free slot.
    SRWLock* lock = &table->lock;
    AcquireSRWLockExclusive(lock);
    entries = table->entries;
    u32 firstFree = 0;
    u32 acceptSlot = ~0u;
    for (;;)
    {
        candidate &= table->slotMask;
        const s32 index = PointerOps::ThroughSimd(table->slots)[candidate];
        if (index >= 0)
        {
            Entry* entry = &entries[index];
            if (entry->key == key)
            {
                ReleaseSRWLockExclusive(PointerOps::ThroughCarry(lock));
                *inserted = false;
                return entry;
            }
        }
        else
        {
            acceptSlot = (acceptSlot & candidate) | firstFree;
            firstFree = acceptSlot;
            if (index == -1)
                break;
            acceptSlot = 0;
        }
        ++candidate;
    }

    const u32 index = table->freeIndex;
    const u32 entryCount = table->entryCount;
    Entry* entry = &table->entries[index];
    table->insertedIndex = index;
    auto* owner = PointerOps::ThroughSimd(table);
    table->insertedSlot = acceptSlot;
    u32 next;
    if (index == entryCount)
    {
        table->entryCount = entryCount + 1;
        next = index + 1;
    }
    else
    {
        next = static_cast<u32>(entry->key);
    }
    owner->freeIndex = next;

    // The caller completes the insertion while holding the lock.
    *inserted = true;
    return entry;
}
