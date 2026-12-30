#include "tier0/platform.h"
#include "tier1/utl_key_hash.h"

namespace
{
struct KeyTable
{
    byte pad00[0x40];
    const u64* values;
    const s32* volatile slots;
    byte pad50[16];
    u32 mask;
};
}

// @decomp va=0x14025b410 symbol=FindKeyIndex_14025B410 status=cleaned name=FindKeyIndex subsys=engine_core
extern "C" DECOMP_NOINLINE s32 FindKeyIndex_14025B410(KeyTable* table, u64 key)
{
    u32 slot = UtlKeyHash::HashKey(key);
    const u64* values = table->values;
    const u64* entry;
    for (;;)
    {
        slot &= table->mask;
        const s32 index = table->slots[slot];
        if (index >= 0)
        {
            if (values[index] == key)
            {
                entry = &values[index];
                break;
            }
        }
        else if (index == -1)
        {
            entry = nullptr;
            break;
        }
        ++slot;
    }
    return entry != nullptr ? s32(entry - table->values) : 0xffff;
}
