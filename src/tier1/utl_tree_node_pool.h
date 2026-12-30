#pragma once
#include "tier0/memalloc.h"
#include <intrin.h>

namespace UtlTree
{
// The free list uses the node index type. Iterator bounds are unsigned.
template<class Index, class Value, bool InitValue>
struct ShortNodePool
{
    struct Node
    {
        Index left, right, parent, tag;
        void* key;
        Value value;
    };
    struct Iterator
    {
        Index index;
        Iterator(Index i) : index(i) {}
    };
    struct Tree
    {
        void* compare;
        Node* memory;
        long long capacity;
        long long growSize;
        Index root, count, firstFree;
        Iterator last;
        Node* elements;

        FORCEINLINE bool Valid(const Iterator& it) const { return u16(it.index) < u16(capacity); }
        FORCEINLINE Iterator Next(const Iterator& it) const
        {
            Index next = it.index + 1;
            return Iterator(Valid(next) ? next : -1);
        }
        FORCEINLINE Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(static_cast<Index>(-1)); }
    };

    static FORCEINLINE void Grow(Tree& list)
    {
        long long step = list.growSize;
        if (step < 0)
            return;
        long long requested = list.capacity + 1;
        long long capacity = list.capacity;
        if (step)
        {
            capacity = requested - 1;
            capacity -= capacity % step;
            unsigned __int64 result;
            _addcarry_u64(0, capacity, step, &result);
            capacity = result;
        }
        else
        {
            if (!capacity)
                capacity = 2;
            while (capacity < requested)
                capacity *= 2;
        }
        if ((Index)capacity < requested)
        {
            if (!(Index)capacity && requested <= static_cast<Index>(-1))
                --capacity;
            else
            {
                if ((Index)requested != requested)
                    return;
                while ((Index)capacity < requested)
                {
                    unsigned __int64 sum;
                    _addcarry_u64(0, capacity, requested, &sum);
                    capacity = (long long)sum / 2;
                }
            }
        }

        list.capacity = capacity;
        if (list.memory)
        {
            IMemAlloc* allocator = g_pMemAlloc_14D40B538;
            Node* memory = list.memory;
            long long size = list.capacity;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                size = list.capacity;
                memory = list.memory;
                g_pMemAlloc_14D40B538 = allocator;
            }
            list.memory = static_cast<Node*>(allocator->ReallocImpl(memory, size * sizeof(Node)));
        }
        else
        {
            unsigned long long size = list.capacity * sizeof(Node);
            IMemAlloc* allocator = g_pMemAlloc_14D40B538;
            if (!allocator)
                g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
            list.memory = static_cast<Node*>(allocator->AllocImpl(size));
        }
    }

    static FORCEINLINE Index Allocate(Tree* tree)
    {
        Index index;
        if (tree->firstFree == static_cast<Index>(-1))
        {
            Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
            if (!tree->Valid(it))
            {
                Grow(*tree);
                it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
            }
            tree->last = it;
            index = tree->last.index;
        }
        else
        {
            index = tree->firstFree;
            tree->firstFree = tree->memory[tree->firstFree].right;
        }

        if (InitValue)
            tree->memory[index].value = static_cast<Value>(-1);
        tree->elements = tree->memory;
        return index;
    }
};
}
