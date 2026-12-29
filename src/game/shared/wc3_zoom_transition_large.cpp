// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: SetZoomTransition implementation.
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




extern "C" float Zoom_140BEE700(byte*);
extern "C" float GetValue_14101EE10(byte*);

static FORCEINLINE void SetValue(byte* self, size_t offset, float value)
{
    if (Field<float>(self, offset) != value)
    {
        using Notify = void(*)(byte*, byte*);
        Field<Notify*>(self, 0x1258)[0](self + 0x1258, self + offset);
        Field<float>(self, offset) = value;
    }
}

// @decomp va=0x14101ec10 symbol=SetZoomTransition_14101EC10 status=cleaned name=SetZoomTransition subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetZoomTransition_14101EC10(byte* self, float target, float duration)
{
    using IsPlayer = bool(*)(byte*);
    byte* owner = Resolve(Field<u32>(self, 0x11f0));
    if (!owner || !Field<IsPlayer*>(owner, 0)[0x2e8 / 8](owner))
        owner = nullptr;
    float zoom = Zoom_140BEE700(owner);
    if (duration <= 0.f || zoom <= Field<float>(self, 0x1994))
    {
        SetValue(self, 0x1308, target);
        SetValue(self, 0x130c, target);
        SetValue(self, 0x1314, 0.f);
    }
    else
    {
        SetValue(self, 0x1308, GetValue_14101EE10(self));
        SetValue(self, 0x130c, target);
        SetValue(self, 0x1310, duration);
        SetValue(self, 0x1314, duration + Field<float>(g_WeaponGlobals_14D4EC368, 0x28));
    }
}
