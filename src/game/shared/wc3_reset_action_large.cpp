// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: ResetWeaponAction implementation.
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
namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}



extern "C" void Trigger_14100ABE0(byte*, int);
extern "C" bool Suppress_140FFD790(byte*);
extern "C" void Reset_141008170(byte*, bool);

// @decomp va=0x1410140a0 symbol=ResetWeaponAction_1410140A0 status=cleaned name=ResetWeaponAction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ResetWeaponAction_1410140A0(byte* self)
{
    Trigger_14100ABE0(self, 5);
    if (Suppress_140FFD790(self))
        return;
    if (byte* owner = Resolve(Field<u32>(self, 0x11f0)))
    {
        float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
        if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
            time = Field<float>(self, 0x1200);
        SetTime(owner, 0x15c0, time);
        if (Resolve(Field<u32>(owner, 0x15c4)) != self)
        {
            Changed(owner);
            Field<u32>(owner, 0x15c4) = Field<u32>(self, 8);
        }
    }
    if (unsigned(Field<int>(self, 0x2750) - 1) <= 4 && self[0x1a70])
    {
        SetTime(self, 0x11f4, EffectiveTime_1410038B0(self));
        if (self[0x1298])
        {
            using Notify = void(*)(byte*, byte*);
            Field<Notify*>(self, 0x1258)[0](self + 0x1258, self + 0x1298);
            self[0x1298] = 0;
        }
        Reset_141008170(self, true);
    }
}
