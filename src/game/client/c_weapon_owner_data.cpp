#include "game/client/entity_root_parent.h"

namespace
{
struct Weapon
{
    byte pad[0x1300];
    u32 owner;
    byte gap[0x27e0 - 0x1304];
    u32 state;
};

extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void* GetOwnerData_1407D0740(void*);
extern "C" void* GetOwnerData_1407D07A0(void*);
}

// @decomp va=0x140a5b0d0 symbol=GetWeaponOwnerData_140A5B0D0 status=cleaned name=GetWeaponOwnerData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* GetWeaponOwnerData_140A5B0D0(Weapon* weapon)
{
    auto* self = reinterpret_cast<Weapon*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(weapon))));
    u32 h = self->owner;
    u8* owner = nullptr;
    if (h != 0xffffffffu)
    {
        u32 index = static_cast<u16>(h);
        if (g_entList_141f33f58[index].serial == (h >> 16))
            owner = g_entList_141f33f58[index].ent;
    }
    if (owner)
    {
        if (self->state - 1u > 4)
            return GetOwnerData_1407D0740(owner + 0x16b0);
        return GetOwnerData_1407D07A0(owner + 0x16b0);
    }
    ScriptError_1408DDB70("Weapon doesn't have an owner.");
    return nullptr;
}
