// @decomp-flags /d2SSAOptimizer-
#include "tier1/utlvector.h"

namespace
{
struct Key
{
    u32 reserved : 1;
    u32 first : 6;
    u32 second : 9;
    u32 third : 11;
    u32 last : 5;
};
struct Entity
{
    struct Table { void* slots[0x3c0 / 8]; bool (*Active)(Entity*); }* methods;
    byte pad[0x764 - 8];
    Key key;
};
extern "C" CUtlVector<Entity*> g_Pending_16432C028;
}

// @decomp va=0x140609f60 symbol=FindPendingEntity_140609F60 status=cleaned name=FindPendingEntity subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* FindPendingEntity_140609F60(const Key& key)
{
    int count = g_Pending_16432C028.Count();
    for (int i = 0; i < count; ++i)
    {
        Entity* entity = g_Pending_16432C028[i];
        if (!entity || !entity->methods->Active(entity))
            continue;
        const Key& other = entity->key;
        if (&key == &other || (key.first == other.first && key.second == other.second &&
            key.third == other.third && key.last == other.last))
            return entity;
    }
    return nullptr;
}
