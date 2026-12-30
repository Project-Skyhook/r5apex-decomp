#include <intrin.h>
#include "game/shared/entity_handle.h"
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct C_WeaponOwner
{
    struct VTable
    {
        void* pad0[0x4B8 / 8];
        bool (*IsSpecial)(C_WeaponOwner*);
        void* pad1[(0x598 - 0x4C0) / 8];
        bool (*CheckFlag598)(C_WeaponOwner*);
    }* vtable;
    u8 pad_08[0x3A8A];
    u8 m_bFlag3A92; // +0x3A92
};

struct CEntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    u8 pad[0x14];
};

struct C_WeaponVisuals
{
    u8 pad_00[0x1300];
    u32 m_hOwner;       // +0x1300
    u8 pad_1304[0x30];
    int m_nState;       // +0x1334
    u8 pad_1338[0x33C];
    int m_nNoLayer3;    // +0x1674
    u8 pad_1678[0x22C];
    int m_nThreshold;   // +0x18A4
    u8 pad_18A8[0x798];
    u8 m_bSkipExtra;    // +0x2040
    u8 pad_2041[0x17];
    const char* m_pA[4]; // +0x2058
    const char* m_pB[4]; // +0x2078
    const char* m_pC[4]; // +0x2098
    const char* m_pD[4]; // +0x20B8
    const char* m_pAltC; // +0x20D8
    const char* m_pAltD; // +0x20E0
    const char* m_pModeA[3]; // +0x20E8
    const char* m_pModeB[3]; // +0x2100
    const char* m_pModeC[3]; // +0x2118
    const char* m_pModeD[3]; // +0x2130
    u8 pad_2148[0x08];
    const char* m_pStateLayers[15]; // +0x2150..+0x21C0
    int m_nHighThresh2;  // +0x21C8
    int m_nHighThresh1;  // +0x21CC
    int m_nHighThresh0;  // +0x21D0
    u8 pad_21D4[0x04];
    const char* m_pHigh2; // +0x21D8
    const char* m_pHigh1; // +0x21E0
    const char* m_pHigh0; // +0x21E8
    u8 pad_21F0[0x807];
    u8 m_bSkipModeA;      // +0x29F7
    u8 m_bSkipModeB;      // +0x29F8
};
} // namespace

extern "C" CEntInfo g_ClientEntityList_141F33F58[];
extern "C" const char g_EmptyString_141324120[];

extern "C" void PlayWeaponViewSound_140A4DEB0(void* self, const char* a, const char* b, const char* c, const char* d);
extern "C" bool CheckPlayer_14066CE30(void* owner);
extern "C" void ClientWeapon_PlaySoundScoped_140A4D550(void* self, const char* layer);

static FORCEINLINE C_WeaponOwner* LookupOwner(const u32& handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CEntInfo* info = &g_ClientEntityList_141F33F58[handle & 0xFFFF];
    if (info->m_SerialNumber != _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)))
        return nullptr;
    return reinterpret_cast<C_WeaponOwner*>(info->m_pEntity);
}

static FORCEINLINE bool IsOwnerFlag598(const u32* pHandle)
{
    u32 h = *pHandle;
    if (!EntityHandles::IsAssigned(h))
        return false;
    const CEntInfo* info = &g_ClientEntityList_141F33F58[(h == 0xFFFFFFFFu) ? 0xFFFF : (h & 0xFFFF)];
    if (info->m_SerialNumber == static_cast<int>(h >> 16))
    {
        C_WeaponOwner* entInput = reinterpret_cast<C_WeaponOwner*>(info->m_pEntity);
        u64 entBits;
        _addcarry_u64(0, reinterpret_cast<u64>(entInput), 0, &entBits);
        C_WeaponOwner* ent = reinterpret_cast<C_WeaponOwner*>(entBits);
        return ent && ent->vtable->CheckFlag598(ent);
    }
    return false;
}

// @decomp va=0x140a4e000 size=888 symbol=PlayClientWeaponSounds_140A4E000 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayClientWeaponSounds_140A4E000(C_WeaponVisuals* self, int mode)
{
    PlayWeaponViewSound_140A4DEB0(self, self->m_pA[0], self->m_pB[0], self->m_pC[0], self->m_pD[0]);
    PlayWeaponViewSound_140A4DEB0(self, self->m_pA[1], self->m_pB[1], self->m_pC[1], self->m_pD[1]);
    PlayWeaponViewSound_140A4DEB0(self, self->m_pA[2], self->m_pB[2], self->m_pC[2], self->m_pD[2]);
    if (!self->m_nNoLayer3)
        PlayWeaponViewSound_140A4DEB0(self, self->m_pA[3], self->m_pB[3], self->m_pC[3], self->m_pD[3]);

    C_WeaponOwner* owner = LookupOwner(self->m_hOwner);
    if (owner && owner->vtable->IsSpecial(owner) && owner->m_bFlag3A92 && !CheckPlayer_14066CE30(owner))
    {
        int state = self->m_nState;
        if (!IsOwnerFlag598(&self->m_hOwner))
        {
            const char* layer;
            switch (state)
            {
            case 0:  layer = self->m_pStateLayers[0];  break;
            case 1:  layer = self->m_pStateLayers[1];  break;
            case 2:  layer = self->m_pStateLayers[2];  break;
            case 3:  layer = self->m_pStateLayers[3];  break;
            case 4:  layer = self->m_pStateLayers[4];  break;
            case 5:  layer = self->m_pStateLayers[5];  break;
            case 6:  layer = self->m_pStateLayers[6];  break;
            case 7:  layer = self->m_pStateLayers[7];  break;
            case 8:  layer = self->m_pStateLayers[8];  break;
            case 9:  layer = self->m_pStateLayers[9];  break;
            case 10: layer = self->m_pStateLayers[10]; break;
            case 11: layer = self->m_pStateLayers[11]; break;
            case 12: layer = self->m_pStateLayers[12]; break;
            case 13: layer = self->m_pStateLayers[13]; break;
            case 14: layer = self->m_pStateLayers[14]; break;
            default:
                if (state <= self->m_nHighThresh0)
                    layer = self->m_pHigh0;
                else if (state <= self->m_nHighThresh1)
                    layer = self->m_pHigh1;
                else if (state <= self->m_nHighThresh2)
                    layer = self->m_pHigh2;
                else
                    goto skip_layer;
                break;
            }
            if (*layer != '\0')
                ClientWeapon_PlaySoundScoped_140A4D550(self, layer);
        skip_layer:;
        }
    }

    if (self->m_bSkipExtra)
        return;

    if (*self->m_pAltC != '\0' && self->m_nState < self->m_nThreshold)
    {
        PlayWeaponViewSound_140A4DEB0(self, "", "", self->m_pAltC, self->m_pAltD);
        return;
    }

    if (self->m_bSkipModeA || self->m_bSkipModeB)
        return;

    switch (mode)
    {
    case 1:
        PlayWeaponViewSound_140A4DEB0(self, self->m_pModeA[0], self->m_pModeB[0], self->m_pModeC[0], self->m_pModeD[0]);
        break;
    case 2:
        PlayWeaponViewSound_140A4DEB0(self, self->m_pModeA[1], self->m_pModeB[1], self->m_pModeC[1], self->m_pModeD[1]);
        break;
    case 3:
        PlayWeaponViewSound_140A4DEB0(self, self->m_pModeA[2], self->m_pModeB[2], self->m_pModeC[2], self->m_pModeD[2]);
        break;
    default:
        break;
    }
}
