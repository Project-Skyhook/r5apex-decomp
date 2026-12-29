// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

struct Segment
{
    char* volatile base;
    size_t size;
    Segment* next;
    volatile unsigned flags;
};

struct Chunk
{
    size_t prevSize, head;
    Chunk *next, *prev, *child[2], *parent;
    unsigned index;
};

struct Heap
{
    unsigned smallMap, treeMap;
    size_t victimSize, topSize;
    void* least;
    Chunk* victim;
    char pad[16];
    size_t checks, magic;
    Chunk* bins[66];
    Chunk* trees[32];
    size_t footprint;
    char control[40];
    Segment segment;
};
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();

struct Region
{
    char* base;
    char* allocation;
    unsigned protection;
    size_t size;
    unsigned state, current, type;
};
extern "C" __declspec(dllimport) size_t VirtualQuery(void*, Region*, size_t);
extern "C" __declspec(dllimport) int VirtualFree(void*, size_t, unsigned);
extern "C" __declspec(noinline) int ReleaseMemory_1404662A0(Heap*, char* base, size_t size)
{
    Region region;
    while (size)
    {
        if (!VirtualQuery(base, &region, sizeof(region)) || region.base != base || region.allocation != base ||
            region.state != 0x1000 || region.size > size || !VirtualFree(base, 0, 0x8000))
            return -1;
        base += region.size;
        size -= region.size;
    }
    return 0;
}

// @decomp va=0x14046a5f0 symbol=ReleaseSegments_14046A5F0 status=cleaned name=sub_14046a5f0 subsys=engine_core
extern "C" size_t ReleaseSegments_14046A5F0(Heap* heap)
{
    size_t released = 0;
    int count = 0;
    Segment* prev = &heap->segment;
    Segment* segment = prev->next;
    while (segment)
    {
        unsigned segmentFlags = segment->flags;
        char* base = segment->base;
        size_t size = segment->size;
        Segment* nextSegment = segment->next;
        ++count;
        if ((segmentFlags & 9) == 1)
        {
            size_t low = size_t(base) & 15;
            Chunk* best = reinterpret_cast<Chunk*>(base + (low == 0 ? 0 : (-low & 15)));
            size_t length = best->head & ~size_t(7);
            // Leave space for the segment metadata at the end of the mapping.
            char* limit = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)(base + size - 80))));

            char* end = reinterpret_cast<char*>(best) + length;
            if (!(best->head & 2) && end >= limit)
            {
                if (best == heap->victim)
                {
                    heap->victim = nullptr;
                    heap->victimSize = 0;
                }
                else
                {
                    // Unlink the best fit from its size class.
                    Chunk* parent = best->parent;
                    Chunk* replacement = best->prev;
                    if (replacement != best)
                    {
                        Chunk* next = best->next;
                        if (next < heap->least)
                            Fatal_1411BEAF0();
                        next->prev = replacement;
                        replacement->next = next;
                    }
                    else
                    {
                        Chunk** link;
                        if ((replacement = *(link = &best->child[1])) || (replacement = *(link = &best->child[0])))
                        {
                            Chunk** sub;
                            Chunk* leaf;
                            while ((leaf = *(sub = &replacement->child[1])) || (leaf = *(sub = &replacement->child[0])))
                            {
                                link = sub;
                                replacement = leaf;
                            }
                            if (link >= heap->least)
                                *link = nullptr;
                            else
                                Fatal_1411BEAF0();
                        }
                    }
                    if (parent)
                    {
                        Chunk** root = &heap->trees[best->index];
                        if (best == *root)
                        {
                            *root = replacement;
                            if (!replacement)
                                heap->treeMap &= ~(1u << best->index);
                        }
                        else if (parent >= heap->least)
                        {
                            if (parent->child[0] == best)
                                parent->child[0] = replacement;
                            else
                                parent->child[1] = replacement;
                        }
                        else
                            Fatal_1411BEAF0();
                        if (replacement)
                        {
                            if (replacement >= heap->least)
                            {
                                replacement->parent = parent;
                                if (Chunk* left = best->child[0])
                                {
                                    if (left < heap->least)
                                        Fatal_1411BEAF0();
                                    replacement->child[0] = left;
                                    left->parent = replacement;
                                }
                                if (Chunk* right = best->child[1])
                                {
                                    if (right < heap->least)
                                        Fatal_1411BEAF0();
                                    replacement->child[1] = right;
                                    right->parent = replacement;
                                }
                            }
                            else
                                Fatal_1411BEAF0();
                        }
                    }
                }
                if (!size || !ReleaseMemory_1404662A0(heap, base, size))
                {
                    released += size;
                    heap->footprint -= size;
                    segment = prev;
                    segment->next = nextSegment;
                }
                else
                {
                    unsigned bin;
                    size_t scaled = length >> 8;
                    if (!scaled)
                        bin = 0;
                    else if (scaled > 65535)
                        bin = 31;
                    else
                    {
                        unsigned long bit;
                        _BitScanReverse(&bit, unsigned(scaled));
                        bin = 2 * bit + ((length >> (bit + 7)) & 1);
                    }
                    Chunk** root = &heap->trees[bin];
                    best->index = bin;
                    best->child[0] = best->child[1] = nullptr;
                    if (!(heap->treeMap & (1u << bin)))
                    {
                        heap->treeMap |= 1u << bin;
                        *root = best;
                        best->parent = reinterpret_cast<Chunk*>(root);
                        best->next = best->prev = best;
                    }
                    else
                    {
                        Chunk* node = *root;
                        size_t bits = length << (bin == 31 ? 0 : size_t(63) - ((bin >> 1) + 6));
                        for (;;)
                        {
                            if ((node->head & ~size_t(7)) != length)
                            {
                                Chunk** child = &node->child[bits >> 63];
                                bits <<= 1;
                                if (*child)
                                    node = *child;
                                else if (child >= heap->least)
                                {
                                    *child = best;
                                    best->parent = node;
                                    best->next = best->prev = best;
                                    break;
                                }
                                else
                                    Fatal_1411BEAF0();
                            }
                            else
                            {
                                if (node >= heap->least && node->next >= heap->least)
                                {
                                    Chunk* first = node->next;
                                    node->next = first->prev = best;
                                    best->prev = node;
                                    best->next = first;
                                    best->parent = nullptr;
                                    break;
                                }
                                Fatal_1411BEAF0();
                            }
                        }
                    }
                }
            }
        }
        prev = segment;
        segment = nextSegment;
    }
    heap->checks = count > 255 ? count : 255;
    return released;
}
