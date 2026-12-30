// @decomp-ltcg
#include <stddef.h>
#include "tier0/platform.h"

namespace
{
struct HandleEntity
{
    struct Methods
    {
        void (*SetHandle)(HandleEntity*, const u32*);
    }* methods;
};
struct EntitySlot
{
    HandleEntity* entity;
    int serial;
    int reserved;
    EntitySlot* previous;
    EntitySlot* next;
};
struct EntityList
{
    struct Methods
    {
        void* reserved;
        void (*Added)(EntityList*, HandleEntity*, const u32*);
    }* methods;
    EntitySlot slots[65536];
    EntitySlot* first;
    EntitySlot* last;
};
static_assert(sizeof(EntitySlot) == 0x20, "Client entity slot");
static_assert(offsetof(EntityList, first) == 0x200008, "First entity link");

struct ClientEntity
{
    byte pad[0x10];
    struct Network
    {
        struct Methods
        {
            void* reserved;
            HandleEntity* (*GetEntity)(Network*);
        }* methods;
    } network;
    byte render[0x20];
    int index;
};
struct Client
{
    struct Methods
    {
        void* pad[49];
        void (*Register)(Client*, void*, int);
    }* methods;
};
extern "C" Client* g_Client_14D415040;
extern "C" EntityList g_List_141F33F50;
extern "C" int EntityGroup_140617110(ClientEntity*);
extern "C" void FinishInit_140617090(ClientEntity*, bool);

static FORCEINLINE void Link(EntitySlot* slot)
{
    if (slot->previous != slot)
    {
        if (slot->previous)
            slot->previous->next = slot->next;
        else
            g_List_141F33F50.first = slot->next;
        if (slot->next)
            slot->next->previous = slot->previous;
        else
            g_List_141F33F50.last = slot->previous;
        slot->next = slot;
        slot->previous = slot;
    }
    slot->next = nullptr;
    slot->previous = g_List_141F33F50.last;
    g_List_141F33F50.last = slot;
    if (!slot->previous)
        g_List_141F33F50.first = slot;
    else
        slot->previous->next = slot;
}
}

// @decomp va=0x1406171f0 symbol=ClientEntity_Init_1406171F0 status=cleaned name=ClientEntity::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientEntity_Init_1406171F0(ClientEntity* self, int index, int serial, bool active)
{
    self->index = index;
    g_Client_14D415040->methods->Register(g_Client_14D415040, self->render, EntityGroup_140617110(self));
    HandleEntity* entity = self->network.methods->GetEntity(&self->network);
    EntitySlot* slot = &g_List_141F33F50.slots[index];
    slot->entity = entity;
    if (serial != -1)
        slot->serial = serial;
    Link(slot);
    u32 handle = (u32(slot->serial) << 16) | index;
    entity->methods->SetHandle(entity, &handle);
    u32 added = handle;
    g_List_141F33F50.methods->Added(&g_List_141F33F50, entity, &added);
    FinishInit_140617090(self, active);
    return true;
}
