#include "tier0/platform.h"

namespace
{
struct ShortNameEntry
{
    char name[2];
    u16 reserved;
    s32 value;
};

extern "C" const s64 g_ShortNameCount_167105C90;
extern "C" ShortNameEntry* const g_ShortNames_167105CA0[];
}

// @decomp va=0x1402012e0 symbol=CEngineClient_vfunc_454 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_vfunc_454(void*, s32 start)
{
    const s64 packedCount = static_cast<const volatile s64&>(g_ShortNameCount_167105C90);
    const s32 count = static_cast<s32>(packedCount);
    if (start >= count)
        return -1;

    s64 index = start;
    const s64 signedLimit = count;
    if (index >= signedLimit)
        return -1;
    auto cursor = g_ShortNames_167105CA0 + index;
    do
    {
        const ShortNameEntry* entry = *cursor;
        if (entry->name[0] && !entry->name[1])
            return entry->value;
        ++index;
        ++cursor;
    }
    while (index < signedLimit);
    return -1;
}
