// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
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

extern "C" float Duration_14101BF40(byte*);
extern "C" void SetEnd_140FEA8A0(byte*, float);
extern "C" int Mode_14101DA20(byte*);
extern "C" int CanReset_14101DD30(byte*, int);
extern "C" void Reset_14100DE00(byte*);
extern "C" void Clear_14101C950(byte*);
extern "C" bool Fire_141009AB0(byte*);

static DECOMP_NOINLINE float WeaponTime_1410038B0(byte* self)
{
    byte* globals = g_WeaponGlobals_14D4EC368;
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) &&
        Field<int>(self, 0x29bc) > 0)
        return Field<float>(self, 0x1200);
    return Field<float>(globals, 0x28);
}

template<class T>
static FORCEINLINE void ResetField(byte* self, size_t offset)
{
    if (Field<T>(self, offset))
    {
        Field<void(**)(byte*,byte*)>(self, 0x1258)[0](self + 0x1258, self + offset);
        Field<T>(self, offset) = 0;
    }
}

// @decomp va=0x141013dc0 symbol=ActivityReset_141013DC0 status=cleaned name=ActivityReset subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ActivityReset_141013DC0(byte* self)
{
    switch (Field<int>(self, 0x1234))
    {
    case 1: case 3: case 5: case 9: case 10: case 12: case 13: case 14: case 19: case 20: case 21:
        break;
    default:
        return;
    }
    if (Field<byte>(self, 0x129e))
        return;
    float now = WeaponTime_1410038B0(self);
    SetTime(self, 0x11f8, now);
    float remaining = Duration_14101BF40(self) + Field<float>(self, 0x11f4) - now;
    SetEnd_140FEA8A0(self, (remaining > 0.f ? remaining : 0.f) + now);
    if (Field<byte>(self, 0x1cce) && Field<int>(self, 0x1234) == 20)
    {
        SetTime(self, 0x154c, 0.f);
        ResetField<int>(self, 0x12f4);
        SetTime(self, 0x1544, 0.f);
        if (Field<int>(self, 0x1ac8) > 0 && !Field<int>(self, 0x1224)
            && CanReset_14101DD30(self, Mode_14101DA20(self)))
            Reset_14100DE00(self);
    }
    if (Field<int>(self, 0x1234) == 13)
    {
        ResetField<byte>(self, 0x1296);
        ResetField<int>(self, 0x12f0);
    }
    if (Field<int>(self, 0x1244) != -1)
    {
        float end = Field<float>(self, 0x1250);
        Clear_14101C950(self);
        if (end > Field<float>(g_WeaponGlobals_14D4EC368, 0x28))
            SetTime(self, 0x1230, end);
    }
    if (Field<byte>(self, 0x1c88) && !Field<int>(self, 0x12ec) && Field<byte>(self, 0x12a2))
    {
        if (Field<float>(self, 0x131c) >= WeaponTime_1410038B0(self))
            Fire_141009AB0(self);
        _ReadWriteBarrier();
        ResetField<byte>(self, 0x12a2);
    }
}
