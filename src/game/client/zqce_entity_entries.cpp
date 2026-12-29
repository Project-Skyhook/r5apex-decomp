// Client entities: walks the linked entity list and invokes each entity update.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct ClientEntity
{
    struct Methods
    {
        void* reserved[101];
        void (*Update)(ClientEntity*);
    }* methods;
};

struct EntityList
{
    struct Entry
    {
        ClientEntity* entity;
        u16 previous;
        u16 next;
        unsigned reserved;
    };

    Entry* entries;
    byte reserved08[16];
    u16 head;
};

extern "C" EntityList g_EntityList_1422B3FE0;

FORCEINLINE void UpdateEntries()
{
    u16 index = g_EntityList_1422B3FE0.head;
    ClientEntity* entity;
    do
    {
        if (index == 0xffff)
            return;

        const size_t offset = static_cast<size_t>(index) * 2;
        auto* entries = reinterpret_cast<const u64*>(g_EntityList_1422B3FE0.entries);
        entity = reinterpret_cast<ClientEntity*>(entries[offset]);
        index = reinterpret_cast<const u16*>(entries + offset + 1)[1];
        if (entity)
            entity->methods->Update(entity);
    } while (entity);
}
}

// @decomp va=0x140617c30 symbol=UpdateEntityEntries_140617C30 status=cleaned name=UpdateEntityEntries_617C30 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateEntityEntries_140617C30()
{
    UpdateEntries();
}

// @decomp va=0x140617c80 symbol=UpdateEntityEntries_140617C80 status=cleaned name=UpdateEntityEntries_617C80 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateEntityEntries_140617C80()
{
    UpdateEntries();
}
