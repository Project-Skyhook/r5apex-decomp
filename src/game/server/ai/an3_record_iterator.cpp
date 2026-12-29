// Server AI is record after iterator.
#include "tier0/platform.h"

namespace
{
struct Record
{
    byte data[40];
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
}

// @decomp va=0x140f3f4e0 symbol=IsRecordAfterIterator_140F3F4E0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsRecordAfterIterator_140F3F4E0(void*, const Record* record, const Iterator& iterator)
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

