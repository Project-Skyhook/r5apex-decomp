#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Record
{
    void* data[2];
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
    Record* cached;

    FORCEINLINE Iterator Next() const
    {
        return end.Valid() ? end.Next() : Iterator::First(head);
    }
};
}


extern "C" void Expand_14059AD90(Store*, int);
extern "C" int g_RecordFailures_1696CCD6C;
extern "C" int g_BlockFailures_1696CCD80;

// @decomp va=0x14059aa50 symbol=AllocRecord_14059AA50 status=cleaned name=AllocRecord subsys=physics
extern "C" DECOMP_NOINLINE Record* AllocRecord_14059AA50(Store* self)
{
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_14059AD90(self, 1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_1696CCD80 < 10)
                    ++g_BlockFailures_1696CCD80;
                return nullptr;
            }
        }
        if (!&next.block->records[next.index])
        {
            if (g_RecordFailures_1696CCD6C < 10)
                ++g_RecordFailures_1696CCD6C;
            return nullptr;
        }
        self->end = next;
        record = self->end.Valid() ? &self->end.block->records[self->end.index] : nullptr;
        ++self->reserved;
    }
    else
    {
        self->free = record->next;
    }
    record->next = nullptr;
    record->prev = nullptr;
    _ReadWriteBarrier();
    return record;
}
