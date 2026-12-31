// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/memalloc.h"
#include <intrin.h>

namespace AISortedRecords
{
struct Hint;
struct Record { Hint* payload; unsigned key; };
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
    auto allocator = g_pMemAlloc_14D40B538;
    records.capacity = size;
    if (records.data)
    {
        auto old = records.data;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            old = records.data;
            size = records.capacity;
            g_pMemAlloc_14D40B538 = allocator;
        }
        records.data = static_cast<Record*>(allocator->ReallocImpl(old, size * sizeof(Record)));
    }
    else
    {
        auto bytes = size * sizeof(Record);
        if (!allocator)
            g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        records.data = static_cast<Record*>(allocator->AllocImpl(bytes));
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

// @decomp va=0x140f36430 symbol=AI_InsertSortedRecord_140F36430 linkage=internal caller=AI_InsertLinkedHint_140EFC7D0 status=cleaned name=AI_InsertSortedRecord subsys=ai_and_nav
DECOMP_NOINLINE int AI_InsertSortedRecord_140F36430(void*, const Record& value)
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

namespace AISortedRecords
{
struct Hint
{
    byte reserved[0xb94];
    u32 key;
    Hint* previous;
    Hint* next;
};
}
extern "C" void UpdateHintKeys_140F44EC0(void*, unsigned, int);

// @decomp va=0x140efc7d0 symbol=AI_InsertLinkedHint_140EFC7D0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_InsertLinkedHint_140EFC7D0(Hint* hint, void* keys)
{
    const Record value{hint, hint->key};
    int low = 0;
    int high = records_165DB1580.count - 1;
    int found = -1;
    Record* data = nullptr;
    if (low <= high)
    {
        data = records_165DB1580.data;
        do
        {
            const int middle = (low + high) >> 1;
            const auto key = data[middle].key;
            if (value.key > key)
                low = middle + 1;
            else if (value.key < key)
                high = middle - 1;
            else
            {
                found = middle;
                break;
            }
        }
        while (low <= high);
    }
    if (found == -1)
    {
        AI_InsertSortedRecord_140F36430(nullptr, value);
        UpdateHintKeys_140F44EC0(keys, hint->key, 1024);
        return;
    }
    auto& record = data[found];
    if (hint->previous || hint->next)
        return;
    if (record.payload == hint)
        return;
    if (record.payload)
        record.payload->next = hint;
    hint->previous = record.payload;
    record.payload = hint;
}
