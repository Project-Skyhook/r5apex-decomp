#include "tier0/platform.h"

namespace
{
struct PanelItem
{
    struct Methods
    {
        void* slots[6];
        void (*Destroy)(PanelItem*, int);
    }* methods;
};

struct ItemPanel
{
    struct Methods
    {
        void* slots[72];
        void (*InvalidateLayout)(ItemPanel*, bool, bool);
        void* reserved[192];
        void (*OnValueChanging)(ItemPanel*);
    }* volatile methods;
    byte pad08[0x324];
    int current;
    byte pad330[0x38];
    PanelItem** items;
    byte pad370[0x10];
    int count;
};
}

// @decomp va=0x1404e6a50 symbol=SetPanelValue_1404E6A50 status=cleaned name=sub_1404e6a50 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetPanelValue_1404E6A50(ItemPanel* self, int value)
{
    if (value != self->current)
    {
        self->methods->OnValueChanging(self);
        for (int i = 0; i < self->count; ++i)
        {
            PanelItem* item = self->items[i];
            if (item)
                item->methods->Destroy(item, 1);
        }
        static_cast<volatile ItemPanel*>(self)->count = 0;
        self->methods->InvalidateLayout(self, false, false);
    }
    self->current = value;
}
