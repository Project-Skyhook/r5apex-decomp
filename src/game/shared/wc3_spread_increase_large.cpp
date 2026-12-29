// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: IncreaseWeaponSpread implementation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>
#include <cstring>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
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
namespace
{
struct State
{
    virtual void Changed(float*) = 0;
};
}
extern "C" float Zoom_140BEE700(byte*);
extern "C" bool IsDisabled_1410189A0(byte*);

static FORCEINLINE void Assign(byte* self, size_t offset, float value)
{
    float& previous = Field<float>(self, offset);
    if (previous != value)
    {
        Field<State>(self, 0x1258).Changed(&previous);
        previous = value;
    }
}

static FORCEINLINE void Increase(byte* self, byte* player, size_t offset)
{
    float delta, maximum;
    if (!Resolve(Field<u32>(player, 0x3c4)))
    {
        delta = Field<float>(self, 0x1f78 + offset);
        maximum = Field<float>(self, 0x1f90 + offset);
    }
    else if (Field<int>(player, 0x65f0) == 2)
    {
        delta = Field<float>(self, 0x1f70 + offset);
        maximum = Field<float>(self, 0x1f88 + offset);
    }
    else
    {
        delta = Field<float>(self, 0x1f68 + offset);
        maximum = Field<float>(self, 0x1f80 + offset);
    }
    float next = Field<float>(self, 0x1270 + offset) + delta;
    Assign(self, 0x1270 + offset, _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(maximum), _mm_set_ss(next))));
}

// @decomp va=0x141009030 symbol=IncreaseWeaponSpread_141009030 status=cleaned name=IncreaseWeaponSpread subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void IncreaseWeaponSpread_141009030(byte* self, byte* player)
{
    if (IsDisabled_1410189A0(self))
        return;
    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    Assign(self, 0x1278, time);
    if (Zoom_140BEE700(player) < 0.5f)
        Increase(self, player, 0);
    Increase(self, player, 4);
}
