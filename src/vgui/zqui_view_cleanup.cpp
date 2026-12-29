// Destroys a VGUI ListViewPanel by marking item panels for deletion and releasing list/image buffers.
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
struct ListViewPanel
{
    void** methods;
    byte pad[0x278];
    Panel* bar;
    Items items;
    List sorted;
    byte extra[0x18];
    List selected;
    byte colors[9];
    bool ownsImages;
    void* images;
};
extern "C" void* Methods_14137DAE0[];
extern "C" void DestroyImages_1404AFBB0(void*);
extern "C" void ClearItems_1404BA520(Items*);
extern "C" void Panel_Destroy_1404C3050(ListViewPanel*);
}

// @decomp va=0x1404b81a0 symbol=ListViewPanel_Destroy_1404B81A0 status=cleaned name=ListViewPanel_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListViewPanel_Destroy_1404B81A0(ListViewPanel* self)
{
    self->methods = Methods_14137DAE0;
    for (int i = self->items.head; i != -1; i = self->items[i].next)
    {
        auto panel = self->items[i].panel;
        panel->methods->MarkForDeletion(panel);
    }
    auto& items = self->items;
    items.RemoveAll();
    self->sorted.count = 0;
    self->selected.count = 0;
    _ReadWriteBarrier();
    if (self->bar)
        self->bar->methods->Destroy(self->bar, 1);
    if (self->ownsImages)
    {
        if (self->images)
            DestroyImages_1404AFBB0(self->images);
        self->images = nullptr;
    }
    self->selected.Destroy();
    self->sorted.Destroy();
    ClearItems_1404BA520(&items);
    BufferCleanup::Purge(items.storage);
    Panel_Destroy_1404C3050(self);
}
