// Server AI node record pool reservation and growth helper.
#include "tier0/platform.h"
#include <new>

namespace AINodePool
{
struct Point2D { float x, y; };
struct Record
{
    int index;
    unsigned flags;
    Point2D position;
    float a, b, c, d, e, f, g, h;

    Record() : index(-1) {}
    Record(const Record& other)
        : index(other.index), flags(other.flags), position(other.position),
          a(other.a), b(other.b), c(other.c), d(other.d),
          e(other.e), f(other.f), g(other.g), h(other.h) {}
};
static_assert(sizeof(Record) == 48, "AI record stride");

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
using namespace AINodePool;

// @decomp va=0x140e808a0 symbol=AI_ReserveRecords_140E808A0 status=cleaned name=AI_ReserveRecords subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ReserveRecords_140E808A0(Pool* self, unsigned capacity)
{
    unsigned previous = self->capacity;
    if (capacity > previous)
    {
        Allocator* alloc = self->allocator;
        Record* entries = alloc->allocate(alloc, sizeof(Record) * capacity, alignof(Record));
        for (unsigned i = 0; i < previous; ++i)
            new (&entries[i]) Record(self->entries[i]);
        for (unsigned i = previous; i < capacity; ++i)
            new (&entries[i]) Record();
        alloc = self->allocator;
        if (self->entries)
            alloc->free(alloc, self->entries);
        self->entries = entries;
        self->capacity = capacity;
    }
}
