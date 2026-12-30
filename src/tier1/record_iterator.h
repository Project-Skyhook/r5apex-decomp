#pragma once

#include "tier0/platform.h"

namespace Tier1
{
template <size_t RecordSize>
struct RecordBlockList
{
    struct Record
    {
        byte data[RecordSize];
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
    };

    static FORCEINLINE bool IsAfter(const Record* record, const Iterator& iterator)
    {
        Block* block = iterator.block;
        if (!block || iterator.index < 0 || iterator.index >= block->count)
            return false;

        const Record* first = block->records;
        if (record >= first && record < first + block->count)
            return reinterpret_cast<intptr_t>(record) > reinterpret_cast<intptr_t>(block->records + iterator.index);

        for (block = block->next; block; block = block->next)
        {
            const Record* blockFirst = block->records;
            if (record >= blockFirst && record < blockFirst + block->count)
                return true;
        }
        return false;
    }
};
}
