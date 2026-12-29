// Source Engine AI and navigation: exact leaf lookup helpers.
#include "tier0/platform.h"

namespace
{
struct TableEntry
{
    s32         id;
    u32         pad_04;
    const char* name;
};
static_assert(sizeof(TableEntry) == 0x10, "TableEntry size");
} // namespace

extern "C" {
extern TableEntry g_Table_14172bb20[16];
}

// @decomp va=0x140efc8c0 symbol=sub_140efc8c0 status=cleaned name=sub_140efc8c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* sub_140efc8c0(s32 id)
{
    s32 lo = 0;
    s32 hi = 15;
    while (lo <= hi)
    {
        s32 mid = (hi + lo) / 2;
        s32 val = g_Table_14172bb20[mid].id;
        if (id == val)
            return g_Table_14172bb20[mid].name;
        if (id > val)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return "unsupported";
}
