// Engine client: advances or retreats to the next/previous enabled item slot.
#include "tier0/platform.h"

namespace
{
struct Item
{
    bool enabled;
    int index;
};

extern "C" u64 g_ItemCount_167105C90;
extern "C" Item *g_Items_167105CA0[];
}

// @decomp va=0x140201330 symbol=NextEnabled_140201330 status=cleaned name=NextEnabled subsys=engine_core
extern "C" NOINLINE int NextEnabled_140201330(void *, int index)
{
    u64 count = g_ItemCount_167105C90;
    u64 i = 0;
    if (count)
    {
        Item **current = g_Items_167105CA0;
        do
        {
            Item *item = *current;
            if (item && item->enabled && item->index > index)
                return item->index;
            ++i;
            ++current;
        } while (i < count);
    }
    return -1;
}

// @decomp va=0x140201370 symbol=PreviousEnabled_140201370 status=cleaned name=PreviousEnabled subsys=engine_core
extern "C" NOINLINE int PreviousEnabled_140201370(void *, int index)
{
    int previous = -1;
    u64 count = g_ItemCount_167105C90;
    if (!count)
        return -1;
    Item **current = g_Items_167105CA0;
    for (u64 i = 0; i < count; ++i, ++current)
    {
        Item *item = *current;
        if (item && item->enabled && item->index < index)
            previous = item->index;
    }
    return previous;
}
