#include <intrin.h>
#include "tier0/platform.h"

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
    char pad[0x48-40];
    Chunk* bins[66];
    Chunk* trees[32];
};
extern "C" const size_t g_Magic_167F4F510;
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();
static FORCEINLINE Chunk* Offset(Chunk* p, size_t bytes)
{
    return reinterpret_cast<Chunk*>(reinterpret_cast<char*>(p) + bytes);
}

// @decomp va=0x14046afb0 symbol=TreeSmall_14046AFB0 status=cleaned name=sub_14046afb0 subsys=engine_core
extern "C" void* TreeSmall_14046AFB0(Heap* heap, size_t size)
{
    unsigned long index;
    _BitScanForward(&index, -heap->treeMap & heap->treeMap);
    Chunk* node = heap->trees[index];
    Chunk* best = node;
    size_t remainder = (node->head & ~size_t(7)) - size;
    while ((node = node->child[0] ? node->child[0] : node->child[1]))
    {
        size_t diff = (node->head & ~size_t(7)) - size;
        if (diff < remainder)
        {
            best = node;
            remainder = diff;
        }
    }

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

        // Keep the split remainder as the next allocation candidate.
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
            size_t oldSize = heap->victimSize;
            if (oldSize)
            {
                Chunk* victim = heap->victim;
                unsigned bin = unsigned(oldSize >> 3);
                Chunk* header = reinterpret_cast<Chunk*>(&heap->bins[bin << 1]);
                Chunk* first = header;
                if (!(heap->smallMap & (1u << bin)))
                    heap->smallMap |= 1u << bin;
                else
                {
                    first = header->next;
                    if (first >= heap->least)
                        goto insert;
                    Fatal_1411BEAF0();
                }
        insert:
                header->next = victim;
                first->prev = victim;
                victim->next = first;
                victim->prev = header;
            }
            heap->victimSize = remainder;
            heap->victim = rest;
        }
        return &best->next;
    }
    Fatal_1411BEAF0();
}
