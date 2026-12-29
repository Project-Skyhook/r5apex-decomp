// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Record
{
    void* data[6];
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
}

extern "C" DECOMP_NOINLINE bool IsRecordAfterIterator_1403DE1A0(void*, const Record* record, const Iterator& iterator)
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


namespace
{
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
};
}

// @decomp va=0x140f37000 symbol=ClearStore_140F37000 status=cleaned name=ClearStore subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearStore_140F37000(Store* self)
{
    if (self->end == Iterator())
        return;
    for (Iterator it = Iterator::First(self->head); !(it == Iterator()); it = it.Next())
    {
        if (it.Valid())
        {
            Record* record = &it.block->records[it.index];
            if (record && !IsRecordAfterIterator_1403DE1A0(self, record, self->end) &&
                (record->prev != record || record->next == record))
            {
                it.block->records[it.index].prev = record;
                it.block->records[it.index].next = self->free;
                self->free = record;
            }
        }
        alignas(16) Iterator end = self->end;
        if (it == end)
            break;
    }
    self->first = nullptr;
    self->last = nullptr;
    self->count = 0;
}
