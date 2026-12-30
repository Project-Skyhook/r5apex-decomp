#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "game/client/entity_root_parent.h"

namespace
{
struct ClientEntity
{
    byte prefix[0x2cac];
    unsigned flags;
};

extern "C" u32 g_ObservedEntity_141732B04;
extern "C" int GetClientEntityState_14066D190(ClientEntity*);
}

// @decomp va=0x140772700 symbol=GetObservedEntityFlag_140772700 status=cleaned name=GetObservedEntityFlag subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetObservedEntityFlag_140772700()
{
    if (g_ObservedEntity_141732B04 != ~0u)
    {
        const auto* entry = &g_entList_141f33f58[u16(g_ObservedEntity_141732B04)];
        if (PointerOps::ThroughCarry(entry)->serial == (g_ObservedEntity_141732B04 >> 16))
        {
            ClientEntity* entity = reinterpret_cast<ClientEntity*>(entry->ent);
            if (entity)
            {
                const int state = GetClientEntityState_14066D190(entity);
                if (static_cast<unsigned>(state) - 5 <= 1 || state == 2)
                    return (entity->flags >> 1) & 1u;
            }
        }
    }
    return false;
}
