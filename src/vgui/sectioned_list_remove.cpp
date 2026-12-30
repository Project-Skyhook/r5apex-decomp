#include "tier0/platform.h"
#include "panel_vector_remove.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* pad00[86];
        void (*MarkForDeletion)(Panel*);
    }* methods;
};

struct Item
{
    Panel* panel;
    int prev;
    int next;
};
struct Items
{
    Item* data;
    u32 capacity;
    byte pad0C[0xc];
    int head;
    int tail;
    int free;
    int count;
    byte pad28[0x4];
    int last;
};

extern "C" void UtlLinkedListInt_Unlink(Items*, int);
static FORCEINLINE bool IsValid(const Items& items, int id)
{
    if (u32(id) >= items.capacity || id > items.last)
        return false;
    auto& item = items.data[id];
    return item.prev != id || item.next == id;
}
struct SectionList
{
    struct Methods
    {
        void* pad[72];
        void (*InvalidateLayout)(SectionList*, bool, bool);
    }* methods;
    byte pad08[0x2b0];
    Items items;
    byte pad2E8[0x40];
    CUtlVector<Panel*> selection;
    byte pad348[0x29];
    bool dirty;
};
}

// @decomp va=0x1404ea400 symbol=SectionedListPanel_RemoveItem status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool SectionedListPanel_RemoveItem(SectionList* self, int id)
{
    auto& items = self->items;
    if (!IsValid(items, id))
        return false;

    auto* __restrict data = items.data;
    FindAndRemove<Panel*, Panel* const&>(self->selection, data[id].panel);
    auto elements = items.data;
    self->dirty = true;
    Panel* panel = elements[id].panel;
    panel->methods->MarkForDeletion(panel);

    UtlLinkedListInt_Unlink(&items, id);
    items.data[id].next = items.free;
    items.free = id;
    self->methods->InvalidateLayout(self, false, false);
    return true;
}
