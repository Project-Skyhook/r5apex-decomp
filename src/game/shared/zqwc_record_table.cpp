// Shared weapons: sorts entries in a combat record table.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;

    FORCEINLINE void operator=(const Vector& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};
struct Record
{
    void* value;
    Vector vector;
    float order;
    FORCEINLINE void operator=(const Record& source)
    {
        value = source.value;
        vector = source.vector;
        order = source.order;
    }
};
struct Table
{
    Record* data;
    byte reserved[0xe0 - sizeof(Record*)];
    s64 size;
};
extern "C" int CompareRecord_1409FA770(const Record*, const Record*);
extern "C" void SortRecords_1411BBEE0(Record*, size_t, size_t, int (*)(const Record*, const Record*));

FORCEINLINE int Compare(const Record& first, const Record& second)
{
    if (second.order < first.order)
        return 1;
    if (second.order > first.order)
        return -1;
    return 0;
}
}

// @decomp va=0x140a1b280 symbol=SortRecordTable_140A1B280 status=cleaned name=SortRecordTable subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SortRecordTable_140A1B280(Table* table)
{
    if (table->data)
    {
        SortRecords_1411BBEE0(table->data, table->size, sizeof(Record), CompareRecord_1409FA770);
        return;
    }

    for (s64 end = table->size - 1; end >= 0; --end)
    {
        for (s64 index = 1; index <= end; ++index)
        {
            if (Compare(table->data[index - 1], table->data[index]) < 0)
            {
                Record& before = table->data[index - 1];
                Record& after = table->data[index];
                Record temporary = before;
                before = after;
                after = temporary;
            }
        }
    }
}
