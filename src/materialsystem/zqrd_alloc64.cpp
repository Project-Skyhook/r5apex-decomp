#include <intrin.h>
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
        return end.Valid() ? end.Next()
            : (head ? Iterator(reinterpret_cast<Block*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)head))), 0) : Iterator());
    }
};
}


extern "C" __declspec(align(16)) Store g_Store_1635A70B0;
extern "C" void Expand_1403DE210(int);
extern "C" int g_RecordFailures_1696A9FC8;
extern "C" int g_BlockFailures_1696A9FC4;

// @decomp va=0x1403ddf30 symbol=AllocRecord_1403DDF30 status=cleaned name=AllocRecord subsys=rendering
extern "C" DECOMP_NOINLINE Record* AllocRecord_1403DDF30()
{
    Store* self = &g_Store_1635A70B0;
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_1403DE210(1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_1696A9FC4 < 10)
                    ++g_BlockFailures_1696A9FC4;
                return nullptr;
            }
        }
        if (reinterpret_cast<uintptr_t>(next.block) + offsetof(Block, records) + next.index * sizeof(Record) == 0)
        {
            if (g_RecordFailures_1696A9FC8 < 10)
                ++g_RecordFailures_1696A9FC8;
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

