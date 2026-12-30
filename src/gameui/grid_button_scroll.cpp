#include <intrin.h>
#include "tier0/platform.h"
#include "vgui/panel_dispatch.h"

namespace
{
struct Item
{
    struct Methods
    {
        void* (*GetVPanel)(Item*);
        void* reserved[14];
        void (*RequestFocus)(Item*, int);
        void* unused[270];
        void (*SetSelected)(Item*, bool);
    }* methods;
};

struct ScrollBar
{
    struct Methods
    {
        void* reserved[239];
        void (*SetValue)(ScrollBar*, int);
        int (*GetValue)(ScrollBar*);
    }* methods;
};

struct GridList
{
    struct Methods
    {
        void* reserved[5];
        void (*OnScrollChanged)(GridList*);
    }* methods;
    byte pad[0x2d0];
    Item** items;
    byte reserved[0x10];
    int count;
    Item* viewport;
    ScrollBar* scrollbar;
    byte padding[0x10];
    int rowGap;
    byte extra[0xc];
    int itemHeight;
    int columns;
    int selected;
};

struct PanelSurface
{
    struct Methods
    {
        void* reserved[12];
        void (*GetSize)(PanelSurface*, void*, int*, int*);
    }* methods;
};

extern "C" PanelSurface* g_PanelSurface_14D40B358;
}

// @decomp va=0x140930580 symbol=GridList_ScrollToIndex status=cleaned name=GridButtonListPanel::vfunc_265 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridList_ScrollToIndex(GridList* list, int index)
{
    {
        int width, height;
        PanelSurface* surface = PanelDispatch::Receiver(g_PanelSurface_14D40B358);
        auto* methods = surface->methods;
        Item* viewport = list->viewport;
        methods->GetSize(surface, viewport->methods->GetVPanel(viewport), &width, &height);

        const int itemHeight = list->itemHeight;
        const int row = index / list->columns;
        const int top = row * (list->rowGap + itemHeight);
        unsigned total;
        _addcarry_u32(0, top, itemHeight, &total);
        const int bottom = total;
        _ReadWriteBarrier();
        const int scroll = list->scrollbar->methods->GetValue(list->scrollbar);
        if (top < scroll)
            list->scrollbar->methods->SetValue(list->scrollbar, top);
        else if (bottom > scroll + height)
            list->scrollbar->methods->SetValue(list->scrollbar, bottom - height);
    }
    list->methods->OnScrollChanged(list);
}
