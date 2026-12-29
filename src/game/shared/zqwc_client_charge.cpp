// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Client weapon charge update.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14171F448;
#include <intrin.h>
#include <cstring>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[20]; };
}
extern "C" EntityEntry g_Entries_141F33F58[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" int UpdateAmmoRegen_140A5A520(byte*);
extern "C" void FinishCharge_140A4C4F0(byte*, bool, int);
extern "C" void NotifyCharge_1407CFFD0(byte*, byte*);

static DECOMP_NOINLINE bool GraceWindow_140A25F50(byte* self)
{
    float start = Field<float>(self, 0x164c);
    bool active = start > Field<float>(self, 0x1650) && start != 0.f;
    if (self[0x1d5c])
    {
        float duration = Field<float>(self, 0x1d34);
        if ((Field<float>(g_WeaponGlobals_14171F448, 0x28) - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}

// @decomp va=0x140a41620 symbol=UpdateCharge_140A41620 status=matched name=sub_140a41620 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateCharge_140A41620(byte* self)
{
    if (UpdateAmmoRegen_140A5A520(self) == -1 && Field<float>(self, 0x1658) > -1.f)
        Field<float>(self, 0x1658) = -1.f;
    float duration = Field<float>(self, 0x1d34);
    if (duration == 0.f)
        return;
    if (Field<int>(self, 0x1344) == 4 && self[0x1d5c] && duration > 0.f &&
        Field<float>(self, 0x164c) > Field<float>(self, 0x1650) && Field<float>(self, 0x164c) > 0.f &&
        Field<float>(g_WeaponGlobals_14171F448, 0x28) - Field<float>(self, 0x164c) > duration)
    {
        Field<float>(self, 0x1654) = 1.f;
        FinishCharge_140A4C4F0(self, true, 0);
        NotifyCharge_1407CFFD0(Resolve(Field<u32>(self, 0x1300)), self);
    }
    int state = Field<int>(self, 0x1344);
    if (((state == 5 || state == 6) || GraceWindow_140A25F50(self) || self[0x1661]) && Field<int>(self, 0x1bdc))
    {
        int ticks = int((Field<float>(g_WeaponGlobals_14171F448, 0x28) - Field<float>(self, 0x164c)) / (1.f / 60.f));
        int previous = Field<int>(self, 0x1668);
        if (ticks != previous)
        {
            int count = ticks - previous;
            Field<int>(self, 0x1668) = ticks;
            int cost = count * Field<int>(self, 0x1bdc);
            if (cost > 0)
            {
                byte* owner = Resolve(Field<u32>(self, 0x1300));
                int remaining = Field<int>(owner, 0x1690) - cost;
                Field<int>(owner, 0x1690) = remaining >= 0 ? remaining : 0;
                Field<float>(owner, 0x16a8) = Field<float>(g_WeaponGlobals_14171F448, 0x28);
            }
        }
    }
}
