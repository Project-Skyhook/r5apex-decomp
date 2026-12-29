// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

#include <intrin.h>
#include <float.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" byte* g_WeaponGlobals_14D4EC368;
static FORCEINLINE byte* CheckedSlot(const unsigned& handle)
{
    const auto& slot = g_Entries_14241F1A8[int(handle & 65535)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

extern "C" float Progress_141013470(byte*);
extern "C" void Finish_14102FBB0(byte*, byte*);
extern "C" void Respond_14102FA40(byte*, byte*, float);

static FORCEINLINE bool CanAim(byte* self, byte* weapon, float remaining)
{
    if (!(Field<float>(g_WeaponGlobals_14D4EC368, 0x28) >= Field<float>(weapon, 0x11f8)) ||
        !(remaining > 0.5f) || Field<int>(self, 0x5a6c) > 3 ||
        Field<float>(g_WeaponGlobals_14D4EC368, 0x10) - Field<float>(self, 0x6aa0) < 0.3f ||
        Field<int>(self, 0x48c) <= 0)
        return false;
    if (Field<int>(self, 0x6ab0) != 2)
    {
        int* state = Field<int*>(self, 0x5980);
        if (state && *state >= 46 && *state <= 48)
            return false;
    }
    return true;
}

// @decomp va=0x141030160 symbol=Aim_141030160 status=cleaned name=Aim subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Aim_141030160(byte* self, bool alternate)
{
    if (!Resolve(Field<unsigned>(self, 0x6ab4)))
        return;
    byte* weapon = CheckedSlot(Field<unsigned>(self, 0x6ab4));
    if (!weapon)
        return;
    self[0x6a94] = false;
    float duration = Field<float>(weapon, 0x1ca4);
    float elapsed;
    if (!(duration > 0.f))
        elapsed = 0.f;
    else
        elapsed = Progress_141013470(weapon) * duration;
    float remaining = FLT_MAX;
    if (duration > 0.f)
        remaining = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(duration - elapsed), _mm_set_ss(0.0f)));
    float started = Field<float>(self, 0x6aa4);
    if (started > 0.f)
    {
        if (self[0xdc0] || Field<float>(g_WeaponGlobals_14D4EC368, 0x10) - started > Field<float>(self, 0x6aa8) ||
            remaining < 0.1f)
            Finish_14102FBB0(self, weapon);
        return;
    }
    self[0x6a94] = CanAim(self, weapon, remaining);
    if (!self[0x6a94])
    {
        Field<float>(self, 0x6a98) = 0.f;
        return;
    }
    byte* target = Field<byte*(**)(byte*)>(self, 0)[0x3f8 / 8](self);
    if (target && Field<bool(**)(byte*)>(target, 0)[0x2f0 / 8](target))
    {
        float health = float(Field<int>(target, 0x48c));
        if (health > 0.f && float(Field<int>(self, 0x48c)) / health > 3.f)
            return;
    }
    if (Field<float>(self, 0x6a98) > Field<float>(self, 0x6a9c) ||
        (alternate && (Field<int>(self, 0x5a34) & 0xc00000)))
        Respond_14102FA40(self, weapon, Field<float>(weapon, 0x22bc));
}
