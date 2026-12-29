// HUD panels: allocates a HUD item and unlinks a listener node.
#include <intrin.h>
#include "tier0/platform.h"
namespace
{
struct Item
{
    const void* methods;
    int handle, id;
    s16 index;
    byte pad[14];
    void* owner;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual Item* Allocate(size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" const void* g_ItemTable_141494180[];

struct Listener
{
    const void* methods;
    void* owner;
    Listener* next;
    Listener* previous;
};
extern "C" Listener* g_Head_14D4E6D00;
extern "C" const void* g_ListenerTable_141491D48[];
}

// @decomp va=0x140969a20 symbol=Hud_NewItem_140969A20 status=cleaned name=Hud_NewItem subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Item* Hud_NewItem_140969A20()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    Item* item = g_Allocator_14D40B538->Allocate(sizeof(Item));
    if (item)
    {
        item->methods = g_ItemTable_141494180;
        item->handle = -1;
        item->id = -1;
        item->index = -1;
        item->owner = nullptr;
        return item;
    }
    return nullptr;
}

// @decomp va=0x140973670 symbol=Hud_UnlinkListener_140973670 status=cleaned name=Hud_UnlinkListener subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_UnlinkListener_140973670(Listener* self)
{
    self->methods = g_ListenerTable_141491D48;
    _ReadWriteBarrier();
    if (self->next || self->previous || g_Head_14D4E6D00 == self)
    {
        if (auto next = self->next)
            next->previous = self->previous;
        if (auto prev = self->previous)
            prev->next = self->next;
        if (g_Head_14D4E6D00 == self)
            g_Head_14D4E6D00 = self->next;
        self->next = nullptr;
        self->previous = nullptr;
    }
}


