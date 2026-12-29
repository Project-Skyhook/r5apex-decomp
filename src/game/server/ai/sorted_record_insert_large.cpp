// Server AI sorted record insertion helper.
#include "tier0/platform.h"

namespace AISortedRecords
{
struct Allocator
{
    virtual void Unknown0();
    virtual void* Alloc(size_t);
    virtual void Unknown2();
    virtual void* Realloc(void*, size_t);
    virtual void Unknown4();
    virtual void Free(void*);
};
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();

struct Record { u64 payload; unsigned key, index; };
struct Records
{
    Record* data;
    s64 capacity, growth;
    int count;
};
extern Records records_165DB1580;
extern void* Move_14119E100(void*, const void*, size_t);

static FORCEINLINE void Grow(Records& records, s64 requested)
{
    s64 size = records.capacity;
    if (requested - size <= 0)
        return;
    s64 step = records.growth;
    if (step < 0)
        return;
    auto calc = [](s64 size, s64 requested, s64 step) {
        if (step)
            return ((requested - 1) / step + 1) * step;
        if (!size)
            size = 2;
        while (size < requested)
            size *= 2;
        return size;
    };
    size = calc(size, requested, step);
    if (size < requested)
    {
        if (size == 0 && requested < 0)
            --size;
        else
            while (size < requested)
                size = (size + requested) / 2;
    }
    auto allocator = allocator_14D40B538;
    records.capacity = size;
    if (records.data)
    {
        auto old = records.data;
        if (!allocator)
        {
            allocator = Create_140462930();
            old = records.data;
            size = records.capacity;
            allocator_14D40B538 = allocator;
        }
        records.data = static_cast<Record*>(allocator->Realloc(old, size * sizeof(Record)));
    }
    else
    {
        auto bytes = size * sizeof(Record);
        if (!allocator)
            allocator_14D40B538 = allocator = Create_140462930();
        records.data = static_cast<Record*>(allocator->Alloc(bytes));
    }
}

static FORCEINLINE int Find(const Records& records, const Record& value)
{
    int lo = 0, hi = records.count - 1;
    while (lo <= hi)
    {
        int mid = (hi + lo) >> 1;
        unsigned key = records.data[mid].key;
        if (value.key > key)
            lo = mid + 1;
        else if (value.key < key)
            hi = mid - 1;
        else
        {
            return mid;
        }
    }
    return hi;
}
}
using namespace AISortedRecords;

// @decomp va=0x140f36430 symbol=AI_InsertSortedRecord_140F36430 status=cleaned name=AI_InsertSortedRecord subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_InsertSortedRecord_140F36430(void*, const Record& value)
{
    auto& records = records_165DB1580;
    int index = Find(records, value) + 1;
    Grow(records, records.count + 1);
    ++records.count;
    s64 remaining = records.count - index - 1;
    if (remaining > 0)
        Move_14119E100(&records.data[index + 1], &records.data[index], remaining * sizeof(Record));
    records.data[index] = value;
    return index;
}
