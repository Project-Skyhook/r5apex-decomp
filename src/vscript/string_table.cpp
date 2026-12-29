// VScript string table lookup helper
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct StringEntry
{
    union { const char* pointer; char text[16]; };
    size_t length;
    size_t capacity;
};

struct StringTable
{
    u8 reserved[0x4c0];
    StringEntry* entries;
};
}

// @decomp va=0x1410ac870 symbol=StringTable_Get_1410AC870 status=cleaned name=StringTable_Get subsys=squirrel_vm
extern "C" DECOMP_NOINLINE const char* StringTable_Get_1410AC870(const StringTable* self, int index)
{
    if (unsigned(index) <= 33)
    {
        u64 address;
        _addcarry_u64(0, u64(s64(index)) * sizeof(StringEntry), reinterpret_cast<u64>(self->entries), &address);
        const auto& entry = *reinterpret_cast<const StringEntry*>(address);
        return entry.capacity < 16 ? entry.text : entry.pointer;
    }
    return nullptr;
}
