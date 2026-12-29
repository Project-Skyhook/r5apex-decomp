// Server AI resize navigation storage.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x;
    float y;
    float z;
};
struct Allocator
{
    Vector* (*Allocate)(Allocator*, size_t, unsigned);
    void (*Free)(Allocator*, void*);
};
struct Storage
{
    Vector* elements;
    unsigned reserved;
    unsigned capacity;
    byte pad[8];
    Allocator* allocator;
};
}

// @decomp va=0x140f36f70 symbol=ResizeNavigationStorage_140F36F70 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResizeNavigationStorage_140F36F70(Storage* storage, unsigned capacity, unsigned count)
{
    Allocator* allocator = storage->allocator;
    Vector* elements = allocator->Allocate(allocator, sizeof(Vector) * capacity, alignof(Vector));
    for (unsigned i = 0; i < count; ++i)
        elements[i] = storage->elements[i];

    Vector* previous = storage->elements;
    allocator = storage->allocator;
    if (previous)
        allocator->Free(allocator, previous);
    storage->capacity = capacity;
    storage->elements = elements;
}
