// Source Engine vgui: ListView_SelectWithModifiers implementation.
#include "tier0/platform.h"

namespace
{
struct Input
{
    struct Methods
    {
        void* slots[18];
        bool (*IsKeyDown)(Input*, int);
    }* methods;
};
struct ListItem
{
    struct Methods
    {
        void* slots[15];
        void (*RequestFocus)(ListItem*, int);
    }* methods;
};
struct ListView
{
    struct Methods
    {
        void* slots0[248];
        void (*OnItemSelected)(ListView*, int);
        void* slots1[8];
        void (*SelectItem)(ListView*, int);
    }* methods;
    byte reserved[0x280];
    u64* items;
    byte reserved2[0x88];
    int rangeEnd;
};
extern "C" Input* g_Input_14D40B3B8;
extern "C" void ToggleSelection_1404B9950(ListView*, int);
}

// @decomp va=0x1404b9e30 symbol=ListView_SelectWithModifiers_1404B9E30 status=cleaned name=ListView_SelectWithModifiers subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListView_SelectWithModifiers_1404B9E30(ListView* view, int index)
{
    if (g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x4f) ||
        g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x50))
        ToggleSelection_1404B9950(view, index);
    else if (g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x53) ||
             g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x54))
    {
        auto item = reinterpret_cast<ListItem*>(view->items[static_cast<ptrdiff_t>(index) * 2]);
        item->methods->RequestFocus(item, 0);
        view->rangeEnd = index;
    }
    else
        view->methods->SelectItem(view, index);
    view->methods->OnItemSelected(view, index);
}
