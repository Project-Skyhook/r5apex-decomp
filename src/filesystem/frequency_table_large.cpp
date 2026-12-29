// Source Engine filesystem: InitializeFrequencyWeights implementation.
#include "tier0/platform.h"

namespace {
struct Weights {
    const u16* defaults;
    int useDefaults;
    u16* values;
    u8 reserved[0x30];
    u32 count;
    u32 pad;
    u32 total;
    u32 processed, pending;
};
}
extern "C" bool BuildTable_14037C6E0(Weights*);

// @decomp va=0x14037c620 symbol=InitializeFrequencyWeights_37C620 status=cleaned name=InitializeFrequencyWeights subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool InitializeFrequencyWeights_37C620(Weights* table)
{
    if (table->count)
    {
        if (table->useDefaults)
        {
            table->total = 0;
            for (u32 i = 0; i < table->count; ++i)
            {
                u16 weight = table->defaults[i];
                table->values[i] = weight;
                table->total += weight;
            }
        }
        else
        {
            for (u32 i = 0; i < table->count; ++i)
                table->values[i] = 1;
            table->total = table->count;
        }
        table->processed = 0;
        table->pending = 0;
        if (!BuildTable_14037C6E0(table))
            return false;
        table->total = 8;
        table->processed = 8;
    }
    return true;
}
