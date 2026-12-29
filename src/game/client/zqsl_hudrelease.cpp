#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entry { u32 flags; byte data[12]; };
struct Manager { byte pad[0x60]; byte* storage; };
struct Context { byte pad[8]; Manager* manager; };
struct Item;
struct Registry
{
    byte pad[0xfa20];
    Context* context;
    int slot;
    Item** items;
    byte reserved[16];
    int count;

    FORCEINLINE int Find(Item* item)
    {
        for (int i = 0; i < count; ++i)
            if (items[i] == item)
                return i;
        return -1;
    }
    FORCEINLINE void Remove(Item* item)
    {
        int i = Find(item);
        if (i != -1 && count > 0)
        {
            if (i != count - 1)
                items[i] = items[count - 1];
            --count;
        }
    }
};
struct Link { Link* prev; Link* next; Item* item; };
struct Parent { byte pad[0x150]; Item* slots[1]; };
struct Resource
{
    struct Methods { void (*Destroy)(Resource*, unsigned); }* methods;
};
extern "C" void* g_HudTable_1414912D0[];
extern "C" void* g_BaseTable_141491BF0[];
extern "C" void Unregister_140B34440(void*, Entry*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

struct Item
{
    void** table;
    Link link;
    byte pad[8];
    Parent* parent;
    byte pad2[8];
    Registry* registry;
    byte pad3[0x118];
    Resource* resource;
    byte pad4[8];
    Entry* groups[28];
    Entry* extra[4];
    Entry* single;

    FORCEINLINE void Reset()
    {
        if (resource)
        {
            resource->methods->Destroy(resource, 1);
            resource = nullptr;
        }
    }
    static FORCEINLINE void Release(Context* context, Entry*& slot)
    {
        Entry* entry = slot;
        if (entry)
        {
            if (entry->flags & 0x8000000)
                Unregister_140B34440(context->manager->storage + 0x4050, entry);
            SizedDelete_14117FCF0(entry, sizeof(Entry));
            slot = nullptr;
        }
    }
};
}

// @decomp va=0x14097d7e0 symbol=DestroyItem_14097D7E0 status=cleaned name=HudItem__Destroy subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void DestroyItem_14097D7E0(Item* self)
{
    self->table = g_HudTable_1414912D0;
    self->registry->Remove(self);
    self->Reset();
    Context* context = self->registry->context;
    Entry** slot = self->groups;
    for (size_t i = 7; i > 0; --i)
        for (size_t j = 4; j > 0; --j)
            Item::Release(context, *slot++);
    slot = self->extra;
    for (size_t j = 4; j > 0; --j)
        Item::Release(context, *slot++);
    Entry* single = self->single;
    Item::Release(context, single);
    self->single = nullptr;
    self->Reset();
    if (self->parent)
    {
        self->parent->slots[self->registry->slot] = nullptr;
    }
    self->parent = nullptr;
    _ReadWriteBarrier();
    if (self->link.next)
    {
        Link* current = self->link.next;
        do
        {
            Link* next = current->next;
            current->prev = nullptr;
            current->next = nullptr;
            current->item = nullptr;
            current = next;
        } while (current);
    }
    reinterpret_cast<Item*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)self)))->link.next = nullptr;
    if (self->link.prev)
    {
        self->link.prev->next = nullptr;
        if (self->link.next)
            self->link.next->prev = self->link.prev;
    }
    self->link.item = nullptr;
    static_cast<volatile Item*>(self)->table = g_BaseTable_141491BF0;
}
