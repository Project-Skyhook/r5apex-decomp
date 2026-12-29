#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Record
{
    void* data[1];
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


extern "C" __declspec(align(16)) Store g_Store_165C559C0;
extern "C" void Expand_140D87C20(int);
extern "C" int g_RecordFailures_16981D188;
extern "C" int g_BlockFailures_16981D194;

// @decomp va=0x140d87580 symbol=AllocRecord_140D87580 status=cleaned name=AllocRecord subsys=server_and_world
extern "C" DECOMP_NOINLINE Record* AllocRecord_140D87580()
{
    Store* self = &g_Store_165C559C0;
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_140D87C20(1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_16981D194 < 10)
                    ++g_BlockFailures_16981D194;
                return nullptr;
            }
        }
        if (reinterpret_cast<uintptr_t>(next.block) + offsetof(Block, records) + next.index * sizeof(Record) == 0)
        {
            if (g_RecordFailures_16981D188 < 10)
                ++g_RecordFailures_16981D188;
            return nullptr;
        }
        self->end = next;
        record = !self->end.Valid() ? nullptr : &self->end.block->records[self->end.index];
        ++self->reserved;
    }
    else
    {
        self->free = record->next;
    }
    record->next = record;
    record->prev = record;
    _ReadWriteBarrier();
    return record;
}

