// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: TryWeaponAction implementation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>
#include <cstring>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static DECOMP_NOINLINE float EffectiveTime_1410038B0(byte* self)
{
    byte* globals = g_WeaponGlobals_14D4EC368;
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        return Field<float>(self, 0x1200);
    return Field<float>(globals, 0x28);
}

static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}

extern "C" bool CanContinue_1410191B0(byte*, byte*, bool, bool, bool);
extern "C" float Zoom_140BEE700(byte*);
extern "C" void StartActivity_14101B220(byte*, int);
extern "C" float Duration_14100F5F0(byte*, int);
extern "C" void SetState_141007750(byte*, int);

// @decomp va=0x1410033c0 symbol=TryWeaponAction_1410033C0 status=cleaned name=TryWeaponAction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TryWeaponAction_1410033C0(byte* self, byte* player)
{
    if (!self[0x1961])
        return false;
    int state = Field<int>(self, 0x1234);
    if (state == 13)
        return false;
    if (state == 10 && !(Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(self, 0x11f8)))
        return false;
    if (Field<int>(self, 0x12ec) > 0)
        return false;
    if (!self[0x1296])
        return false;
    bool alternate;
    if (self[0x1531] && Field<int>(self, 0x2930) == 0)
        alternate = true;
    else
        alternate = false;
    if (CanContinue_1410191B0(self, player, false, alternate, false))
        return true;
    if (self[0x1297])
        return false;
    if (self[0x1c8c])
    {
        if (Zoom_140BEE700(player) > Field<float>(self, 0x1994))
            return true;
        int mask = Field<int>(self, 0x2930) == 1 ? 0x30000 : 1;
        if (Field<int>(player, 0x60dc) & mask)
            return true;
    }
    StartActivity_14101B220(self, Field<int>(self, 0x12f0) + 0x219);
    float duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
    float time = EffectiveTime_1410038B0(self);
    duration += time;
    SetTime(self, 0x11f8, duration);
    SetTime(self, 0x1230, Field<float>(self, 0x11f8));
    SetState_141007750(self, 13);
    return true;
}
