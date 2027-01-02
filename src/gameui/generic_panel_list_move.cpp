#include "tier0/pointer_bits.h"
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Panel;
struct PanelItems
{
    Panel** rows;
    s64 capacity;
    s64 growth;
    int count;
};
struct PanelList
{
    byte reserved[0x2e8];
    PanelItems items;
    byte reserved308[0xb8];
    u16 lastItemAdded;
};
static_assert(offsetof(PanelList, items) + offsetof(PanelItems, count) == 0x300, "Panel count");
static_assert(offsetof(PanelList, lastItemAdded) == 0x3c0, "Last item index");
extern "C" void UpdatePlayerList_1409442B0(PanelList*);
extern "C" int UtlVecAddU64_1401e97e0(void*, const void*);
}
// @decomp va=0x1409424f0 symbol=GenericPanelList_MovePanelItemToBottom status=cleaned name=GenericPanelList::MovePanelItemToBottom subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void GenericPanelList_MovePanelItemToBottom(PanelList* list, Panel* row)
{
    auto* items = &list->items;
    int count = list->items.count;
    int index = 0;
    if (count <= 0)
        return;

    auto rows = items->rows;
    auto current = PointerOps::ThroughCarry(rows);
    s64 position = index;
    for (; position < count; ++index, ++position, ++current)
    {
        if (*current != row)
            continue;
        if (index != -1) // InvalidIndex() for the panel vector.
        {
            s64 remaining = count - index - 1;
            if (remaining > 0)
            {
                memmove(&rows[index], &rows[index + 1], static_cast<size_t>(remaining) * sizeof(Panel*));
                count = list->items.count;
            }
            list->items.count = count - 1;
            UtlVecAddU64_1401e97e0(items, &row);
            list->lastItemAdded = static_cast<u16>(list->items.count - 1);
            UpdatePlayerList_1409442B0(list);
        }
        return;
    }
}
