// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    u8 reserved[0x10];
    float m_flCurTime;
    u8 reserved14[0x64];
    u8* m_pEdicts;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" bool WeaponAsset_FindName_140FB35F0(u8*, const char*, s64*);
extern "C" void ApplyPlayerSettingsAsset_140DD6D40(u8*, u8*, s64);

static FORCEINLINE void MarkEdictChanged(u8* ent)
{
    s16 index = *reinterpret_cast<s16*>(ent + 0x58);
    if (index != -1)
        _InterlockedOr16(reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + 0x40) + index, 0x200);
}
}

// @decomp va=0x140dddcb0 size=273 symbol=Player_SetBleedoutState_140DDDcb0 status=cleaned name=sub_140dddcb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetBleedoutState_140DDDcb0(u8* self, u32 state)
{
    if (state <= 3)
    {
        MarkEdictChanged(self);
        *reinterpret_cast<u32*>(self + 0x6000) = state;

        s64 bit;
        // Prepare the output address before loading the player settings.
        u64 bitAddress;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(&bit), &bitAddress);
        s64* out = reinterpret_cast<s64*>(bitAddress);
        _ReadBarrier();
        if (WeaponAsset_FindName_140FB35F0(*reinterpret_cast<u8**>(self + 0x5df0), "bleedout", out))
        {
            s64 bits = *reinterpret_cast<s64*>(self + 0x5ef8);
            if (state == 0)
                bits &= ~(1LL << bit);
            else
                bits |= (1LL << bit);
            s32 oldHealth = *reinterpret_cast<s32*>(self + 0x48c);
            s32 oldMax = *reinterpret_cast<s32*>(self + 0x488);
            ApplyPlayerSettingsAsset_140DD6D40(self, *reinterpret_cast<u8**>(self + 0x5df0), bits);
            if (*reinterpret_cast<s32*>(self + 0x488) != oldMax)
            {
                (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(self) + 0x7a0))(
                    self, reinterpret_cast<s32*>(self + 0x488));
                *reinterpret_cast<s32*>(self + 0x488) = oldMax;
            }
            if (*reinterpret_cast<s32*>(self + 0x48c) != oldHealth)
            {
                (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(self) + 0x7b8))(
                    self, reinterpret_cast<s32*>(self + 0x48c));
                *reinterpret_cast<s32*>(self + 0x48c) = oldHealth;
            }
        }
    }
    else
        DevWarning_8ddb70("Invalid bleedout state: %d", state);
}
