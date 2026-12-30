// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "game/server/weapon_callback.h"
#include <intrin.h>

namespace
{
using WeaponCallback::Field;
using WeaponCallback::g_Globals_14D4EC368;

extern "C" byte* g_Head_14D4EE8A0;
extern "C" int g_Index_14172CCBC;

static FORCEINLINE bool IsLinked(byte* self)
{
    return Field<byte*>(self, 0x29e8) || Field<byte*>(self, 0x29f0) || g_Head_14D4EE8A0 == self;
}
}

// @decomp va=0x140fb84c0 size=330 symbol=StartSmartAmmo_140FB84C0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StartSmartAmmo_140FB84C0(byte* self)
{
    if (self[0x1338] != 1)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
        self[0x1338] = 1;
    }
    if (self[0x234c])
    {
        float now = g_Globals_14D4EC368->curtime;
        float& time = Field<float>(self, 0x144c);
        if (time != now)
        {
            using Changed = void (*)(byte*, void*);
            Field<Changed*>(self, 0x1340)[0](self + 0x1340, &time);
            time = now;
        }
    }
    if (!IsLinked(self))
    {
        if (g_Head_14D4EE8A0)
            Field<byte*>(g_Head_14D4EE8A0, 0x29f0) = self;
        Field<byte*>(self, 0x29e8) = g_Head_14D4EE8A0;
        g_Head_14D4EE8A0 = self;
    }
    WeaponCallback::Invoke(self, Field<void*>(self, 0x17a0), g_Index_14172CCBC);
}

namespace
{
extern "C" int g_StopIndex_14172CCD4;
extern "C" void CancelCharge_141004970(byte*);
extern "C" void ResetSmartAmmo_141018470(byte*, bool, bool);

static FORCEINLINE void Unlink(byte* self)
{
    if (!IsLinked(self))
        return;
    auto& next = Field<byte*>(self, 0x29e8);
    auto& prev = Field<byte*>(self, 0x29f0);
    if (next)
        Field<byte*>(next, 0x29f0) = prev;
    if (prev)
        Field<byte*>(prev, 0x29e8) = next;
    if (g_Head_14D4EE8A0 == self)
        g_Head_14D4EE8A0 = next;
    next = nullptr;
    prev = nullptr;
}
}

// @decomp va=0x140fb8610 size=384 symbol=StopSmartAmmo_140FB8610 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StopSmartAmmo_140FB8610(byte* self)
{
    if (Field<int>(self, 0x155c) > 0 && Field<int>(self, 0x1560) >= 1)
        CancelCharge_141004970(self);
    if (self[0x1338])
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
        self[0x1338] = 0;
    }
    if (!self[0x236c])
        ResetSmartAmmo_141018470(self, true, true);
    if (IsLinked(self))
        Unlink(self);
    WeaponCallback::Invoke(self, Field<void*>(self, 0x17a8), g_StopIndex_14172CCD4);
}
