// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "game/server/weapon_callback.h"
#include "game/server/entity_slot_handle.h"

namespace
{
using WeaponCallback::Field;
using WeaponCallback::g_Globals_14D4EC368;

extern "C" bool IsSelected_140B52D20(byte*, byte*);
extern "C" int g_Index_14172C95C;
}

// @decomp va=0x141001430 size=277 symbol=OnWeaponReady_141001430 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void OnWeaponReady_141001430(byte* self)
{
    if (self[0x1585])
        return;
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
    self[0x1585] = 1;

    byte* owner = Field<ServerHandles::SlotHandle>(self, 0x11f0).Resolve<false>();
    using IsPlayer = bool (*)(byte*);
    if (owner && (*reinterpret_cast<IsPlayer**>(owner))[0x2e8 / 8](owner) &&
        !IsSelected_140B52D20(owner + 0x1688, self))
        return;
    WeaponCallback::Invoke(self, Field<void*>(self, 0x1680), g_Index_14172C95C);
}

namespace
{
using namespace WeaponCallback;
extern "C" int g_EndIndex_14172C974;
extern "C" void* g_EndCallback_1417261F8;
extern "C" void UpdateReadyState_1410105E0(byte*);
extern "C" bool IsActive_140FFD790(byte*);
extern "C" void UpdateEffect_141010BA0(byte*, const char*, bool);
}

// @decomp va=0x141001750 size=396 symbol=OnWeaponNotReady_141001750 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void OnWeaponNotReady_141001750(byte* self)
{
    if (!self[0x1585])
        return;
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
    self[0x1585] = 0;
    UpdateReadyState_1410105E0(self);
    if (self[0x2965])
    {
        const char* name = Field<const char*>(self, 0x2688);
        if (*name)
            UpdateEffect_141010BA0(self, name, !IsActive_140FFD790(self));
        self[0x2965] = 0;
    }
    if (void* callback = g_EndCallback_1417261F8)
    {
        void* handle = ScriptHandle_140B5EB70(self);
        Variant arg;
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, &arg, 1, nullptr, nullptr);
    }
    if (Field<void*>(self, 0x1688) && Field<ServerHandles::SlotHandle>(self, 0x11f0).Resolve<false>())
        Invoke(self, Field<void*>(self, 0x1688), g_EndIndex_14172C974);
}
