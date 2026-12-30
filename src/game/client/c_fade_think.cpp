// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[0x3a0 / 8];
        void (*SetThink)(Entity*, float);
    }* methods;
    byte pad[16];
    struct Networkable
    {
        struct Methods
        {
            void* pad[2];
            void (*Release)(Networkable*);
        }* methods;
    } network;
    struct Thinkable
    {
        byte pad[0x33];
        u8 alpha;
        byte gap[0x431 - 0x34];
        u8 mode;
        byte pad2[0x722 - 0x432];
        u16 slot;
        byte pad3[0x12f8 - 0x724];
        float endTime;
    } think;
};
struct Globals { byte pad[16]; float time; };
struct RenderList
{
    struct Slot
    {
        u32 reserved : 5;
        u32 flags : 4;
        u32 padBits : 15;
        u32 alpha : 8;
        byte pad[12];
    };
    byte pad[0xa2c40];
    Slot slots[8192];
};
extern "C" Globals* g_Globals_14171F448;
extern "C" RenderList g_RenderList_16434FF20;
}

// @decomp va=0x1407392d0 symbol=UpdateFade_1407392D0 status=cleaned name=UpdateFade subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateFade_1407392D0(Entity::Thinkable* self)
{
    float end = self->endTime;
    if (end < 0.0f)
    {
        auto entity = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(self) - 0x20);
        entity->methods->SetThink(entity, -1.0f);
        return;
    }
    float now = g_Globals_14171F448->time;
    if (now >= end)
    {
        auto network = reinterpret_cast<Entity::Networkable*>(reinterpret_cast<byte*>(self) - 8);
        network->methods->Release(network);
        return;
    }
    float remaining = end - now;
    if (self->mode != 2)
    {
        const u16 slot = self->slot;
        self->mode = 2;
        g_RenderList_16434FF20.slots[slot].flags = 2;
    }
    u8 alpha = u8(int(remaining * 256.0f));
    if (self->alpha != alpha)
    {
        const u16 slot = self->slot;
        self->alpha = alpha;
        g_RenderList_16434FF20.slots[slot].alpha = alpha;
    }
    auto entity = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(self) - 0x20);
    entity->methods->SetThink(entity, -1293.0f);
}
