// @decomp-ltcg
#include "game/client/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Weapon
{
    byte reserved[0x1300];
    u32 owner;
};
struct WeaponClone
{
    byte reserved[0x1338];
    Weapon* weapon;
};
using AsPlayer = void* (*)(u8*);
extern "C" int Mode_140672250(void*, int);
extern "C" bool Weapon_140A515E0(Weapon*, int, const char*);
extern "C" void Base_1405F3D50(void*, void*, void*, int, const char*, void*, void*);
}

static DECOMP_NOINLINE bool DispatchWeaponEvent_140A5C260(Weapon* weapon, void*, void* origin, void* angles, int event, const char* options)
{
    if (Weapon_140A515E0(weapon, event, options))
        return true;
    if (event == 120)
    {
        Base_1405F3D50(weapon, origin, angles, 120, options, nullptr, nullptr);
        return true;
    }
    return false;
}

// @decomp va=0x14062d400 symbol=DispatchWeaponCloneEvent_14062D400 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchWeaponCloneEvent_14062D400(
    WeaponClone* self, void* origin, void* angles, int event, const char* options, void* context, void* data)
{
    u32 handle;
    _addcarry_u32(0, self->weapon->owner, 0, &handle);
    u8* owner = ClientHandles::ResolveByIndex(handle);
    if (owner)
    {
        void* player = (*reinterpret_cast<AsPlayer**>(owner))[0x550 / 8](owner);
        if (player && Mode_140672250(player, 0) != 2)
            return;
    }
    if (!DispatchWeaponEvent_140A5C260(self->weapon, self, origin, angles, event, options))
        Base_1405F3D50(self, origin, angles, event, options, context, data);
}
