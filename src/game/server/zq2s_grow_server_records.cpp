// @decomp-ltcg
#include "tier0/platform.h"
#include <new>

namespace ServerRecords
{
struct Vector { float x, y, z; };
struct Record
{
    int handle, type;
    Vector position;
    u32 a, b, c, d;
    float time;
    u32 e, f;
    int owner;
    u32 g, h;

    Record() : handle(-1), owner(-1) {}
    Record(const Record& source)
        : handle(source.handle), type(source.type), position(source.position),
          a(source.a), b(source.b), c(source.c), d(source.d), time(source.time),
          e(source.e), f(source.f), owner(source.owner), g(source.g), h(source.h) {}
};
static_assert(sizeof(Record) == 60, "Record layout");

struct Allocator
{
    void* (*allocate)(Allocator*, size_t, size_t);
    void (*free)(Allocator*, void*);
};
struct List
{
    Record* data;
    u32 count;
    volatile u32 capacity;
    u32 minGrow, maxGrow;
    Allocator* allocator;
};
}
using namespace ServerRecords;

// @decomp va=0x140e7d6c0 symbol=GrowServerRecords_140E7D6C0 status=cleaned name=GrowServerRecords subsys=server_and_world
extern "C" DECOMP_NOINLINE void GrowServerRecords_140E7D6C0(List* list, u32 required)
{
    const u32 capacity = list->capacity;
    if (required <= capacity)
        return;

    Allocator* allocator = list->allocator;
    Record* data = static_cast<Record*>(allocator->allocate(allocator, sizeof(Record) * required, alignof(Record)));
    for (u32 i = 0; i < capacity; ++i)
        new (&data[i]) Record(list->data[i]);
    for (u32 i = capacity; i < required; ++i)
        new (&data[i]) Record();

    Record* old = list->data;
    allocator = list->allocator;
    if (old)
        allocator->free(allocator, old);
    list->data = data;
    list->capacity = required;
}
