#include "game/client/weapon_viewmodel.h"
// @decomp-ltcg
#include "game/client/entity_handle_lookup.h"

extern "C" bool ClientWeapon_CanUseLocalOwner_140A386C0(u8*);
extern "C" void* CPlayer_GetViewModelByName_140678300(u8*, u8*);
extern "C" void* CBaseAnimating_GetModelPtr(void*);

// @decomp va=0x140a39320 size=157 symbol=ClientWeapon_GetOwnerViewModel_140A39320 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClientWeapon_GetOwnerViewModel_140A39320(u8* weapon)
{
    u32 handle = *reinterpret_cast<u32*>(weapon + 0x1300);
    u8* owner = ClientHandles::ResolveByIndex(handle);
    if (!owner)
        goto noModel;
    {
        using ToPlayer = u8* (*)(u8*);
        u8* player = reinterpret_cast<ToPlayer>((*reinterpret_cast<void***>(owner))[0x550 / 8])(owner);
        if (!player)
            goto noModel;
        if (!player[0x3a92] && !ClientWeapon_CanUseLocalOwner_140A386C0(weapon))
            goto noModel;
        void* model = CPlayer_GetViewModelByName_140678300(player, weapon);
        if (!model)
            goto noModel;
        if (!CBaseAnimating_GetModelPtr(model))
            model = nullptr;
        return model;
    }
noModel:
    return nullptr;
}
