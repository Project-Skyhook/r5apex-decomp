// @decomp-flags /fp:precise
#include "game/server/entity_handle_cast.h"

namespace
{
struct WeaponOwner
{
    uint8_t pad_0000[0x3c4];
    uint32_t m_h3c4;  // 0x3c4
    uint8_t pad_03c8[0x6498];
    uint32_t m_h6860; // 0x6860
};

struct ServerWeapon
{
    uint8_t pad_0000[0x2520];
    uint8_t m_b2520; // 0x2520
    uint8_t pad_2521[0x465];
    uint8_t m_b2986; // 0x2986
};
}

extern "C"
{
    u8* FindParentAlive_140B618B0(u8* ent);
    bool Sub_141012580(void* self, void* b1, void* b2);
}

// @decomp va=0x141012c40 symbol=ServerWeapon_CheckOwner_141012C40 status=cleaned name=ServerWeapon_CheckOwner subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWeapon_CheckOwner_141012C40(ServerWeapon* self)
{
    if (!self->m_b2520)
        goto fallback;
    {
        WeaponOwner* owner = reinterpret_cast<WeaponOwner*>(FindParentAlive_140B618B0(reinterpret_cast<u8*>(self)));
        if (!owner)
            goto fallback;
        if (!ServerHandles::ResolveByIndex<void>(owner->m_h3c4))
            goto fallback;
        {
            const u32 raw = owner->m_h6860;
            u32 handle;
            _addcarry_u32(0, raw, 0, &handle);
            if (ServerHandles::ResolveByIndex<void>(handle))
                goto fallback;
        }
        if (!self->m_b2986)
            goto fallback;
        uint8_t buf1[0x80];
        uint8_t buf2[0x50];
        if (Sub_141012580(self, buf1, buf2))
            goto result;
        goto fallback;
    }
result:
    return true;
fallback:
    return false;
}
