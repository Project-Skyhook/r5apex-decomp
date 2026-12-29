// Destroys VGUI NodeStorage by freeing its backing buffer and walking active linked nodes.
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

struct Node
{
    byte data[0x570];
    List items;
    byte extra[0x48];
    int prev, next;
};

struct NodeStorage
{
    void* methods;
    byte base[0x8d0];
    List values;
    byte pad[0x50];
    BufferCleanup::Buffer nodes;
    int head, tail, firstFree, count, allocated, last;
    Node* elements;
    void* owner;
    void* data;
};
extern "C" void* Methods_1413994F0[];
extern "C" void* Methods_141399878[];
}

// @decomp va=0x14051b830 symbol=NodeStorage_Destroy_14051B830 status=cleaned name=NodeStorage_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void NodeStorage_Destroy_14051B830(NodeStorage* self)
{
    self->methods = Methods_1413994F0;
    void* data = self->data;
    if (data)
    {
        using namespace BufferCleanup;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->Free(data);
        self->data = nullptr;
    }
    if (self->last != -1)
    {
        for (int i = self->head; i != -1;)
        {
            auto& node = static_cast<Node*>(self->nodes.data)[i];
            int next = node.next;
            node.items.Destroy();
            node.prev = i;
            node.next = next == -1 ? self->firstFree : next;
            i = next;
        }
        if (self->head != -1)
            self->firstFree = self->head;
        self->head = self->tail = -1;
        self->count = 0;
    }
    BufferCleanup::Purge(self->nodes);
    self->values.Destroy();
    self->methods = Methods_141399878;
}
