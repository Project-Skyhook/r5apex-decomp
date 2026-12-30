#include "tier0/platform.h"

namespace
{
struct InputStackEntry
{
    byte pad[8];
    bool enabled;
};

struct InputStackObj
{
    byte pad[8];
    InputStackEntry** items;
    byte reserved[16];
    int count;
};
}

// @decomp va=0x14039e830 symbol=CInputStackSystem_IsTopContext status=cleaned name=CInputStackSystem::vfunc_15 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CInputStackSystem_IsTopContext(InputStackObj* self, InputStackEntry* ctx)
{
    if (!ctx)
        return false;
    InputStackEntry* entry;
    s64 i = self->count;
    do
    {
        if (--i < 0)
            return false;
        entry = self->items[i];
    } while (!entry->enabled);
    return entry == ctx;
}
