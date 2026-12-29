#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetCollisionMask.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    struct Methods
    {
        void* slots[152];
        bool (*UsesHitboxes)(ClientEntity*);
    }* methods;
};

extern "C" bool HasSpecialCollision_1405F5580(ClientEntity*);
}

// @decomp va=0x1405dd820 symbol=GetCollisionMask_1405DD820 status=cleaned name=GetCollisionMask subsys=client_entities
extern "C" DECOMP_NOINLINE unsigned GetCollisionMask_1405DD820(ClientEntity* entity)
{
    if (!HasSpecialCollision_1405F5580(entity))
        return entity->methods->UsesHitboxes(entity) ? 0x0222400b : 0x0202400b;
    return 0x0200420b;
}

