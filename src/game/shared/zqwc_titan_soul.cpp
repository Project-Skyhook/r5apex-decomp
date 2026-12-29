// Titan NPC: constructs and initializes a TitanSoul entity and its vtable.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ChangeList
{
    char pad[64];
    short flags[1];
};
struct TitanSoul
{
    void* table;
    char pad[0x50];
    volatile short index;
    char pad5a[0xb10 - 0x5a];
    volatile int id;
    byte reserved[0x28];
    volatile int state;
    byte pad40[0x13];
    volatile bool active;
    volatile int values[5];
    byte gap[8];
    struct Timed
    {
        void* volatile table;
        int index;
        volatile float data[3];
    } timed[10];
    struct Endless
    {
        void* volatile table;
        int index;
        float strength;
    } endless[10];
    volatile unsigned handle;
};
struct TitanSoulList
{
    TitanSoul** memory;
    long long capacity;
    long long growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual TitanSoul** Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual TitanSoul** Reallocate(TitanSoul** memory, unsigned long long size) = 0;
};
}
extern "C" ChangeList** g_ChangeLists_14D4EC368;
extern "C" void* g_TitanSoulTable_1415B0140[];
extern "C" void InitBase_140CE3770(TitanSoul*, int);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" TitanSoulList g_TitanSoulList_165C19898;

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(TitanSoulList& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 current = _mm_cvtsi128_si64(_mm_cvtsi64_si128(list.capacity));
    s64 needed = extra + current;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.memory)
        list.memory = static_cast<TitanSoul**>(Memory()->Reallocate(list.memory, list.capacity * sizeof(TitanSoul*)));
    else
    {
        size_t bytes = list.capacity * sizeof(TitanSoul*);
        list.memory = static_cast<TitanSoul**>(Memory()->Allocate(bytes));
    }
}

struct EntityEntry
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" EntityEntry g_Entries_14241F1A8[];
extern "C" void* g_Timed_1414EFA10[];
extern "C" void* g_Endless_1414EB460[];

static FORCEINLINE void Changed(TitanSoul* self)
{
    short index = self->index;
    if (index != -1)
        _InterlockedOr16(&g_ChangeLists_14D4EC368[15]->flags[index], 0x200);
}

// @decomp va=0x141035990 symbol=InitTitanSoul_141035990 status=cleaned name=InitTitanSoul subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE TitanSoul* InitTitanSoul_141035990(TitanSoul* self)
{
    InitBase_140CE3770(self, 0);
    self->table = g_TitanSoulTable_1415B0140;
    self->id = -1;
    self->state = 0;
    self->active = true;
    Changed(self);
    _ReadWriteBarrier();
    *reinterpret_cast<volatile u64*>(&self->values[0]) = 0;
    self->timed[0].table = g_Timed_1414EFA10;
    *reinterpret_cast<volatile u64*>(&self->values[2]) = 0;
    self->timed[1].table = g_Timed_1414EFA10;
    self->values[4] = 0;
    self->timed[2].table = g_Timed_1414EFA10;
    *reinterpret_cast<volatile u64*>(&self->timed[0].data[0]) = 0;
    self->timed[3].table = g_Timed_1414EFA10;
    self->timed[0].data[2] = 0.f;
    self->timed[4].table = g_Timed_1414EFA10;
    *reinterpret_cast<volatile u64*>(&self->timed[1].data[0]) = 0;
    self->timed[5].table = g_Timed_1414EFA10;
    self->timed[1].data[2] = 0.f;
    self->timed[6].table = g_Timed_1414EFA10;
    *reinterpret_cast<volatile u64*>(&self->timed[2].data[0]) = 0;
    self->timed[7].table = g_Timed_1414EFA10;
    self->timed[2].data[2] = 0.f;
    self->timed[8].table = g_Timed_1414EFA10;
    *reinterpret_cast<volatile u64*>(&self->timed[3].data[0]) = 0;
    self->timed[9].table = g_Timed_1414EFA10;
    self->timed[3].data[2] = 0.f;
    *reinterpret_cast<volatile u64*>(&self->timed[4].data[0]) = 0;
    self->timed[4].data[2] = 0.f;
    self->endless[0].table = g_Endless_1414EB460;
    *reinterpret_cast<volatile u64*>(&self->timed[5].data[0]) = 0;
    self->endless[1].table = g_Endless_1414EB460;
    self->timed[5].data[2] = 0.f;
    self->endless[2].table = g_Endless_1414EB460;
    *reinterpret_cast<volatile u64*>(&self->timed[6].data[0]) = 0;
    self->endless[3].table = g_Endless_1414EB460;
    self->timed[6].data[2] = 0.f;
    self->endless[4].table = g_Endless_1414EB460;
    *reinterpret_cast<volatile u64*>(&self->timed[7].data[0]) = 0;
    self->endless[5].table = g_Endless_1414EB460;
    self->timed[7].data[2] = 0.f;
    self->endless[6].table = g_Endless_1414EB460;
    *reinterpret_cast<volatile u64*>(&self->timed[8].data[0]) = 0;
    self->endless[7].table = g_Endless_1414EB460;
    self->timed[8].data[2] = 0.f;
    self->endless[8].table = g_Endless_1414EB460;
    *reinterpret_cast<volatile u64*>(&self->timed[9].data[0]) = 0;
    self->endless[9].table = g_Endless_1414EB460;
    self->timed[9].data[2] = 0.f;
    self->handle = ~0u;
    TitanSoulList& list = g_TitanSoulList_165C19898;
    int index = list.count;
    long long amount = index + 1 - list.capacity;

    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    list.memory[index] = self;
    unsigned handle = self->handle;
    if (handle != ~0u)
    {
        EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16 && entry.entity)
        {
            Changed(self);
            self->handle = ~0u;
        }
    }
    return self;
}


