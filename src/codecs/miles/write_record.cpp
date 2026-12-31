#include "tier1/save_pointer_table.h"
#include "codecs/miles/save_record.h"

#include <new>

using namespace RecordImage;
using namespace SavePointers;

namespace
{
extern "C" void WriteJob_14104DBE0(Job*, char*, char**, int);
extern "C" void WriteValue_1410925B0(Value*, char*, char**, int);

template<typename Handle, typename T, void (*Write)(T*, char*, char**, int)>
FORCEINLINE void SavePointer(T** source, char* copy, char** output, int flags)
{
    if (!*source)
        return;
    unsigned handle = PointerMap<Table* const&>::FindKey(reinterpret_cast<u64>(*source));
    void* offset = copy;
    if (handle != ~0u)
    {
        new (offset) int(Lookup(handle));
        return;
    }
    *output += 8;
    char* dest = *output;
    new (offset) int(int(*output - g_SaveBase_1660AB2F0) + 1);
    PointerMap<Table* const&>::SetKey<Handle>(reinterpret_cast<u64>(*source), int(*output - g_SaveBase_1660AB2F0) + 1);
    memcpy(*output, *source, sizeof(T));
    *output += sizeof(T);
    Write(*source, dest, output, flags);
}
}

// @decomp va=0x14104f420 symbol=WriteRecord_14104F420 status=cleaned name=WriteRecord subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void WriteRecord_14104F420(Record* source, char* copy, char** output, int flags)
{
    WriteValue_1410925B0(&source->key, copy + offsetof(Record, key), output, flags);
    WriteValue_1410925B0(&source->value, copy + offsetof(Record, value), output, flags);
    SavePointer<s64, Job, WriteJob_14104DBE0>(&source->job, copy + offsetof(Record, job), output, flags);
    SavePointer<u32, Record, WriteRecord_14104F420>(&source->left, copy + offsetof(Record, left), output, flags);
    SavePointer<u32, Record, WriteRecord_14104F420>(&source->right, copy + offsetof(Record, right), output, flags);
    SavePointer<u32, Record, WriteRecord_14104F420>(&source->next, copy + offsetof(Record, next), output, flags);
}
