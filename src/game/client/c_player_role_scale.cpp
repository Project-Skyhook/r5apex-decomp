#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[0x5f0 / 8];
        bool (*UseAlternate)(Entity*);
    }* methods;
    byte pad[0x8c4 - 8];
    u32 flags;
    int reserved;
    float overrideValue;
};
struct Player
{
    byte pad[0x2240];
    byte* data;
};
struct Globals { byte pad[0x3c]; int mode; };
extern "C" Globals* g_Globals_14171F448;
extern "C" u32 g_RoleOffset_1423880E0;
}

// @decomp va=0x14085bb60 symbol=GetPlayerRoleScale_14085BB60 status=cleaned name=GetPlayerRoleScale subsys=client_entities
extern "C" DECOMP_NOINLINE float GetPlayerRoleScale_14085BB60(Entity* self, Player* player)
{
    bool alternate = self->methods->UseAlternate(self);
    if (u8(self->flags >> 13) & 1)
        return self->overrideValue;
    u32 role = *reinterpret_cast<u32*>(player->data + g_RoleOffset_1423880E0);
    const bool special = (role == 1 || role == 3);
    if (special)
    {
        if (alternate)
            return g_Globals_14171F448->mode != 3 ? 0.0f : 190.0f;
        return 180.0f;
    }
    return alternate ? 85.0f : 105.0f;
}
