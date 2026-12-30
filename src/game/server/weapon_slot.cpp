#include <intrin.h>
#include "tier0/platform.h"

extern "C" void WeaponHelperA_140CFC820(u8* weapon, s32 team);
extern "C" void WeaponHelperB_141000CA0(u8* weapon, u8* owner, u8 flag);
extern "C" void WeaponHelperC_14101E1E0(u8* weapon);
#include <intrin.h>

// @decomp va=0x140cda440 symbol=Entity_AttachWeaponSlot_140CDA440 status=cleaned name=AttachWeaponSlot subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_AttachWeaponSlot_140CDA440(u8* self, u8* weapon, s32 slot)
{
    u32 h = (weapon != nullptr) ? *reinterpret_cast<u32*>(weapon + 8) : 0xFFFFFFFFu;
    u32* pSlot = reinterpret_cast<u32*>(self + 0x16b4) + slot;
    if (*pSlot != h)
    {
        u8* sub = self + 0x1688;
        u8** vtbl = *reinterpret_cast<u8***>(sub);
        auto notify = reinterpret_cast<void(*)(u8*, u32*)>(vtbl[0]);
        notify(sub, pSlot);
        *pSlot = h;
    }
    WeaponHelperA_140CFC820(weapon, *reinterpret_cast<s32*>(self + 0x594));
    u8* owner = reinterpret_cast<u8*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(self))));
    WeaponHelperB_141000CA0(weapon, owner, 1);
    WeaponHelperC_14101E1E0(weapon);
    self[0x171a] = owner[0x1719];
}
