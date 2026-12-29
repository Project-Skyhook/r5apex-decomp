// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"

// --- Merged from zqrd_allocglobal.cpp ---
namespace src_m0 {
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


extern "C" __declspec(align(16)) Store g_Store_16069FC30;
struct Unused {};
extern "C" void ExpandGlobalStore(int);
static DECOMP_NOINLINE void Expand_1402A0F60(Unused, int count)
{
    ExpandGlobalStore(count);
}
extern "C" int g_RecordFailures_1696A9CEC;
extern "C" int g_BlockFailures_1696A9D08;

// @decomp va=0x14029f690 symbol=AllocRecord_14029F690 status=cleaned name=AllocRecord subsys=engine_core
extern "C" DECOMP_NOINLINE Record* AllocRecord_14029F690()
{
    Store* self = &g_Store_16069FC30;
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_1402A0F60(Unused(), _mm_cvtsi128_si32(_mm_cvtsi32_si128(1)));
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_1696A9D08 < 10)
                    ++g_BlockFailures_1696A9D08;
                return nullptr;
            }
        }
        if (reinterpret_cast<uintptr_t>(next.block) + offsetof(Block, records) + next.index * sizeof(Record) == 0)
        {
            if (g_RecordFailures_1696A9CEC < 10)
                ++g_RecordFailures_1696A9CEC;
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
    record->next = nullptr;
    record->prev = nullptr;
    _ReadWriteBarrier();
    return record;
}
} // namespace src_m0

// --- Merged from zqrd_clearglobal.cpp ---
namespace src_m1 {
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

static DECOMP_NOINLINE bool IsRecordAfterIterator_1402A0980(void*, const Record* record, const Iterator& iterator)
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

extern "C" __declspec(align(16)) Store g_Store_16069FC30;

// @decomp va=0x14029ad80 symbol=ClearGlobalStore_14029AD80 status=cleaned name=ClearGlobalStore subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearGlobalStore_14029AD80()
{
    Store* self = &g_Store_16069FC30;
    if (self->end == Iterator())
        return;
    for (Iterator it = self->head
             ? Iterator(reinterpret_cast<Block*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self->head))), 0)
             : Iterator();
         !(it == Iterator()); it = it.Next())
    {
        if (it.Valid())
        {
            u64 pos;
            _addcarry_u64(0, 0, it.index, &pos);
            Record* record = &it.block->records[pos];
            if (record && !IsRecordAfterIterator_1402A0980(self, record, self->end) &&
                (record->prev != record || record->next == record))
            {
                it.block->records[pos].prev = record;
                it.block->records[pos].next = self->free;
                self->free = record;
            }
        }
        if (it == self->end)
            break;
    }
    self->first = nullptr;
    self->last = nullptr;
    self->count = 0;
}
} // namespace src_m1
