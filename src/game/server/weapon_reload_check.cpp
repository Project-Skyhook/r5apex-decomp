// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"

namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x28];
    float curtime28;
};

struct ServerPlayer
{
    void** vtbl;
    uint8_t pad_0008[0x491];
    uint8_t m_b499;            // 0x499
    uint8_t pad_049a[0x111a];
    float m_f15b4;             // 0x15b4
    float m_f15b8;             // 0x15b8
    uint8_t pad_15bc[0x240];
    int32_t m_i17fc;           // 0x17fc
};

struct ServerWeaponReload
{
    uint8_t pad_0000[0x11f0];
    uint32_t m_hOwner11f0;     // 0x11f0
    uint8_t pad_11f4[0x4];
    float m_f11f8;             // 0x11f8
    float m_f11fc;             // 0x11fc
    uint8_t pad_1200[0x24];
    int32_t m_clip1224;        // 0x1224
    uint8_t pad_1228[0xc];
    int32_t m_state1234;       // 0x1234
    uint8_t pad_1238[0x2];
    uint8_t m_b123a;           // 0x123a
    uint8_t pad_123b[0xfd];
    uint8_t m_b1338;           // 0x1338
    uint8_t pad_1339[0x1030];
    uint8_t m_b2369;           // 0x2369
    uint8_t m_b236a;           // 0x236a
    uint8_t m_b236b;           // 0x236b
    uint8_t pad_236c;
    uint8_t m_b236d;           // 0x236d
};

extern "C" ServerGlobals* g_pGlobals_14D4EC368;
extern "C" int Weapon_CheckOwner(ServerWeaponReload*);
extern "C" int CWeaponX_GetPrimaryAmmoCountUnchecked_w3f(ServerWeaponReload*, int);
extern "C" bool ServerWep_IsBusy_1013440(ServerWeaponReload*);
extern "C" float ServerGetZoom_140BEE700(ServerPlayer*);

static FORCEINLINE ServerPlayer* GetPlayer(u32 handle)
{
    if (!ServerHandles::IsAssigned(handle))
        return nullptr;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    if (slot.serial != handle >> 16)
        return nullptr;
    return reinterpret_cast<ServerPlayer*>(slot.entity);
}
}

// @decomp va=0x140fb94b0 size=362 symbol=ServerWeapon_CanReload_140FB94B0 status=cleaned name=sub_140fb94b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWeapon_CanReload_140FB94B0(ServerWeaponReload* self)
{
    if (!self->m_b1338)
        return false;

    __m128 maximum = _mm_max_ss(_mm_load_ss(&self->m_f11f8), _mm_set_ss(self->m_f11fc));
    __m128 now = _mm_set_ss(g_pGlobals_14D4EC368->curtime28);
    if (!(_mm_cvtss_f32(now) >= _mm_cvtss_f32(maximum)))
    {
        int32_t st = self->m_state1234;
        if (st == 9)
        {
            if (!self->m_b236b)
                return false;
        }
        else if (st != 1 && st != 3)
        {
            return false;
        }
    }
    if (self->m_b123a)
        return false;

    int32_t clip = self->m_clip1224;
    if (clip == 0)
        return false;
    int32_t ammoType = Weapon_CheckOwner(self);
    if (CWeaponX_GetPrimaryAmmoCountUnchecked_w3f(self, ammoType) + clip == 0)
        return false;

    ServerPlayer* owner = GetPlayer(self->m_hOwner11f0);
    if (!owner)
        return false;
    if (!reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x2e8 / 8])(owner))
        return false;
    if (owner->m_b499)
        return false;

    float cur = g_pGlobals_14D4EC368->curtime28;
    if (cur >= owner->m_f15b4 && owner->m_f15b8 >= cur)
        return false;

    int32_t st = owner->m_i17fc;
    if (st != 0 && static_cast<uint32_t>(st - 6) > 3)
        return false;

    if (self->m_b236d && !ServerWep_IsBusy_1013440(self))
        return false;

    if (ServerGetZoom_140BEE700(owner) < 1.0f)
    {
        if (!self->m_b236a)
            return false;
    }
    else if (!self->m_b2369)
        return false;
    return true;
}
