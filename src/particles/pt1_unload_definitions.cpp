// Source Engine particles: UnloadParticleDefinitions implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ParticleDefinition;
struct ParticleDict
{
    ParticleDefinition** items;
    byte reserved08[0x3a];
    u16 symbolCount;
    byte reserved44[0x3c];
    volatile long lock;
    u32 writerThread;
    ParticleDefinition** pendingItems;
    byte reserved90[0x10];
    int pendingCount;
};
struct ParticleManager
{
    byte reserved[0x100];
    ParticleDict* definitions;
    byte reserved108[0x168];
    int activeCount;
    byte reserved274[0x1c];
    int pendingCount;
};
extern "C" ParticleManager* g_ParticleManager_14D4E6D68;
extern "C" void sub_1404631f0(volatile long*);
extern "C" bool ParticleDict_IsValid_140b1c830(ParticleDict*, u16);
extern "C" void UnloadParticleDefinition_140B11150(ParticleDefinition*);
extern "C" void ResetParticleManager_140B1B520(ParticleManager*);

FORCEINLINE void LockForRead(volatile long* state)
{
    long current;
    if (!(*state & 0x10000) && ((current = *state & 0xffff), _InterlockedCompareExchange(state, current + 1, current) == current))
        return;
    sub_1404631f0(state);
}
FORCEINLINE ParticleDefinition* LookupParticle(ParticleDict* table, u16 index)
{
    if (!ParticleDict_IsValid_140b1c830(table, index))
        return nullptr;

    LockForRead(&table->lock);
    ParticleDefinition* particle = table->items[index];
    _InterlockedDecrement(&table->lock);
    return particle;
}

}

// @decomp va=0x140b1a8c0 symbol=UnloadParticleDefinitions_140B1A8C0 status=cleaned name=UnloadParticleDefinitions subsys=particles
extern "C" DECOMP_NOINLINE void UnloadParticleDefinitions_140B1A8C0()
{
    ParticleManager* manager = g_ParticleManager_14D4E6D68;
    manager->activeCount = 0;
    manager->pendingCount = 0;
    _ReadWriteBarrier();
    ParticleDict* definitions = manager->definitions;
    if (definitions)
    {
        const s64 pendingCount = definitions->pendingCount;
        if (pendingCount > 0)
        {
            s64 index = 0;
            do
            {
                UnloadParticleDefinition_140B11150(manager->definitions->pendingItems[index]);
            } while (++index < pendingCount);
        }

        definitions = manager->definitions;
        LockForRead(&definitions->lock);
        const u16 symbolCount = definitions->symbolCount;
        _InterlockedDecrement(&definitions->lock);
        const int count = symbolCount;
        for (int index = 0; index < count; ++index)
        {
            ParticleDict* table = manager->definitions;
            UnloadParticleDefinition_140B11150(LookupParticle(table, u16(index)));
        }
    }
    ResetParticleManager_140B1B520(manager);
}
