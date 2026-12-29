// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>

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
struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetState_141007750(byte*, int);

static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" bool g_TimeOverride_169582EEC;
extern "C" float g_Override_169582EE8;
extern "C" float g_WeaponTime_14D4ED1E8;
extern "C" void Charge_14100B460(byte*);
extern "C" float Interval_1410106B0(byte*);
extern "C" bool CanSpend_140B58FA0(byte*, int);
extern "C" void Spend_140B58F10(byte*, int);
extern "C" void Burst_141010E30(byte*, int);
extern "C" void Dispatch_141020060(byte*, int, byte*, byte*, byte*);
extern "C" void FireRound_141015250(byte*, byte*, byte*, float, float, int, bool);

// @decomp va=0x14101fdc0 symbol=AIFire_14101FDC0 status=cleaned name=AIFire subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AIFire_14101FDC0(byte* self, byte* origin, byte* direction, byte* context)
{
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    if (Field<int>(self, 0x1ac8) > 0 && Field<unsigned>(self, 0x1224) <= 0)
        return;
    if (Field<float>(self, 0x1d58) > 0.f)
    {
        Charge_14100B460(self);
        return;
    }
    float interval = Interval_1410106B0(self);
    if (Field<int>(self, 0x1580) > 0)
    {
        if (!CanSpend_140B58FA0(owner, Field<int>(self, 0x1580)))
            return;
        Spend_140B58F10(owner, Field<int>(self, 0x1580));
    }
    int mode = 0;
    int count = Field<int>(self, 0x155c);
    if (count)
    {
        int index = Field<int>(self, 0x1560);
        mode = !index ? 1 : (index >= count - 1 ? 3 : 2);
    }
    Burst_141010E30(self, mode);
    byte* weapon = Field<byte*>(self, 0x15a8);
    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !Field<byte>(self, 0x1961))) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    SetTime(self, 0x11f4, time);
    float now;
    if (g_TimeOverride_169582EEC)
        now = g_Override_169582EE8;
    else if ((now = g_WeaponTime_14D4ED1E8) == 0.f)
        now = Field<float>(g_WeaponGlobals_14D4EC368, 0x10);
    Field<float>(self, 0x296c) = now;
    if (now - Field<float>(self, 0x2970) > _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.03f), _mm_set_ss(interval))))
        Field<float>(self, 0x296c) = now + 0.03f;
    Field<float>(self, 0x2970) = now + interval;
    SetState_141007750(self, 9);
    if (Field<byte*>(self, 0x16a8))
        Dispatch_141020060(self, 6, origin, direction, context);
    else if (Field<byte*>(self, 0x1698))
        Dispatch_141020060(self, 4, origin, direction, context);
    else if (Field<int>(weapon, 0x290) == 2)
        FireRound_141015250(self, origin, direction, 1.f, Field<float>(self, 0x1abc), Field<int>(self, 0x19a8), !self[0x1fa4]);
}
