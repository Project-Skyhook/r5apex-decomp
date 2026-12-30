// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/server/weapon_callback.h"
#include "game/server/entity_handle_cast.h"

namespace WeaponShutdown
{
using namespace WeaponCallback;
extern "C" void EndCharge_14100F060(byte*, bool, bool);
extern "C" void EndAttack_14100B7C0(byte*);
extern "C" void SetInactive_140FB9D70(byte*, bool);
extern "C" void StopSmartAmmo_140FB8610(byte*);
extern "C" void OnWeaponNotReady_141001750(byte*);
extern "C" void ResetWeapon_140FFD3D0(byte*, int);
extern "C" void ResetWeaponSelection_14101C950(byte*);
extern "C" void BaseCleanup_140CF7B80(byte*);
extern "C" int g_ShutdownIndex_14172C944;

static DECOMP_NOINLINE bool GraceWindow_140FEAB90(byte* self)
{
    float start = Field<float>(self, 0x153c);
    bool active = start > Field<float>(self, 0x1540) && start != 0.f;
    if (self[0x1ccc])
    {
        float duration = Field<float>(self, 0x1ca4);
        if ((g_Globals_14D4EC368->curtime - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}

// @decomp va=0x140fffec0 size=341 symbol=ShutdownWeapon_140FFFEC0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ShutdownWeapon_140FFFEC0(byte* self)
{
    int state = Field<int>(self, 0x1234);
    if (state == 5 || state == 6 || GraceWindow_140FEAB90(self) || self[0x1551])
        EndCharge_14100F060(self, false, false);
    if (Field<int>(self, 0x1234) == 7 && Field<float>(self, 0x1568) > g_Globals_14D4EC368->curtime)
        EndAttack_14100B7C0(self);
    SetInactive_140FB9D70(self, true);
    if (self[0x1338])
        StopSmartAmmo_140FB8610(self);
    if (byte* owner = ServerHandles::ResolveEntity<byte>(Field<u32>(self, 0x11f0)))
    {
        using RemoveWeapon = void (*)(byte*, byte*);
        (*reinterpret_cast<RemoveWeapon**>(owner))[0xa08 / 8](owner, self);
    }
    OnWeaponNotReady_141001750(self);
    ResetWeapon_140FFD3D0(self, 0);
    Invoke(self, Field<void*>(self, 0x1678), g_ShutdownIndex_14172C944);
    if (Field<int>(self, 0x1244) != -1)
        ResetWeaponSelection_14101C950(self);
    BaseCleanup_140CF7B80(self);
}
}
