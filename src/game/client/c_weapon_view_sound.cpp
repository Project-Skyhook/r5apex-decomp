// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct ClientEntInfo
{
    void* pEntity;
    int32_t serial;
    uint8_t pad_000c[0x14];
}; // size 0x20

struct ClientGlobals
{
    uint8_t pad_0000[0x28];
    float curtime28;
};

struct WeaponOwner
{
    void** vtbl;
    uint8_t pad_0008[0x728];
    uint8_t m_b730;            // 0x730
    uint8_t pad_0731[0x105f];
    float m_f1790;             // 0x1790
    float m_f1794;             // 0x1794
    uint8_t pad_1798[0x22fa];
    uint8_t m_b3a92;           // 0x3a92
};

struct Weapon
{
    uint8_t pad_0000[0x1300];
    uint32_t m_hOwner1300;
};

extern "C"
{
    extern ClientEntInfo g_ClientEntList_141F33F58[];
    extern ClientGlobals* g_pClientGlobals_14171F448;
    extern uint8_t g_EmptyStr_141324120;
    bool CheckPlayer_14066CE30(void* owner);
    void ClientWeapon_PlaySoundScoped_140A4D550(void* weapon, const char* snd);
}

static inline void* LookupOwner(uint32_t handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    ClientEntInfo* p = &g_ClientEntList_141F33F58[static_cast<uint16_t>(handle)];
    if (p->serial != static_cast<int32_t>(handle >> 16))
        return nullptr;
    return p->pEntity;
}
}

// @decomp va=0x140a4deb0 size=332 symbol=PlayWeaponViewSound_140A4DEB0 status=cleaned name=PlayWeaponViewSound subsys=weapons_and_combat
extern "C" void PlayWeaponViewSound_140A4DEB0(
    void* weapon, const char* fallback, const char* npcSnd, const char* p1Snd, const char* p3Snd)
{
    Weapon* self = static_cast<Weapon*>(weapon);
    WeaponOwner* owner = static_cast<WeaponOwner*>(LookupOwner(self->m_hOwner1300));
    if (!owner)
        return;
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(owner), 0, &address);
    owner = reinterpret_cast<WeaponOwner*>(address);

    if (!owner->m_b730)
    {
        float cur = g_pClientGlobals_14171F448->curtime28;
        if (cur >= owner->m_f1790 && owner->m_f1794 >= cur)
            return;
    }

    const char* empty = reinterpret_cast<const char*>(&g_EmptyStr_141324120);
    const char* s1 = empty;
    const char* s3 = empty;
    if (reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x598 / 8])(owner))
    {
        const auto active = npcSnd[0];
        s1 = !active ? p1Snd : npcSnd;
        s3 = !active ? p3Snd : npcSnd;
    }
    else if (reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x4b8 / 8])(owner))
    {
        s1 = p1Snd;
        s3 = p3Snd;
    }

    if (fallback[0] != '\0')
    {
        if (s1[0] == '\0')
            s1 = fallback;
        if (s3[0] == '\0')
            s3 = fallback;
    }

    if (reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x4b8 / 8])(owner) && owner->m_b3a92 && !CheckPlayer_14066CE30(owner))
    {
        if (!*s1)
            return;
        ClientWeapon_PlaySoundScoped_140A4D550(self, s1);
    }
    else if (*s3)
        ClientWeapon_PlaySoundScoped_140A4D550(self, s3);
}
