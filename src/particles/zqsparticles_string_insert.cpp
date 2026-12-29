// Inserts a string and grows the script VM table when needed.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct String;
struct Bucket
{
    String* string;
    u64 hash;
    int head;
    int next;
};
struct StringTable
{
    Bucket* entries;
    int level;
    int capacity;
    int count;
    int context;
};
struct Allocator
{
    struct
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* g_AllocatorInstance_16A27E000;
extern "C" volatile long g_AllocatorLock_16721507C;
extern "C" bool g_TimerSet_1696CC5B9;
extern "C" byte g_AllocatorStorage_167F4D240[];
extern "C" Allocator* ConstructAllocator_140461980(void*);
extern "C" unsigned (*g_TimeBeginPeriod_141296DE0)(unsigned);
extern "C" void (*g_Sleep_1412968F8)(unsigned);
extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_ScriptBytes_14D4F38F8;
extern "C" void AllocateBuckets_140B349D0(StringTable*);

template<class T>
static FORCEINLINE T* CopyPointer(T* pointer)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(pointer))));
}

static FORCEINLINE Allocator* InitializeAllocator()
{
    if (_InterlockedCompareExchange(&g_AllocatorLock_16721507C, 1, 0) != 0)
    {
        Allocator* allocator = g_AllocatorInstance_16A27E000;
        while (!allocator)
        {
            if (!g_TimerSet_1696CC5B9)
            {
                g_TimerSet_1696CC5B9 = true;
                g_TimeBeginPeriod_141296DE0(1);
            }
            g_Sleep_1412968F8(0);
            allocator = g_AllocatorInstance_16A27E000;
        }
        return allocator;
    }

    auto* allocator = ConstructAllocator_140461980(g_AllocatorStorage_167F4D240);
    g_AllocatorInstance_16A27E000 = allocator;
    return allocator;
}
}

// @decomp va=0x140b34a60 symbol=InsertScriptString_140B34A60 status=matched name=InsertScriptString subsys=particles
extern "C" DECOMP_NOINLINE void InsertScriptString_140B34A60(StringTable* table, String* string, u64 hash, int bucket)
{
    const int capacity = table->capacity;
    auto* entries = table->entries;
    int* head = &entries[bucket].head;
    const int oldHead = *head;
    int next = bucket - 100000000 + oldHead;
    int* link = head;
    int index = bucket % capacity;
    auto* target = &entries[index];
    if (target->string)
    {
        int probe = bucket;
        do
        {
            if (index == next && *link)
            {
                link = &target->next;
                bucket = next;
                next += *link;
            }
            index = ++probe % capacity;
            target = &entries[index];
        } while (target->string);
    }

    if (CopyPointer(link) == head)
    {
        if (oldHead)
            target->next = oldHead - index + (bucket - 100000000);
        *head = index - bucket + 100000000;
    }
    else
    {
        if (*link)
            target->next = *link - index + bucket;
        *link = index - bucket;
    }
    target->string = string;
    target->hash = hash;
    ++table->count;
    const int oldCapacity = table->capacity;
    if (table->count * 2 <= oldCapacity)
        return;

    ++table->level;
    auto* previous = table->entries;
    table->count = 0;
    AllocateBuckets_140B349D0(table);
    for (int i = 0; i < oldCapacity; ++i)
    {
        const auto& entry = previous[i];
        if (entry.string)
            InsertScriptString_140B34A60(table, entry.string, entry.hash, static_cast<unsigned>(entry.hash % table->capacity));
    }
    auto* counter = &g_ContextBytes_14D4F3900[table->context];
    const unsigned bytes = static_cast<unsigned>(oldCapacity) * sizeof(Bucket);
    *counter -= bytes;
    g_ScriptBytes_14D4F38F8 -= bytes;
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = InitializeAllocator();
    allocator->methods->Free(CopyPointer(allocator), CopyPointer(static_cast<void*>(previous)));
}
