// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Resets a weapon to its fallback/idle activity state when owner or ammo constraints prevent continuation.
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
extern "C" bool TryActivity_14101B220(byte*, int);
extern "C" float Duration_14100F5F0(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" void ResetActivity_1410078B0(byte*);
extern "C" int AmmoType_14101DA20(byte*);
extern "C" int AmmoCount_14101DD30(byte*, int);
extern "C" void Notify_141001430(byte*);
extern "C" void SetFinish_140E85E50(byte*, float);
extern "C" bool CheckPool_14101E070(byte*);
extern "C" bool CanAct_14101DFA0(byte*);
extern "C" bool StartActivity_1410087B0(byte*, bool, bool);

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

// @decomp va=0x141007ad0 symbol=Fallback_141007AD0 status=cleaned name=Fallback subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Fallback_141007AD0(byte* self, bool force)
{
    byte* owner = Resolve(Field<unsigned>(self, 0x11f0));
    if (!owner)
        return false;
    if (Field<int>(self, 0x1234) == 1 && !force)
        return true;
    if (owner[0x499])
        return false;
    SetTime(self, 0x1230, 0.f);
    ResetActivity_1410078B0(self);
    if (self[0x1961] && Field<float>(self, 0x1ca4) == 0.f && !(Field<float>(self, 0x1d58) > 0.f))
        SetFlag(self, 0x1294, 1);
    if (Field<int>(self, 0x1ac8) > 0 && !AmmoCount_14101DD30(self, AmmoType_14101DA20(self)) && Field<unsigned>(self, 0x1224) > 0)
        SetFlag(self, 0x129d, 0);
    SetValue<byte>(self, 0x1530, 1);
    SetValue<byte>(self, 0x1531, 0);
    SetFlag(self, 0x1297, 0);
    byte* flag = self + 0x12ac;
    if (*flag)
    {
        auto* field = reinterpret_cast<Change**>(flag - 0x54);
        (*field)[0](field, flag);
        *flag = 0;
    }
    SetValue<byte>(self, 0x1240, 0);
    self[0x29e4] = 0;
    SetValue(self, 0x123c, 0);
    if (force)
    {
        Notify_141001430(self);
        return true;
    }

    bool active = false;
    if (self[0x129c])
        active = TryActivity_14101B220(self, 0x1c4);
    byte* player = Resolve(Field<unsigned>(self, 0x11f0));
    using IsPlayer = bool (*)(byte*);
    if (!player || !Field<IsPlayer*>(player, 0)[0x2e8 / 8](player))
        player = nullptr;
    if (player && player[0x6d24] && unsigned(Field<int>(self, 0x2750)) - 1 > 4 && !self[0x1dbc])
    {
        active = TryActivity_14101B220(self, 0x1c2);
        if (!active)
            return true;
    }
    else if (!active)
    {
        if (!self[0x129b])
            active = TryActivity_14101B220(self, 0x1c3);
        if (!active)
            active = TryActivity_14101B220(self, 0x1c1);
    }
    float duration = 0.f;
    if (active)
        duration = Duration_14100F5F0(self, Field<int>(self, 0xfe0));
    SetFlag(self, 0x129b, 1);
    SetFlag(self, 0x129c, 0);
    SetFinish_140E85E50(self, duration + Field<float>(g_WeaponGlobals_14D4EC368, 0x28));
    SetState_141007750(self, 1);
    Notify_141001430(self);
    if (Field<int>(self, 0x1ac8) > 0 && !CheckPool_14101E070(self) && CanAct_14101DFA0(self) &&
        unsigned(Field<int>(self, 0x2750)) - 1 > 4)
        StartActivity_1410087B0(self, player && player[0x6d24], false);
    return true;
}


