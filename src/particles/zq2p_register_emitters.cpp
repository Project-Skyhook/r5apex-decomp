#include "tier0/platform.h"
#include <intrin.h>

namespace ParticleEmitters
{
struct EmitterDefinition;
struct EmitterVector
{
    EmitterDefinition** entries;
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
static FORCEINLINE void Grow(EmitterVector& list, s64 needed)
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
        list.entries = static_cast<EmitterDefinition**>(allocator->Realloc(entries, size * sizeof(EmitterDefinition*)));
    }
    else
    {
        size_t bytes = capacity * sizeof(EmitterDefinition*);
        allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(allocator))));
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.entries = static_cast<EmitterDefinition**>(allocator->Alloc(bytes));
    }
}

struct Registry
{
    byte reserved[0x60];
    EmitterVector emitters;
};
extern "C" Registry* g_Registry_14D4E6D68;

template<bool addRoundingGap = false, bool last = false>
static FORCEINLINE Registry* Append(Registry* registry, EmitterDefinition* system)
{
    EmitterVector& list = registry->emitters;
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
    auto* value = reinterpret_cast<EmitterDefinition*>(address);
    u64 slot;
    _addcarry_u64(0, s64(index), 0, &slot);
    auto* entries = list.entries;
    _ReadBarrier();
    Registry* next = g_Registry_14D4E6D68;
    entries[slot] = value;
    return next;
}

extern "C" EmitterDefinition g_ContinuousEmitter_1422C6818;
extern "C" EmitterDefinition g_InstantaneousEmitter_1422C2878;
extern "C" EmitterDefinition g_InstantaneousDistanceEmitter_1422C68B8;
extern "C" EmitterDefinition g_NoiseEmitter_1422C6798;
extern "C" EmitterDefinition g_MaintainCountEmitter_1422C2998;
extern "C" EmitterDefinition g_DistanceEmitter_1422C27F8;

// @decomp va=0x140aca4b0 symbol=RegisterParticleEmitterDefinitions_140ACA4B0 status=cleaned name=RegisterParticleEmitterDefinitions subsys=particles
extern "C" DECOMP_NOINLINE void RegisterParticleEmitterDefinitions_140ACA4B0()
{
    Registry* registry = g_Registry_14D4E6D68;
    registry = Append<true>(registry, &g_ContinuousEmitter_1422C6818);
    registry = Append<true>(registry, &g_InstantaneousEmitter_1422C2878);
    registry = Append<true>(registry, &g_InstantaneousDistanceEmitter_1422C68B8);
    registry = Append<true>(registry, &g_NoiseEmitter_1422C6798);
    registry = Append(registry, &g_MaintainCountEmitter_1422C2998);
    Append<false, true>(registry, &g_DistanceEmitter_1422C27F8);
}
}
