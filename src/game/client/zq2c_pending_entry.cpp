#include "tier0/platform.h"
#include <intrin.h>
#include <new>
#include <emmintrin.h>

namespace
{
#pragma pack(push, 8)
struct EntrySnapshot
{
    volatile __m128 value;
};
#pragma pack(pop)

struct PendingEntry
{
    bool pending;
    bool mode;
    byte reserved[6];
    void* payload;
};

static_assert(sizeof(PendingEntry) == sizeof(__m128), "Pending entry size");

struct UpdateList
{
    PendingEntry* entries;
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
extern "C" UpdateList g_PendingEntries_164323228;
extern "C" unsigned g_MainThread_1641E443C;
extern "C" PendingEntry g_PendingEntry_16434FCE8;
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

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

// @decomp va=0x1405f0b60 symbol=QueuePendingEntry_1405F0B60 status=cleaned name=QueuePendingEntry subsys=client_entities
extern "C" DECOMP_NOINLINE void QueuePendingEntry_1405F0B60(void*, bool mode, void* payload)
{
    if (GetCurrentThreadId() != g_MainThread_1641E443C)
        return;

    __m128 value = _mm_loadu_ps(reinterpret_cast<const float*>(&g_PendingEntry_16434FCE8));
    alignas(8) byte record[sizeof(PendingEntry)];
    new (record) EntrySnapshot{ value };
    UpdateList& list = g_PendingEntries_164323228;
    s64 capacity = list.capacity;
    const int index = list.count;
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

        PendingEntry* items = list.entries;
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
            auto* result = static_cast<PendingEntry*>(allocator->Reallocate(items, capacity * sizeof(*items)));
            value = _mm_loadu_ps(reinterpret_cast<const float*>(record));
            _ReadWriteBarrier();
            list.entries = result;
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
            auto* result = static_cast<PendingEntry*>(allocator->Allocate(bytes));
            value = _mm_loadu_ps(reinterpret_cast<const float*>(record));
            _ReadWriteBarrier();
            list.entries = result;
        }
    }
    ++list.count;
    _mm_storeu_ps(reinterpret_cast<float*>(&list.entries[index]), value);
    g_PendingEntry_16434FCE8.pending = true;
    g_PendingEntry_16434FCE8.mode = mode;
    g_PendingEntry_16434FCE8.payload = payload;
}
