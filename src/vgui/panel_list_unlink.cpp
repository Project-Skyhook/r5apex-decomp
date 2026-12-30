#include "tier1/utlindexedlist.h"

namespace vgui
{
struct LLNode40
{
    u8  data[0x20];
    u16 prev;
    u16 next;
    u8  pad[0x04];
};
static_assert(sizeof(LLNode40) == 0x28, "LLNode40");

struct PanelList : CUtlIndexedList<LLNode40>
{
    void Unlink(u16 elem);
};

// @decomp va=0x14052ef90 symbol=?Unlink@PanelList@vgui@@QEAAXG@Z status=cleaned name=vgui::PanelList::Unlink subsys=vgui_and_input
DECOMP_NOINLINE void PanelList::Unlink(u16 elem)
{
    UnlinkIndex(elem);
}
}

#include "tier0/pointer_bits.h"

namespace
{
struct PanelItemNode
{
    byte item[16];
    int previous;
    int next;
};

struct PanelItemList
{
    PanelItemNode* nodes;
    s64 capacity;
    s64 growSize;
    int head;
    int tail;
    int free;
    int count;
    int used;
    int lastAllocated;
};
}

// @decomp va=0x1404d7710 symbol=UnlinkPanelListItem_1404D7710 status=cleaned name=UnlinkPanelListItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UnlinkPanelListItem_1404D7710(PanelItemList* listInput, int index)
{
    PanelItemList* list = PointerOps::ThroughSimd(listInput);
    if (static_cast<unsigned>(index) >= static_cast<unsigned>(list->capacity) || index > list->lastAllocated)
        return;
    PanelItemNode& node = list->nodes[_mm_cvtsi128_si32(_mm_cvtsi32_si128(index))];
    const int previous = node.previous;
    if (previous == index)
        return;

    if (previous != -1)
        list->nodes[previous].next = node.next;
    else
        list->head = node.next;

    if (node.next != -1)
        list->nodes[node.next].previous = node.previous;
    else
        list->tail = node.previous;

    node.next = index;
    node.previous = index;
    --list->count;
}
