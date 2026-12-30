#pragma once

#include "tier0/platform.h"

template<size_t Slots>
struct RecordPool
{
    struct Record
    {
        void* data[Slots];
        Record* prev;
        Record* next;
    };
    struct Block
    {
        Block* next;
        ptrdiff_t count;
        Record records[1];
    };
    struct Iterator
    {
        Block* block;
        ptrdiff_t index;
        FORCEINLINE Iterator(Block* b = nullptr, ptrdiff_t i = -1): block(b), index(i) {}
        FORCEINLINE bool operator==(const Iterator& rhs) const
        {
            return block == rhs.block && index == rhs.index;
        }
        FORCEINLINE bool Valid() const
        {
            return block && index >= 0 && index < block->count;
        }
        FORCEINLINE static Iterator First(Block* b)
        {
            return b ? Iterator(b, 0) : Iterator();
        }
        FORCEINLINE Iterator Next() const
        {
            if (!Valid())
                return Iterator();
            if (index + 1 < block->count)
                return Iterator(block, index + 1);
            return First(block->next);
        }
    };

    struct Store
    {
        Block* head;
        void* pad[2];
        Record* first;
        Record* last;
        Record* free;
        size_t count;
        size_t reserved;
        Iterator end;
        Record* cached;

        FORCEINLINE Iterator Next() const
        {
            return end.Valid() ? end.Next() : Iterator::First(head);
        }
    };
};
