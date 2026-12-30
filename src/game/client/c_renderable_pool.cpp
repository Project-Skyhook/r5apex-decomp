// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Item
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(Item*, int);
    }* methods;
    byte pad[0x10];
    u16 id;
    void* data[4];
    u64 reserved;
    Item* next;
    void* owner;
    byte pad2[0x330];
    void* attachment;
    u64 value;
    bool active;
    float scale;
};
struct Pool { byte pad[16]; Item* head; int count; };
extern "C" void Clear_14076BA10(Pool*, void**);
extern "C" void RemoveFromScene_Inner_1405C8910(u16);
extern "C" void Unreg715B_Inner_1405C8870(u16);

static DECOMP_NOINLINE void Unlink_1405C8910(Pool*, u16 id)
{
    RemoveFromScene_Inner_1405C8910(id);
}

static DECOMP_NOINLINE void Remove_1405C8870(Pool*, u16 id)
{
    Unreg715B_Inner_1405C8870(id);
}
}

// @decomp va=0x14076a0d0 symbol=RecycleRenderable_14076A0D0 status=cleaned name=RecycleRenderable subsys=client_entities
extern "C" DECOMP_NOINLINE void RecycleRenderable_14076A0D0(Pool* self, Item* item)
{
    Clear_14076BA10(self, &item->attachment);
    if (item->id != 0xffff)
    {
        Unlink_1405C8910(self, item->id);
        Remove_1405C8870(self, item->id);
    }
    item->data[0] = nullptr;
    item->data[1] = nullptr;
    item->data[2] = nullptr;
    item->owner = nullptr;
    item->attachment = nullptr;
    item->id = 0xffff;
    item->active = false;
    item->data[3] = nullptr;
    item->scale = 1.0f;
    if (self->count < 32)
    {
        ++self->count;
        item->next = self->head;
        self->head = item;
    }
    else
        item->methods->Destroy(item, 1);
}
