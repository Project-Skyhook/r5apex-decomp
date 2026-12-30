#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[0x4b8 / 8];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad[0x124 - 8];
    u32 owner;
};
struct Slot
{
    Entity* entity;
    u32 serial;
    byte pad[20];
};
extern "C" Slot g_ClientEntList_141F33F58[];
extern "C" bool Hud_IsPlayerActive_14096D500(void*, Entity*);
}

// @decomp va=0x14096d5c0 symbol=Hud_CheckOwner_14096D5C0 status=cleaned name=Hud_CheckOwner subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool Hud_CheckOwner_14096D5C0(Entity* selfInput, Entity* playerInput)
{
    u64 selfBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(selfInput)));
    Entity* self = reinterpret_cast<Entity*>(selfBits);
    u64 playerBits;
    _addcarry_u64(0, reinterpret_cast<u64>(playerInput), 0, &playerBits);
    Entity* player = reinterpret_cast<Entity*>(playerBits);
    if (self->methods->IsPlayer(self))
        return Hud_IsPlayerActive_14096D500(player, self->methods->IsPlayer(self) ? self : nullptr);
    const u32 handle = self->owner;
    if (handle == 0xffffffffu)
        return false;
    if (g_ClientEntList_141F33F58[static_cast<u16>(handle)].serial != (handle >> 16))
        return false;
    Entity* owner = g_ClientEntList_141F33F58[static_cast<u16>(handle)].entity;
    _ReadBarrier();
    if (!owner || player == owner)
        return false;
    return Hud_IsPlayerActive_14096D500(player, owner);
}
