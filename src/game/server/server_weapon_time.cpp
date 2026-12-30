// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"

using namespace ServerHandles;
namespace
{
struct Weapon
{
    u8 reserved[0x11f0];
    u32 m_hOwner;
    u8 pad[0x180c - 0x11f4];
    float m_f180c;
};
extern "C" float InterpolateWeaponSetting_14101BE50(Weapon*);
}

// @decomp va=0x1410106b0 size=151 symbol=ServerWeapon_GetNextTime_1410106B0 status=cleaned name=sub_1410106b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ServerWeapon_GetNextTime_1410106B0(Weapon* self)
{
    u32 handle = self->m_hOwner;
    void* owner;
    if (handle == ~0u)
        owner = nullptr;
    else
    {
        const auto& slot = g_EntInfoList_14241F1A8[u16(handle)];
        owner = slot.serial == handle >> 16 ? slot.entity : nullptr;
    }
    float rate = InterpolateWeaponSetting_14101BE50(self);
    float dur = 0.0f;
    if (rate != 0.0f)
        dur = 1.0f / rate;
    float total = dur + self->m_f180c;
    if (owner && reinterpret_cast<bool (*)(void*)>((*reinterpret_cast<void***>(owner))[0x230 / 8])(owner))
    {
        if (total < 0.1f)
            return 0.1f;
    }
    return total;
}
