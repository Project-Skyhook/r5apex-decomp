// Server AI navigation record pool reservation helper.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace AINavPool
{
struct Attributes
{
    unsigned value, flags;
};
struct Record
{
    float x, y, z;
    Attributes attributes;
};
static_assert(sizeof(Record) == 20, "AI record stride");

struct Allocator
{
    Record* (*allocate)(Allocator*, size_t, unsigned);
    void (*free)(Allocator*, Record*);
};
struct Pool
{
    Record* entries;
    unsigned count;
    unsigned capacity;
    void* context;
    Allocator* allocator;
};
}
using namespace AINavPool;

// @decomp va=0x140f37800 symbol=AI_ReserveRecords_140F37800 status=cleaned name=AI_ReserveRecords subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ReserveRecords_140F37800(Pool* self, unsigned capacity)
{
    unsigned previous = self->capacity;
    if (capacity > previous)
    {
        Allocator* alloc = self->allocator;
        Record* entries = alloc->allocate(alloc, sizeof(Record) * capacity, alignof(Record));
        _ReadWriteBarrier();
        for (unsigned i = 0; i < previous; ++i)
            entries[i] = self->entries[i];
        for (unsigned i = previous; i < capacity; ++i)
            if (auto attributes = &entries[i].attributes)
                memset(attributes, 0, sizeof(*attributes));
        alloc = self->allocator;
        if (self->entries)
            alloc->free(alloc, self->entries);
        self->entries = entries;
        self->capacity = capacity;
    }
}
