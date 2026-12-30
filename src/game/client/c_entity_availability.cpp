#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    byte reserved[0x741];
    bool registered;
    u16 handle;
    volatile byte flags;
};
struct Manager
{
    struct Methods
    {
        void* reserved[13];
        bool (*IsHidden)(Manager*, Entity*);
    }* methods;
};
extern "C" Manager* g_Manager_167F508D8;
}

// @decomp va=0x14067a570 symbol=IsEntityAvailable_14067A570 status=cleaned name=IsEntityAvailable subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsEntityAvailable_14067A570(Entity* entity)
{
    if (!entity->registered)
        return true;
    byte active = entity->flags & 1;
    if (active)
        return !g_Manager_167F508D8->methods->IsHidden(g_Manager_167F508D8, entity);
    return true;
}
