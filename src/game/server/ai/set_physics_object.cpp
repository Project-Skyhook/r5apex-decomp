#include "game/server/server_physics_body.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "game/server/entity_handle_slot.h"

namespace
{
using ServerPhysics::Entity;
using ServerPhysics::PhysicsObject;

struct NPC : Entity
{
    byte pad[0x63e8 - 0x3c0];
    PhysicsObject* initialized;
};
struct Player : Entity
{
    byte reserved[0x62d0 - 0x3c0];
    PhysicsObject* bodies[2];
};
static_assert(sizeof(Entity) == 0x3c0, "Server entity size");
extern "C" void SetCollisionFlags_140B72A90(ServerPhysics::Collision*, unsigned);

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

static FORCEINLINE void Remove(List* list, Entity* entity)
{
    Node* prev = nullptr;
    Node* p = list->head;
    while (p)
    {
        const u32 handle = p->handle;
        Entity* previous = PointerOps::ThroughCarry(
            ServerHandles::ResolveSlot<Entity>(handle, static_cast<u16>(handle)));
        const u16 index = IndexOps::ThroughCarry(static_cast<u16>(handle));
        if (previous == entity || !ServerHandles::ResolveSlot<Entity>(handle, index))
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
extern "C" DECOMP_NOINLINE void SetPhysicsObject_140E976D0(NPC* npc, PhysicsObject* object)
{
    PointerOps::ThroughCarry(npc)->initialized = object;
    if (!object)
        Remove(g_List_14D4ECBC0, npc);
    npc->physics = object;
}

// @decomp va=0x140b5d650 symbol=Ent_SetOwnerClearList_140B5D650 status=cleaned name=Ent_SetOwnerClearList subsys=particles
extern "C" DECOMP_NOINLINE void Ent_SetOwnerClearList_140B5D650(Entity* entity, PhysicsObject* owner)
{
    if (!owner)
        Remove(g_List_14D4ECBC0, entity);
    entity->physics = owner;
}

// @decomp va=0x140b5d750 symbol=Ent_UnlinkPhysics_140B5D750 status=cleaned name=Ent_UnlinkPhysics subsys=particles
extern "C" DECOMP_NOINLINE void Ent_UnlinkPhysics_140B5D750(Entity* entity)
{
    if (!entity->physics)
        return;
    Remove(g_List_14D4ECBC0, entity);
    PhysObj_Unlink_140BD6260(entity->physics, entity);
    entity->physics = nullptr;
}

// @decomp va=0x140dd3f80 symbol=CPlayer_ResetPhysics_140DD3F80 status=cleaned name=CPlayer::ResetPhysics subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_ResetPhysics_140DD3F80(Player* player)
{
    PointerOps::ThroughCarry(player)->physics = nullptr;
    SetCollisionFlags_140B72A90(&player->collision, player->collision.flags & ~0x800u);
    PhysicsObject* object = player->physics;
    using Query = bool (*)(PhysicsObject*);
    if (object && reinterpret_cast<Query>(object->methods[1])(object))
        SetCollisionFlags_140B72A90(&player->collision, player->collision.flags | 0x800u);
    Remove(g_List_14D4ECBC0, player);

    auto detach = [](PhysicsObject*& slot)
    {
        if (PhysicsObject* body = slot)
        {
            using Reset = void (*)(PhysicsObject*, s32);
            reinterpret_cast<Reset>(body->methods[9])(body, 0);
            PhysObj_Unlink_140BD6260(slot, nullptr);
            slot = nullptr;
        }
    };
    detach(player->bodies[0]);
    detach(player->bodies[1]);
    Ent_UnlinkPhysics_140B5D750(player);
}
