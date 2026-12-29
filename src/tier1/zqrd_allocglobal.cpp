// @decomp-ltcg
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
