// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Record
{
    void* data[12];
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

static DECOMP_NOINLINE bool IsRecordAfterIterator_1402A1720(void*, const Record* record, const Iterator& iterator)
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

extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void Destroy_1401FB5B0(void*);

// @decomp va=0x1402c2f20 symbol=ClearStore_1402C2F20 status=cleaned name=ClearStore subsys=network
extern "C" DECOMP_NOINLINE void ClearStore_1402C2F20(Store* self)
{
    if (self->end == Iterator())
        return;
    for (Iterator it = Iterator::First(self->head); !(it == Iterator()); it = it.Next())
    {
        if (it.Valid())
        {
            Record* record = &it.block->records[it.index];
            if (record && !IsRecordAfterIterator_1402A1720(self, record, self->end) &&
                (record->prev != record || record->next == record))
            {
                if (record->data[4])
                    Delete_14117FCF0(record->data[4], 1);
                Destroy_1401FB5B0(&record->data[6]);
                record->prev = record;
                record->next = self->free;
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


