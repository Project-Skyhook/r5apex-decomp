// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "game/server/entity_parent_handle.h"

namespace
{
struct Physics
{
    struct Methods
    {
        void* reserved[0xb8 / 8];
        void (*Wake)(Physics*);
    }* methods;
};
struct Owner
{
    byte pad[0x3b8];
    Physics* physics;
};
struct Particle;
struct Entity
{
    byte pad[0x38];
    void (*think)(Entity*);
    byte pad40[0xb10 - 0x40];
    Particle* particle;
    byte padB18[0x10];
    ServerHandles::ParentHandle owner;
};
extern "C" void Particle_RemoveAndDelete_140F63C90(Particle*);
extern "C" void SetThinkTime_140B5CEC0(Entity*, float, const char*);
}

// @decomp va=0x140d8e5a0 symbol=ClearParticleAndWakeOwner_140D8E5A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearParticleAndWakeOwner_140D8E5A0(Entity* self)
{
    if (!self->particle)
        return;
    Particle_RemoveAndDelete_140F63C90(self->particle);
    self->particle = nullptr;
    self->think = nullptr;
    SetThinkTime_140B5CEC0(self, -1.0f, nullptr);
    const auto handle = self->owner;
    if (handle.IsValid())
    {
        auto* owner = reinterpret_cast<Owner*>(handle.GetAssigned());
        if (auto* physics = owner->physics)
            physics->methods->Wake(physics);
    }
}
