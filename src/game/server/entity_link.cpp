// @decomp-flags /d2SSAOptimizer-
#include "game/shared/entity_link.h"

using namespace EntityLinks;

namespace
{
struct Entity
{
    struct Methods
    {
        void* unused[0x6f8 / sizeof(void*)];
        void (*Changed)(Entity*, u32*);
    }* methods;
    u32 handle;
    byte pad[0x22c - 12];
    u32 links;
    u32 flags;
    u32 state;
};
struct Slot { Entity* entity; u32 serial; byte pad[36]; };
struct Manager
{
    struct Methods
    {
        void* unused;
        Node* (*Find)(Manager*, Entity*);
        Node* (*Create)(Manager*, Entity*);
    }* methods;
};
extern "C" Manager* g_Manager_14238DC88;
extern "C" Slot g_Slots_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    return g_Slots_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? g_Slots_14241F1A8[u16(handle)].entity : nullptr;
}

static FORCEINLINE Node* FindList(Entity* self)
{
    if (!(self->links & 1) || !g_Manager_14238DC88)
        return nullptr;
    return g_Manager_14238DC88->methods->Find(g_Manager_14238DC88, self);
}

extern "C" int g_TotalCount_14D4EB6A8;
extern "C" Pool g_Pool_14238D560;
}

static FORCEINLINE void ChangeState(u32* flags, u32 state)
{
    if (*flags != state)
    {
        auto target = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(flags) - 0x234);
        target->methods->Changed(target, flags);
        *flags = state;
    }
}

// @decomp va=0x140bcc7b0 symbol=LinkEntity_140BCC7B0 status=cleaned name=LinkEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE Node* LinkEntity_140BCC7B0(Entity* self, Entity* target)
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
        list = !g_Manager_14238DC88 ? nullptr : g_Manager_14238DC88->methods->Create(g_Manager_14238DC88, self);
        list->next = list;
        list->previous = list;
    }

    Node* node = AllocateNode<g_Pool_14238D560, &g_TotalCount_14D4EB6A8>();
    if (!node)
        return nullptr;
    node->handle = target->handle;
    node->next = list->next;
    node->previous = list;
    list->next = node;
    node->next->previous = node;
    if (!(self->flags & 1) && !(target->flags & 1))
        ChangeState(&target->state, target->state | 1);
    return node;
}
