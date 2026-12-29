#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DisableAmbientThink, C_ClientRagdoll::vfunc_123 (StopRagdollThink).
// ---------------------------------------------------------------------------

namespace
{
template <class Entity>
struct ThinkMethods
{
    void* slots[116];
    void (*SetNextThink)(Entity*, float);
};

struct AmbientEntity
{
    ThinkMethods<AmbientEntity>* methods;
    byte reserved[0xa04 - 8];
    bool thinkEnabled;
};

struct ClientRagdoll
{
    ThinkMethods<ClientRagdoll>* methods;
    byte reserved[0x1321 - 8];
    bool fading;
};

constexpr float kThinkNever = -1293.0f;
}

// @decomp va=0x1405e2c90 symbol=DisableAmbientThink_1405E2C90 status=cleaned name=DisableAmbientThink subsys=client_entities
extern "C" DECOMP_NOINLINE void DisableAmbientThink_1405E2C90(AmbientEntity* entity, bool enabled)
{
    auto* methods = entity->methods;
    entity->thinkEnabled = enabled;
    methods->SetNextThink(entity, kThinkNever);
}

// @decomp va=0x1405eb0d0 symbol=StopRagdollThink_1405EB0D0 status=cleaned name=C_ClientRagdoll::vfunc_123 subsys=client_entities
extern "C" DECOMP_NOINLINE void StopRagdollThink_1405EB0D0(ClientRagdoll* entity)
{
    auto* methods = entity->methods;
    entity->fading = true;
    methods->SetNextThink(entity, kThinkNever);
}

