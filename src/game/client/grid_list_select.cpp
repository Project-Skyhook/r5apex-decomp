#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/platform.h"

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

}

// @decomp va=0x1409304f0 symbol=GridList_Select_1409304F0 status=cleaned name=GridButtonListPanel::Select subsys=client_entities
extern "C" DECOMP_NOINLINE void GridList_Select_1409304F0(GridList* list, int selection)
{
    for (int index = 0; index < list->count; ++index)
    {
        union { Item* item; Item** items; };
        items = list->items;
        item = PointerOps::ThroughSimd(items)[index];
        auto* methods = item->methods;
        if (index == selection)
        {
            _ReadWriteBarrier();
            methods->SetSelected(item, true);
            auto current = list->items[index];
            current->methods->RequestFocus(current, 0);
            list->selected = index;
        }
        else
            methods->SetSelected(item, false);
    }
}
