#include "tier0/pointer_bits.h"
#include <stddef.h>

namespace
{
struct ParticleDefinition
{
    byte reserved[0xb8];
    bool loaded;
};
struct ParticleTable
{
    ParticleDefinition** items;
    byte reserved08[0x3a];
    u16 symbolCount;
    byte reserved44[0x3c];
    volatile long lock;
    u32 writerThread;
    ParticleDefinition** pending;
    byte reserved90[0x10];
    int pendingCount;
};

static_assert(offsetof(ParticleTable, lock) == 0x80, "Dictionary read lock");
static_assert(offsetof(ParticleTable, pendingCount) == 0xa0, "Pending definitions");

extern "C" ParticleTable* g_ParticleTable_165DB1A40;
extern "C" byte g_ParticlePools_165DB1A48[];
extern "C" byte g_ParticleStorage_165DB1A68[];
extern "C" void ParticlePoolVec_Purge_140b1cbf0(void*);
extern "C" void sub_140480600(void*);
extern "C" void CThreadSpinRWLock_LockForRead_1404631F0(volatile long*);
extern "C" bool ParticleDict_IsValid_140b1c830(ParticleTable*, u16);

static FORCEINLINE void LockForRead(volatile long* state)
{
    long current;
    if (!(*state & 0x10000) && ((current = *state & 0xffff),
            _InterlockedCompareExchange(PointerOps::ThroughSimd(state), current + 1, current) == current))
        return;
    CThreadSpinRWLock_LockForRead_1404631F0(state);
}

static FORCEINLINE ParticleDefinition* LookupParticle(ParticleTable* table, u16 index)
{
    if (!ParticleDict_IsValid_140b1c830(table, index))
        return nullptr;
    LockForRead(&table->lock);
    ParticleDefinition* particle = table->items[index];
    _InterlockedDecrement(&table->lock);
    return particle;
}
}

// @decomp va=0x140f4f5d0 size=286 symbol=ResetParticleTable_140F4F5D0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void ResetParticleTable_140F4F5D0()
{
    ParticlePoolVec_Purge_140b1cbf0(g_ParticlePools_165DB1A48);
    sub_140480600(g_ParticleStorage_165DB1A68);
    ParticleTable* table = g_ParticleTable_165DB1A40;
    if (table)
    {
        const s64 pendingCount = table->pendingCount;
        if (pendingCount > 0)
        {
            s64 index = 0;
            do
            {
                table->pending[index]->loaded = false;
                table = g_ParticleTable_165DB1A40;
            } while (++index < pendingCount);
        }
        LockForRead(&table->lock);
        const u16 symbolCount = table->symbolCount;
        _InterlockedDecrement(&table->lock);
        // Each symbol in this range must have a live definition during reset.
        const int count = symbolCount;
        for (int index = 0; index < count; ++index)
        {
            ParticleTable* current = g_ParticleTable_165DB1A40;
            LookupParticle(current, u16(index))->loaded = false;
        }
    }
}
