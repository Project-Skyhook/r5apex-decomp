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
static FORCEINLINE Chunk* Align(char* base)
{
    size_t low = size_t(base) & 15;
    return reinterpret_cast<Chunk*>(base + (low == 0 ? 0 : (-low & 15)));
}

// @decomp va=0x140469bb0 symbol=PrependAlloc_140469BB0 status=matched name=sub_140469bb0 subsys=engine_core
extern "C" void* PrependAlloc_140469BB0(Heap* heap, char* base, char* previous, size_t size)
{
    Chunk* result = Align(base);
    Chunk* old = Align(previous);
    Chunk* best = Offset(result, size);
    size_t length = reinterpret_cast<char*>(old) - reinterpret_cast<char*>(result) - size;
    size_t cookie = g_Magic_167F4F510 ^ size_t(heap);
    result->head = size | 3;
    best->prevSize = cookie;
    if (old == heap->top)
    {
        heap->topSize += length;
        heap->top = best;
        best->head = heap->topSize | 1;
    }
    else if (old == heap->victim)
    {
        heap->victimSize += length;
        size_t victimSize = heap->victimSize;
        heap->victim = best;
        best->head = victimSize | 1;
        Offset(best, victimSize)->prevSize = victimSize;
    }
    else
    {
        if (!(old->head & 2))
        {
            size_t oldSize = old->head & ~size_t(7);
            if ((oldSize >> 3) < 32)
            {
                unsigned index = unsigned(oldSize >> 3);
                Chunk* first = old->next;
                Chunk* last = old->prev;
                if (first == last)
                    heap->smallMap &= ~(1u << index);
                else
                {
                    Chunk* header = reinterpret_cast<Chunk*>(&heap->bins[index << 1]);
                    if ((first == header || first >= heap->least) && (last == header || last >= heap->least))
                    {
                        first->prev = last;
                        last->next = first;
                    }
                    else
                        Fatal_1411BEAF0();
                }
            }
            else
            {
                // Unlink the neighboring chunk from its size class.
                Chunk* parent = old->parent;
                Chunk* replacement = old->prev;
                if (replacement != old)
                {
                    Chunk* next = old->next;
                    if (next < heap->least)
                        Fatal_1411BEAF0();
                    next->prev = replacement;
                    replacement->next = next;
                }
                else
                {
                    Chunk** link;
                    if ((replacement = *(link = &old->child[1])) || (replacement = *(link = &old->child[0])))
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
                    Chunk** root = &heap->trees[old->index];
                    if (old == *root)
                    {
                        *root = replacement;
                        if (!replacement)
                            heap->treeMap &= ~(1u << old->index);
                    }
                    else if (parent >= heap->least)
                    {
                        if (parent->child[0] == old)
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
                            if (Chunk* left = old->child[0])
                            {
                                if (left < heap->least)
                                    Fatal_1411BEAF0();
                                replacement->child[0] = left;
                                left->parent = replacement;
                            }
                            if (Chunk* right = old->child[1])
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
            old = Offset(old, oldSize);
            length += oldSize;
        }
        old->head &= ~size_t(1);
        best->head = length | 1;
        Offset(best, length)->prevSize = length;
        if ((length >> 3) < 32)
        {
            unsigned index = unsigned(length >> 3);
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
            header->next = best;
            first->prev = best;
            best->prev = header;
            best->next = first;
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
                            best->parent = nullptr;
                            best->next = first;
                            break;
                        }
                        Fatal_1411BEAF0();
                    }
                }
            }
        }
    }
    return &result->next;
}
