#include "tier0/platform.h"

// @decomp-flags /fp:strict

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[0x2e8 / 8];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte base[0x234 - 8];
    u8 flags;
    byte gap[0x5cd4 - 0x235];
    float start;
    bool pad2;
    bool waiting;
};
struct Player
{
    byte base[0x5f08];
    byte* data;
    byte gap[0x6214 - 0x5f10];
    float lastTime;
};
struct Owner { byte pad[0x1c0]; Entity* entity; };
struct Globals { byte pad[16]; float time; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" u32 g_DelayOffset_142387278;
}

// Timed checks require an active player entity.
// @decomp va=0x140f7bf00 size=190 symbol=HasPlayerDelayElapsed_140F7BF00 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE bool HasPlayerDelayElapsed_140F7BF00(Owner* self)
{
    Entity* entity = self->entity;
    Player* player = entity && entity->methods->IsPlayer(entity) ? reinterpret_cast<Player*>(entity) : nullptr;
    entity = self->entity;
    if (entity->flags & 1)
    {
        if (entity->waiting)
        {
            float elapsed = g_Globals_14D4EC368->time - entity->start;
            float delay = *reinterpret_cast<float*>(g_DelayOffset_142387278 + player->data);
            if (delay > elapsed)
                return false;
        }
        return true;
    }
    float now = g_Globals_14D4EC368->time;
    return now - player->lastTime < 0.2f && now - entity->start > 0.5f;
}
