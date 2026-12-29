#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: ClearParticleRecords.
// ---------------------------------------------------------------------------

namespace
{
struct ParticleRecord
{
    char name[0x130];
    void* memory;
    s64 capacity;
    s64 growSize;
    s64 count;
    s64 cursor;
    bool active;
    byte pad[7];
    s64 begin;
    s64 end;
    byte tail[0x18];
};

struct ParticleList
{
    ParticleRecord* entries;
    byte pad[16];
    unsigned count;
};

struct ParticleAllocator
{
    void** vtable;
    FORCEINLINE void Free(void* ptr)
    {
        reinterpret_cast<void (*)(ParticleAllocator*, void*)>(vtable[5])(this, ptr);
    }
};

extern "C" ParticleList g_ParticleList_142348AC0;
static ParticleAllocator* g_Allocator_14D40B538;
extern "C" ParticleAllocator* CreateAllocator_140462930();
}

// @decomp va=0x140645320 symbol=ClearParticleRecords status=cleaned name=ClearParticleRecords subsys=client_entities
extern "C" int ClearParticleRecords(const char* name)
{
    unsigned count = g_ParticleList_142348AC0.count;
    int remaining = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        auto& record = g_ParticleList_142348AC0.entries[(int)i];
        if (strcmp(record.name, name) == 0)
        {
            record.count = 0;
            record.cursor = 0;
            record.end = 0;
            record.begin = 0;
            record.active = false;
            if (record.growSize >= 0)
            {
                if (record.memory)
                {
                    if (!g_Allocator_14D40B538)
                        g_Allocator_14D40B538 = CreateAllocator_140462930();
                    g_Allocator_14D40B538->Free(record.memory);
                    record.memory = nullptr;
                }
                record.capacity = 0;
            }
        }
        else if (record.capacity > 0)
            ++remaining;
    }
    return remaining;
}
