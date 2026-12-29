// Destroys a VGUI SectionedListPanel, purging item/column lists and calling the base Panel destructor.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct ItemList
{
    BufferCleanup::Buffer storage;
    int head, tail, free, count, allocated, last;
    void* elements;
};

struct SectionedListPanel
{
    struct Methods* methods;
    byte base[0x290];
    List columns;
    ItemList items, freeItems;
    List sorted;
};
extern "C" Methods Methods_14138C548;
extern "C" void ClearItems_1404BA520(ItemList*);
extern "C" void ClearColumns_1404EC190(List*);
extern "C" void Panel_Destroy_1404C3050(SectionedListPanel*);
}

// @decomp va=0x1404e8530 symbol=SectionedListPanel_Destroy_1404E8530 status=cleaned name=SectionedListPanel_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SectionedListPanel_Destroy_1404E8530(SectionedListPanel* self)
{
    self->methods = &Methods_14138C548;
    self->sorted.Destroy();
    ClearItems_1404BA520(&self->freeItems);
    BufferCleanup::Purge(self->freeItems.storage);
    ClearItems_1404BA520(&self->items);
    BufferCleanup::Purge(self->items.storage);
    ClearColumns_1404EC190(&self->columns);
    self->columns.Release();
    Panel_Destroy_1404C3050(self);
}
