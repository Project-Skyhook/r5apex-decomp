// Source Engine game/shared: ClearRecordArray implementation.
#include "tier0/platform.h"

namespace
{
struct KeyValues;
struct Record
{
    byte reserved[0x1ac0];
    KeyValues* values;
};
struct RecordArray
{
    Record* data;
    s64 capacity;
    s64 growSize;
    s32 size;
};
struct KeyValuesAllocator;
struct KeyValuesAllocatorTable
{
    void* reserved[2];
    void (*release)(KeyValuesAllocator*, KeyValues*);
};
struct KeyValuesAllocator
{
    KeyValuesAllocatorTable* table;
};

extern "C" void DestroyKeyValues_140473210(KeyValues*);
extern "C" KeyValuesAllocator g_KeyValuesAllocator_141F105C0;
}

// @decomp va=0x140a1d9c0 symbol=ClearRecordArray_140A1D9C0 status=cleaned name=ClearRecordArray subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClearRecordArray_140A1D9C0(RecordArray* array)
{
    for (s64 index = array->size - 1; index >= 0; --index)
    {
        Record& record = array->data[index];
        KeyValues* values = record.values;
        if (values)
        {
            DestroyKeyValues_140473210(values);
            g_KeyValuesAllocator_141F105C0.table->release(&g_KeyValuesAllocator_141F105C0, values);
            record.values = nullptr;
        }
    }
    array->size = 0;
}
