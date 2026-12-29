#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>

namespace
{
struct BaseAnimating
{
    struct Methods
    {
        void* reserved[246];
        int (*GetUpdateFlags)(BaseAnimating*);
    }* methods;
    byte reserved08[0xef4 - 8];
    int updateIndex;
    byte reservedEF8[0xff0 - 0xef8];
    bool updateFlags;
};

struct UpdateRecord
{
    BaseAnimating* entity;
    int flags;
};

struct UpdateList
{
    UpdateRecord* entries;
    s64 capacity, growth;
    int count;
};

struct Allocator
{
    virtual void v0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" UpdateList g_AnimatingUpdates_16434D920;
}

static FORCEINLINE s64 ComputeSize(s64 capacity, s64 growth, s64 required)
{
    if (growth)
    {
        const s64 base = required - 1;
        capacity = (1 + (base / growth)) * growth;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        while (capacity < required)
            capacity *= 2;
    }
    return capacity;
}

// @decomp va=0x1405fb900 symbol=RegisterAnimatingUpdate_1405FB900 status=cleaned name=RegisterAnimatingUpdate subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterAnimatingUpdate_1405FB900(BaseAnimating* entity)
{
    if (entity->updateIndex != -1)
        return;

    UpdateRecord record;
    UpdateList& list = g_AnimatingUpdates_16434D920;
    s64 capacity = list.capacity;
    record.entity = entity;
    const int index = list.count;
    record.flags = 0;
    u64 difference;
    _subborrow_u64(0, s64(index + 1), capacity, &difference);
    const s64 increment = difference;
    if (increment > 0 && list.growth >= 0)
    {
        const s64 required = increment + capacity;
        const s64 growth = list.growth;
        capacity = ComputeSize(capacity, growth, required);
        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                {
                    u64 sum;
                    _addcarry_u64(0, required, capacity, &sum);
                    capacity = s64(sum) / 2;
                }
        }

        UpdateRecord* items = list.entries;
        Allocator* allocator = g_pMemAlloc;
        list.capacity = capacity;
        if (items)
        {
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                items = list.entries;
                capacity = list.capacity;
                g_pMemAlloc = allocator;
            }
            list.entries = static_cast<UpdateRecord*>(allocator->Reallocate(items, capacity * sizeof(*items)));
        }
        else
        {
            const size_t bytes = capacity * sizeof(*items);
            allocator = (Allocator*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)allocator));
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_pMemAlloc = allocator;
            }
            list.entries = static_cast<UpdateRecord*>(allocator->Allocate(bytes));
        }
    }
    ++list.count;
    const intptr_t offset = intptr_t(index) << 4;
    list.entries[index] = record;
    entity->updateIndex = index;
    if (entity->updateFlags && index != -1)
    {
        auto* entry = reinterpret_cast<UpdateRecord*>(reinterpret_cast<byte*>(list.entries) + offset);
        entry->flags = entity->methods->GetUpdateFlags(entity);
    }
}
