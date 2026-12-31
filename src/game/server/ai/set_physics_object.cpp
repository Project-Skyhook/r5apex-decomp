#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "game/server/entity_handle_slot.h"

namespace
{
struct PhysicsEntity
{
    byte reserved[0x3b8];
    void* object;
};
struct NPC : PhysicsEntity
{
    byte pad[0x63e8 - 0x3c0];
    void* initialized;
};
struct Node
{
    union
    {
        unsigned handle;
        Node* nextFree;
    };
    Node* next;
};
struct List
{
    int count;
    Node* head;
};
extern "C" List* g_List_14D4ECBC0;
extern "C" int g_Used_1423A218C;
extern "C" Node* g_Free_1423A21A0;

static FORCEINLINE void Remove(List* list, PhysicsEntity* entity)
{
    Node* prev = nullptr;
    Node* p = list->head;
    while (p)
    {
        const u32 handle = p->handle;
        PhysicsEntity* previous = PointerOps::ThroughCarry(
            ServerHandles::ResolveSlot<PhysicsEntity>(handle, static_cast<u16>(handle)));
        const u16 index = IndexOps::ThroughCarry(static_cast<u16>(handle));
        if (previous == entity || !ServerHandles::ResolveSlot<PhysicsEntity>(handle, index))
        {
            if (prev)
                prev->next = p->next;
            else
                list->head = p->next;
            --g_Used_1423A218C;
            p->nextFree = g_Free_1423A21A0;
            g_Free_1423A21A0 = p;
            --list->count;
            p = list->head;
            prev = nullptr;
        }
        else
        {
            prev = p;
            p = p->next;
        }
    }
}
}

// @decomp va=0x140e976d0 symbol=SetPhysicsObject_140E976D0 status=cleaned name=SetPhysicsObject subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetPhysicsObject_140E976D0(NPC* npc, void* object)
{
    PointerOps::ThroughCarry(npc)->initialized = object;
    if (!object)
        Remove(g_List_14D4ECBC0, npc);
    npc->object = object;
}

// @decomp va=0x140b5d650 symbol=Ent_SetOwnerClearList_140B5D650 status=cleaned name=Ent_SetOwnerClearList subsys=particles
extern "C" DECOMP_NOINLINE void Ent_SetOwnerClearList_140B5D650(PhysicsEntity* entity, void* owner)
{
    if (!owner)
        Remove(g_List_14D4ECBC0, entity);
    entity->object = owner;
}
