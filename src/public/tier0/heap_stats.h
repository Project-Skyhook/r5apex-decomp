#pragma once

#include "tier0/platform.h"
#include <stddef.h>

namespace HeapStats
{
struct MallInfo
{
    size_t arena, ordblks, smblks, hblks, hblkhd;
    size_t usmblks, fsmblks, uordblks, fordblks, keepcost;
};

struct Chunk
{
    size_t prevFoot;
    size_t head;
};

struct Segment
{
    byte* base;
    size_t size;
    Segment* next;
};

struct Heap
{
    byte pad0[16];
    size_t topSize;
    byte pad1[16];
    Chunk* top;
    byte pad2[0x10];
    size_t magic;
    byte bins[0x310];
    size_t footprint;
    size_t maxFootprint;
    unsigned flags;
    alignas(8) byte lock[24];
    Segment first;
};
static_assert(offsetof(Heap, first) == 0x388, "Heap segment offset");
static_assert(offsetof(Heap, magic) == 0x40, "Heap magic offset");
extern "C" MallInfo Heap_MallInfo(Heap* heap);

struct PageBucket
{
    byte reserved[0x10];
    unsigned blockSize;
    int count;
    byte tail[0x48];
};

struct PagePools
{
    byte reserved[0x420];
    PageBucket buckets[34];
};

static_assert(sizeof(PageBucket) == 0x60, "Pool bucket stride");
static_assert(offsetof(PagePools, buckets) + offsetof(PageBucket, count) == 0x434, "Pool page count");

extern "C" void CountPoolBytes_14045F9C0(const PagePools*, s64*, s64*);
extern "C" void CountPoolBytes_14045F3C0(const PagePools*, s64*, s64*);
}
