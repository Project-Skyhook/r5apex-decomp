// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: UpdateCharge implementation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>
#include <cstring>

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

extern "C" int UpdateAmmoRegen_14101D800(byte*);
extern "C" void FinishCharge_14100F060(byte*, bool, int);
extern "C" void NotifyCharge_140B53D70(byte*, byte*);
extern "C" void Consume_140B58F10(byte*, int);

static DECOMP_NOINLINE bool GraceWindow_140FEAB90(byte* self)
{
    float start = Field<float>(self, 0x153c);
    bool active = start > Field<float>(self, 0x1540) && start != 0.f;
    if (self[0x1ccc])
    {
        float duration = Field<float>(self, 0x1ca4);
        if ((Field<float>(g_WeaponGlobals_14D4EC368, 0x28) - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}

// @decomp va=0x141005120 symbol=UpdateCharge_141005120 status=cleaned name=UpdateCharge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateCharge_141005120(byte* self)
{
    if (UpdateAmmoRegen_14101D800(self) == -1 && Field<float>(self, 0x1548) > -1.f)
        SetTime(self, 0x1548, -1.f);
    float duration = Field<float>(self, 0x1ca4);
    if (duration == 0.f)
        return;
    if (Field<int>(self, 0x1234) == 4 && self[0x1ccc] && duration > 0.f &&
        Field<float>(self, 0x153c) > Field<float>(self, 0x1540) && Field<float>(self, 0x153c) > 0.f &&
        Field<float>(g_WeaponGlobals_14D4EC368, 0x28) - Field<float>(self, 0x153c) > duration)
    {
        SetTime(self, 0x1544, 1.f);
        FinishCharge_14100F060(self, true, 0);
        NotifyCharge_140B53D70(Resolve(Field<u32>(self, 0x11f0)), self);
    }
    int state = Field<int>(self, 0x1234);
    if ((unsigned(state - 5) <= 1 || GraceWindow_140FEAB90(self) || self[0x1551]) && Field<int>(self, 0x1b4c))
    {
        int ticks = int((Field<float>(g_WeaponGlobals_14D4EC368, 0x28) - Field<float>(self, 0x153c)) / (1.f / 60.f));
        int previous = Field<int>(self, 0x1558);
        if (ticks != previous)
        {
            int count = ticks - previous;
            Changed(self);
            Field<int>(self, 0x1558) = ticks;
            _ReadWriteBarrier();
            int cost = count * Field<int>(self, 0x1b4c);
            if (cost > 0)
                Consume_140B58F10(Resolve(Field<u32>(self, 0x11f0)), cost);
        }
    }
}
