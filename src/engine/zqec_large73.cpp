#include <intrin.h>
#include "tier0/platform.h"

struct Segment
{
    char* base;
    size_t size;
    Segment* next;
    unsigned flags;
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
    Chunk* top;
    size_t trim;
    size_t checks, magic;
    Chunk* bins[66];
    Chunk* trees[32];
    size_t footprint;
    char control[40];
    Segment segment;
};
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();

extern "C" const size_t g_Magic_167F4F510;
static FORCEINLINE Chunk* Offset(Chunk* p, size_t bytes)
{
    return reinterpret_cast<Chunk*>(reinterpret_cast<char*>(p) + bytes);
}

// @decomp va=0x14046aac0 symbol=TreeLarge_14046AAC0 status=cleaned name=sub_14046aac0 subsys=engine_core
extern "C" void* TreeLarge_14046AAC0(Heap* heap, size_t size)
{
    Chunk* best = nullptr;
    size_t remainder = -size;
    unsigned bin;
    size_t scaled = size >> 8;
    if (!scaled)
        bin = 0;
    else if (scaled > 65535)
        bin = 31;
    else
    {
        unsigned long bit;
        _BitScanReverse(&bit, unsigned(scaled));
        bin = 2 * bit + ((size >> (bit + 7)) & 1);
    }

    Chunk* node = heap->trees[bin];
    if (node)
    {
        size_t bits = size << (bin == 31 ? 0 : size_t(63) - ((bin >> 1) + 6));
        Chunk* fallback = nullptr;
        for (;;)
        {
            size_t diff = (node->head & ~size_t(7)) - size;
            if (diff < remainder)
            {
                best = node;
                if ((remainder = diff) == 0)
                    break;
            }
            Chunk* right = node->child[1];
            node = node->child[bits >> 63];
            if (right && right != node)
                fallback = right;
            if (!node)
            {
                node = fallback;
                break;
            }
            bits <<= 1;
        }
    }
    if (!node && !best)
    {
        unsigned mask = heap->treeMap & (0xfffffffeu << bin);
        if (mask)
        {
            unsigned long index;
            _BitScanForward(&index, -mask & mask);
            node = heap->trees[index];
        }
    }
    while (node)
    {
        size_t diff = (node->head & ~size_t(7)) - size;
        if (diff < remainder)
        {
            best = node;
            remainder = diff;
        }
        node = node->child[0] ? node->child[0] : node->child[1];
    }
    if (!best || remainder >= heap->victimSize - size)
        return nullptr;
    Chunk* rest;
    if (best >= heap->least && best < (rest = Offset(best, size)))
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

        // Return a usable remainder to the appropriate size class.
        if (remainder < 32)
        {
            best->head = (size + remainder) | 3;
            Offset(best, size + remainder)->head |= 1;
            Offset(best, size + remainder)->prevSize = g_Magic_167F4F510 ^ size_t(heap);
        }
        else
        {
            size_t cookie = g_Magic_167F4F510 ^ size_t(heap);
            best->head = size | 3;
            rest->prevSize = cookie;
            rest->head = remainder | 1;
            Offset(rest, remainder)->prevSize = remainder;

            if ((remainder >> 3) < 32)
            {
                unsigned index = unsigned(remainder >> 3);
                Chunk* header = reinterpret_cast<Chunk*>(&heap->bins[index << 1]);
                Chunk* first = header;
                if (!(heap->smallMap & (1u << index)))
                    heap->smallMap |= 1u << index;
                else
                {
                    first = header->next;
                    if (first >= heap->least)
                        goto insert;
                    Fatal_1411BEAF0();
                }
            insert:
                header->next = rest;
                first->prev = rest;
                rest->next = first;
                rest->prev = header;
            }
            else
            {
                unsigned bin;
                size_t scaled = remainder >> 8;
                if (!scaled)
                    bin = 0;
                else if (scaled > 65535)
                    bin = 31;
                else
                {
                    unsigned long bit;
                    _BitScanReverse(&bit, unsigned(scaled));
                    bin = 2 * bit + ((remainder >> (bit + 7)) & 1);
                }
                Chunk** root = &heap->trees[bin];
                rest->index = bin;
                rest->child[0] = rest->child[1] = nullptr;
                if (!(heap->treeMap & (1u << bin)))
                {
                    heap->treeMap |= 1u << bin;
                    *root = rest;
                    rest->parent = reinterpret_cast<Chunk*>(root);
                    rest->next = rest->prev = rest;
                }
                else
                {
                    Chunk* node = *root;
                    size_t bits = remainder << (bin == 31 ? 0 : size_t(63) - ((bin >> 1) + 6));
                    for (;;)
                    {
                        if ((node->head & ~size_t(7)) != remainder)
                        {
                            Chunk** child = &node->child[bits >> 63];
                            bits <<= 1;
                            if (*child)
                                node = *child;
                            else if (child >= heap->least)
                            {
                                *child = rest;
                                rest->parent = node;
                                rest->next = rest->prev = rest;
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
                                node->next = first->prev = rest;
                                rest->next = first;
                                rest->prev = node;
                                rest->parent = nullptr;
                                break;
                            }
                            Fatal_1411BEAF0();
                        }
                    }
                }
            }
        }
        return &best->next;
    }
    Fatal_1411BEAF0();
}
