// @decomp-flags /fp:strict
#include "tier0/platform.h"

namespace
{
struct Player
{
    byte pad[0x2240];
    byte* data;
    byte gap[0x30bc - 0x2248];
    float lastTime;
};
struct Entity
{
    struct Methods
    {
        void* pad[0x550 / 8];
        Player* (*PlayerEntity)(Entity*);
    }* methods;
    byte pad[0x98 - 8];
    u8 flags;
    byte gap[0x1c34 - 0x99];
    float start;
    bool pad2;
    bool waiting;
};
struct Owner { byte pad[0x1c0]; Entity* entity; };
struct Globals { byte pad[16]; float time; };
extern "C" Globals* g_Globals_14171F448;
extern "C" u32 g_DelayOffset_142387278;
}

// The owner must have a live entity. Timed checks also require its player.
// @decomp va=0x14091e8a0 symbol=HasPlayerDelayElapsed_14091E8A0 status=cleaned name=HasPlayerDelayElapsed subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasPlayerDelayElapsed_14091E8A0(Owner* self)
{
    auto entity = self->entity;
    auto player = !entity ? nullptr : entity->methods->PlayerEntity(entity);
    entity = self->entity;
    if (entity->flags & 1)
    {
        if (entity->waiting)
        {
            float elapsed = g_Globals_14171F448->time - entity->start;
            float delay = *reinterpret_cast<float*>(g_DelayOffset_142387278 + player->data);
            if (delay > elapsed)
                return false;
        }
        return true;
    }
    float now = g_Globals_14171F448->time;
    return now - player->lastTime < 0.2f && now - entity->start > 0.5f;
}
