#include <intrin.h>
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

struct Panel
{
    struct Methods
    {
        void* slots[37];
        void (*Destroy)(Panel*, int);
        void* other[48];
        void (*MarkForDeletion)(Panel*);
    }* methods;
};
struct Item
{
    Panel* panel;
    Panel* label;
    int prev, next;
};

struct Items
{
    BufferCleanup::Buffer storage;
    int head, tail, firstFree, count, allocated, last;
    Item* elements;

    FORCEINLINE Item& operator[](int i)
    {
        return static_cast<Item*>(storage.data)[i];
    }

    FORCEINLINE void RemoveAll()
    {
        if (last == -1)
            return;
        for (int i = head; i != -1;)
        {
            auto& item = (*this)[i];
            int next = (*this)[i].next;
            (*this)[i].prev = i;
            item.next = next == -1 ? firstFree : next;
            i = next;
        }
        if (head != -1)
            firstFree = head;
        head = tail = -1;
        count = 0;
    }
};
struct PanelListPanel
{
    struct Methods
    {
        void* slots[72];
        void (*InvalidateLayout)(PanelListPanel*, int, int);
    }* methods;
    byte pad[0x278];
    Items items;
    List sorted;
};

extern "C" PanelListPanel::Methods Methods_141383758;
extern "C" void ClearItems_1404D76B0(Items*);
extern "C" void DestroyPanel_1404C3050(PanelListPanel*);
}

// @decomp va=0x1404d6900 symbol=PanelListPanel_Destroy_1404D6900 status=cleaned name=PanelListPanel_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PanelListPanel_Destroy_1404D6900(PanelListPanel* self)
{
    self->methods = &Methods_141383758;
    for (int i = self->items.head; i != -1; i = self->items[i].next)
    {
        auto panel = self->items[i].panel;
        if (panel)
            panel->methods->Destroy(panel, 1);
    }
    auto& items = self->items;
    items.RemoveAll();
    static_cast<volatile PanelListPanel*>(self)->sorted.count = 0;
    static_cast<volatile PanelListPanel*>(self)->methods->InvalidateLayout(self, false, false);
    self->sorted.Destroy();
    ClearItems_1404D76B0(&items);
    BufferCleanup::Purge(items.storage);
    DestroyPanel_1404C3050(self);
}
