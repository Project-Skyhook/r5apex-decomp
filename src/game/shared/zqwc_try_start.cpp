// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Checks player eligibility and ammo stages before starting a weapon activity sequence.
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
extern "C" float Duration_14100F5F0(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16))) ? entry.entity : nullptr;
}

using Change = void (*)(void*, byte*);
static FORCEINLINE void SetFlag(byte* self, int offset, byte value)
{
    if (self[offset] != value)
    {
        auto* field = &Field<Change*>(self, 0x1258);
        (*field)[0](field, self + offset);
        self[offset] = value;
    }
}

template<class T>
static FORCEINLINE void SetValue(byte* self, int offset, T value)
{
    if (Field<T>(self, offset) != value)
    {
        Changed(self);
        Field<T>(self, offset) = value;
    }
}

extern "C" bool CanStart_14100ABE0(byte*, int);
extern "C" void Stage_141010E30(byte*, int);
extern "C" void Angles_140BE0A20(byte*, float*);
extern "C" byte* g_Threshold_1427D4658;
extern "C" int SelectActivity_14101ABA0(byte*, int);
extern "C" bool TrySequence_140FF8F00(byte*, int);
extern "C" void Animate_140BFB820(byte*, byte*, int, float, float, bool);
extern "C" float Rate_14101BE50(byte*);

static FORCEINLINE bool Try(byte* self, int action)
{
    int sequence = SelectActivity_14101ABA0(self, action);
    if (sequence != action && TrySequence_140FF8F00(self, sequence))
        return true;
    return TrySequence_140FF8F00(self, action);
}

static FORCEINLINE float CurrentTime(byte* self)
{
    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    return time;
}

// @decomp va=0x1410095e0 symbol=TryStart_1410095E0 status=cleaned name=TryStart subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TryStart_1410095E0(byte* self)
{
    byte* player = Resolve(Field<unsigned>(self, 0x11f0));
    using IsPlayer = bool (*)(byte*);
    if (!player || !Field<IsPlayer*>(player, 0)[0x2e8 / 8](player))
        player = nullptr;
    if (!CanStart_14100ABE0(self, 23))
        return false;
    if (Field<byte*>(self, 0x15a8)[0x278])
    {
        int stage = 0;
        int count = Field<int>(self, 0x155c);
        if (count)
        {
            int index = Field<int>(self, 0x1560);
            if (!index)
                stage = 1;
            else
                stage = 2 + (index >= count - 1);
        }
        Stage_141010E30(self, stage);
    }
    if (self[0x1961])
        SetFlag(self, 0x1294, 1);
    SetValue<byte>(self, 0x1531, 1);
    SetValue<byte>(self, 0x1530, 1);
    SetState_141007750(self, 14);
    float angles[3];
    Angles_140BE0A20(player, angles);
    if (!(Field<float>(g_Threshold_1427D4658, 0x68) > angles[0]) || !Try(self, 0x21f))
        Try(self, 0x21e);
    Animate_140BFB820(player, self, 0x30d, 0.f, 0.2f, true);
    SetValue<byte>(self, 0x1240, 2);
    SetTime(self, 0x11f4, CurrentTime(self));
    float duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
    float now = CurrentTime(self);
    float rate = Rate_14101BE50(self);
    float delay = rate != 0.f ? 1.f / rate : 0.f;
    SetTime(self, 0x11fc, delay + Field<float>(self, 0x180c) + now);
    SetTime(self, 0x11f8, duration + Field<float>(self, 0x11f4));
    SetTime(self, 0x1230, Field<float>(self, 0x11f8));
    return true;
}


