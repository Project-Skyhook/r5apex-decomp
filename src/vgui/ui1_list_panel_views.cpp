// Source Engine vgui: vgui::ListPanel::FindItemByUserData and vgui::ListPanel::ClearSelectionAndStopDrag helpers.
#include "tier0/platform.h"

namespace
{
struct Item
{
    void* keyValues;
    u64 userData;
};

struct ItemNode
{
    Item* item;
    int previous;
    int next;
};

struct ColumnDrag
{
    struct Methods
    {
        void* reserved;
        void (*OnDragEvent)(ColumnDrag*, int);
    }* methods;
};

struct ListPanel
{
    struct Methods
    {
        void* slots0[276];
        int (*InvalidItemId)(ListPanel*);
        void* slots1[10];
        void (*ClearSelectedItems)(ListPanel*);
    }* methods;
    byte reserved[0x148];
    ColumnDrag* dragTargets[2];
    byte reserved1[0x198];
    ItemNode* items;
    byte reserved2[0x10];
    int firstItem;
};
}

// @decomp va=0x1404b0e60 symbol=ListPanel_FindItemByUserData_1404B0E60 status=cleaned name=vgui::ListPanel::FindItemByUserData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int ListPanel_FindItemByUserData_1404B0E60(ListPanel* panel, u64 userData)
{
    for (int item = panel->firstItem; item != -1; item = panel->items[item].next)
    {
        if (panel->items[item].item->userData == userData)
            return item;
    }
    return panel->methods->InvalidItemId(panel);
}

// @decomp va=0x1404b1a60 symbol=ListPanel_ClearSelectionAndStopDrag_1404B1A60 status=cleaned name=vgui::ListPanel::ClearSelectionAndStopDrag subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_ClearSelectionAndStopDrag_1404B1A60(ListPanel* panel)
{
    panel->methods->ClearSelectedItems(panel);
    auto targets = panel->dragTargets;
    auto remaining = sizeof(panel->dragTargets) / sizeof(panel->dragTargets[0]);
    do
    {
        auto target = *targets;
        if (target)
            target->methods->OnDragEvent(target, 3);
        ++targets;
    } while (--remaining);
}


