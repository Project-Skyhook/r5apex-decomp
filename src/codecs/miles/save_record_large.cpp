#include "tier1/save_pointer_table.h"
#include "codecs/miles/save_record.h"

using namespace RecordImage;
using namespace SavePointers;

// @decomp va=0x14104fe90 symbol=Miles_SaveRecord_14104FE90 status=cleaned name=Miles_SaveRecord subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_SaveRecord_14104FE90(Record** record, int* offset, char** output, int flags)
{
    if (!*record)
        return;

    unsigned handle = PointerMap<Table*>::FindKey(reinterpret_cast<u64>(*record));
    if (handle != ~0u)
    {
        *offset = Lookup(handle);
        return;
    }

    *output += 8;
    char* dest = *output;
    *offset = int(*output - g_SaveBase_1660AB2F0) + 1;
    PointerMap<Table*>::SetKey<u32>(reinterpret_cast<u64>(*record), int(*output - g_SaveBase_1660AB2F0) + 1);
    memcpy(*output, *record, sizeof(Record));
    *output += sizeof(Record);
    WriteRecord_14104F420(*record, dest, output, flags);
}
