// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DestroySurface.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* Create_140462930();
extern "C" void* g_Materials_14D40B378;
struct Material
{
    struct Methods
    {
        void* slots[13];
        void (*Release)(Material*);
    }* methods;
};
struct MaterialRef
{
    Material* material;
    bool borrowed;
    void* context;
    FORCEINLINE ~MaterialRef() { Shutdown(this); }
    static FORCEINLINE void Shutdown(MaterialRef* __restrict ref)
    {
        if (ref->material && g_Materials_14D40B378)
        {
            if (!ref->borrowed)
                ref->material->methods->Release(ref->material);
            ref->material = nullptr;
        }
    }
};
struct Node
{
    byte data[6];
    u16 prev, next;
};
struct Materials
{
    MaterialRef first, second, materials[12];
};
struct Surface
{
    void* table;
    void* reserved;
    void* interfaces[4];
    byte base[0xa00 - 0x30];
    void* listener;
    byte extra[0x50];
    Node* nodes;
    s64 capacity, growth;
    u16 head, tail, freeHead, count, total, last;
    byte pad[0xd88 - 0xa7c];
    Materials refs;
};
extern "C" void DestroyBase_140616890(Surface*);
extern "C" void* g_Table_1413D3528[];
extern "C" void* g_Table_1413E0CC8[];
extern "C" void* g_Table_1413E4E38[];
extern "C" void* g_Table_1413E21B8[];
extern "C" void* g_Table_1413D6268[];
extern "C" void* g_Table_1413DEF78[];
}

// @decomp va=0x1406391d0 symbol=DestroySurface_1406391D0 status=cleaned name=DestroySurface subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroySurface_1406391D0(Surface* self)
{
    self->table = g_Table_1413D3528;
    self->interfaces[0] = g_Table_1413E0CC8;
    self->interfaces[1] = g_Table_1413E4E38;
    self->interfaces[2] = g_Table_1413E21B8;
    self->interfaces[3] = g_Table_1413D6268;
    self->listener = g_Table_1413DEF78;

    self->refs.~Materials();

    if (self->last != 0xffff)
    {
        for (u16 i = self->head; i != 0xffff; )
        {
            Node& node = self->nodes[i];
            u16 next = node.next;
            _ReadWriteBarrier();
            node.prev = i;
            node.next = next == 0xffff ? self->freeHead : next;
            i = next;
        }
        if (self->head != 0xffff)
            self->freeHead = self->head;
        self->head = self->tail = 0xffff;
        self->count = 0;
    }
    if (self->growth >= 0)
    {
        if (self->nodes)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = Create_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, self->nodes);
            self->nodes = nullptr;
        }
        self->capacity = 0;
    }
    DestroyBase_140616890(self);
}
