#include "tier0/platform.h"
#include <intrin.h>

namespace RegisterTables
{
struct GameSystem;
struct SystemVector
{
    GameSystem** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

template<bool addRoundingGap>
static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        if (addRoundingGap)
        {
            s64 remainder = previous % grow;
            s64 gap = grow - remainder;
            u64 result;
            _addcarry_u64(0, gap, previous, &result);
            return result;
        }
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

template<bool addRoundingGap>
static FORCEINLINE void Grow(SystemVector& list, s64 needed)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 capacity = CalcCapacity<addRoundingGap>(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    _WriteBarrier();
    auto* existing = list.entries;
    if (existing)
    {
        auto* entries = existing;
        s64 size = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            entries = list.entries;
            g_Allocator_14D40B538 = allocator;
        }
        list.entries = static_cast<GameSystem**>(allocator->Realloc(entries, size * sizeof(GameSystem*)));
    }
    else
    {
        size_t bytes = capacity * sizeof(GameSystem*);
        allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(allocator))));
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.entries = static_cast<GameSystem**>(allocator->Alloc(bytes));
    }
}

struct Registry
{
    SystemVector input;
    byte reserved[0xc0 - sizeof(SystemVector)];
    SystemVector output;
};
extern "C" Registry* g_Registry_14D4E6D68;

template<bool addRoundingGap = false, bool last = false>
static FORCEINLINE Registry* Append(Registry* registry, GameSystem* system)
{
    SystemVector& list = registry->input;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow<addRoundingGap>(list, s64(index + 1));
    ++list.count;
    if (last)
    {
        list.entries[index] = system;
        return nullptr;
    }

    size_t address;
    _addcarry_u64(0, size_t(system), 0, &address);
    auto* value = reinterpret_cast<GameSystem*>(address);
    u64 slot;
    _addcarry_u64(0, s64(index), 0, &slot);
    auto* entries = list.entries;
    _ReadBarrier();
    Registry* next = g_Registry_14D4E6D68;
    entries[slot] = value;
    return next;
}

extern "C" GameSystem g_System_1422D4BA8;
extern "C" GameSystem g_System_1422D4968;
extern "C" GameSystem g_System_1422D4E08;
extern "C" GameSystem g_System_1422D4A88;
extern "C" GameSystem g_System_1422D48E8;
extern "C" GameSystem g_System_1422D4B08;
extern "C" GameSystem g_System_1422D4568;
extern "C" GameSystem g_System_1422D4728;

// @decomp va=0x140afb4d0 symbol=RegisterTables_140AFB4D0 status=cleaned name=RegisterTables subsys=particles
extern "C" DECOMP_NOINLINE void RegisterTables_140AFB4D0()
{
    Registry* registry = g_Registry_14D4E6D68;
    registry = Append(registry, &g_System_1422D4BA8);
    registry = Append(registry, &g_System_1422D4968);
    registry = Append(registry, &g_System_1422D4E08);
    registry = Append(registry, &g_System_1422D4A88);
    registry = Append<true>(registry, &g_System_1422D48E8);
    registry = Append<true>(registry, &g_System_1422D4B08);
    registry = Append<true>(registry, &g_System_1422D4568);
    Append<true, true>(registry, &g_System_1422D4728);
}
}
