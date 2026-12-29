// Source Engine: Initializes LinkManager vtable, empty sentinel heads, and backing storage fields.

#include "tier0/platform.h"

struct LinkNode
{
    u16 prev, next, count, first, last;
};

struct LinkStorage
{
    LinkNode* nodes;
    s64 capacity, grow;
    u16 head, tail, free, count, used, last;
    LinkNode* elements;
};

extern "C" u16 AllocateLink_140481BF0(LinkStorage*, u16);
extern "C" void* g_LinkVtable_14136BC08[];

struct LinkManager
{
    void** vtable;
    void* owner;
    u64 reserved;
    void* data;
    s64 capacity, grow;
    LinkStorage list;
    u64 size, free;
    void* elements;
    u16 heads[3];
    u16 flags;

    FORCEINLINE u16 NewHead()
    {
        u16 index = AllocateLink_140481BF0(&list, 0xffff);
        list.nodes[index].next = 0xffff;
        list.nodes[index].prev = 0xffff;
        list.nodes[index].count = 0;
        return index;
    }
};

// @decomp va=0x140470c80 symbol=InitLinkManager_140470C80 status=cleaned name=InitLinkManager_140470C80 subsys=engine_core
extern "C" DECOMP_NOINLINE LinkManager* InitLinkManager_140470C80(LinkManager* self, void* owner)
{
    self->vtable = g_LinkVtable_14136BC08;
    self->data = nullptr;
    self->capacity = 0;
    self->grow = 0;
    auto& list = self->list;
    list.nodes = nullptr;
    list.capacity = 0;
    static_cast<volatile LinkStorage&>(list).grow = 0;
    list.elements = static_cast<volatile LinkStorage&>(list).nodes;
    list.used = 0;
    list.last = 0xffff;
    list.head = 0xffff;
    list.tail = 0xffff;
    list.free = 0xffff;
    list.count = 0;
    self->elements = self->data;
    self->size = 0;
    self->free = 0xffff;
    static_cast<volatile LinkManager*>(self)->owner = owner;
    self->reserved = 0;
    self->heads[0] = self->NewHead();
    self->heads[1] = self->NewHead();
    self->heads[2] = self->NewHead();
    self->flags &= ~1;
    self->flags |= 2;
    return self;
}
