#include "tier0/platform.h"

extern "C" bool HandleList_Contains_140B51F80(u8*, u8*);
extern "C" void UpdateWeaponList_140DC8600(u8*, u8*, u8*);

// @decomp va=0x140dc87a0 size=71 symbol=CPlayer_UpdateWeapons_140DC87A0 status=cleaned name=CPlayer::vfunc_321 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_UpdateWeapons_140DC87A0(u8* self, u8* arg)
{
    u8* mgr = self + 0x1688;
    if (HandleList_Contains_140B51F80(mgr, arg))
        UpdateWeaponList_140DC8600(self, mgr, arg);
}
