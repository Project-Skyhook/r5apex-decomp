// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <new>

namespace
{
struct Entity
{
    void* methods;
    u32 handle;
    byte pad[0x58 - 12];
    byte flags;
    byte reserved[0x98 - 0x59];
    u32 state;
    byte gap[0x8bc - 0x9c];
    u32 links;
};
struct Slot { Entity* entity; u32 serial; byte pad[20]; };
struct Node { u32 handle; Node* next; Node* previous; };
struct Manager
{
    struct Methods
    {
        void* unused;
        Node* (*Find)(Manager*, Entity*);
        Node* (*Create)(Manager*, Entity*);
    }* methods;
};
extern "C" Manager* g_Manager_142322CE8;
extern "C" Slot g_Slots_141F33F58[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    return g_Slots_141F33F58[u16(handle)].serial == (handle >> 16)
        ? g_Slots_141F33F58[u16(handle)].entity : nullptr;
}

static FORCEINLINE Node* FindList(Entity* self)
{
    if (!(self->links & 1) || !g_Manager_142322CE8)
        return nullptr;
    return g_Manager_142322CE8->methods->Find(g_Manager_142322CE8, self);
}

struct Block { Block* next; };
struct Pool
{
    int blockSize;
    int capacity;
    int grow;
    int used;
    int peak;
    u16 alignment;
    u16 blobs;
    u8 reserved[8];
    Block* free;
};

extern "C" Pool g_Pool_14232B470;
extern "C" void AddBlob_1404795B0(Pool*);

static FORCEINLINE Node* AllocateNode()
{
    Pool& pool = g_Pool_14232B470;
    Block* block;
    if (sizeof(Node) > size_t(pool.blockSize))
        goto failed;
    if (!pool.free)
    {
        if (!pool.grow && pool.blobs > 0)
            goto failed;
        AddBlob_1404795B0(&pool);
        if (!pool.free)
            goto failed;
    }
    ++pool.used;
    pool.peak = pool.peak <= pool.used ? pool.used : pool.peak;
    block = pool.free;
    pool.free = block->next;
    return ::new (block) Node;
failed:
    return nullptr;
}
}

// @decomp va=0x14084c6e0 symbol=LinkEntity_14084C6E0 status=cleaned name=LinkEntity subsys=client_entities
extern "C" DECOMP_NOINLINE Node* LinkEntity_14084C6E0(Entity* self, Entity* target)
{
    if (self == target)
        return nullptr;
    if (target->flags & 1)
        return nullptr;
    Node* list = FindList(self);
    if (list)
    {
        for (Node* node = list->next; node != list; node = node->next)
            if (Resolve(node->handle) == target)
                return node;
    }
    else
    {
        self->links |= 1;
        // Linking requires a live manager and a valid list head.
        list = !g_Manager_142322CE8 ? nullptr : g_Manager_142322CE8->methods->Create(g_Manager_142322CE8, self);
        list->next = list;
        list->previous = list;
    }

    Node* node = AllocateNode();
    if (!node)
        return nullptr;
    node->handle = target->handle;
    node->next = list->next;
    node->previous = list;
    list->next = node;
    node->next->previous = node;
    if (!(self->flags & 1) && !(target->flags & 1))
        target->state |= 1;
    return node;
}
