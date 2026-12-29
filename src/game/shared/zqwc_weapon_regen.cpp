// Shared weapons: checks whether weapon ammo should regenerate.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14171F448;
extern "C" float WeaponDelay_140A58FB0(byte*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

// @decomp va=0x140a59ac0 symbol=ShouldRegenAmmo_140A59AC0 status=cleaned name=ShouldRegenAmmo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ShouldRegenAmmo_140A59AC0(byte* self)
{
    if (Field<float>(self, 0x1ba0) <= 0.f || Field<float>(self, 0x1304) == 0.f)
        return false;

    float time = Field<float>(g_WeaponGlobals_14171F448, 0x28);
    int mode = Field<int>(self, 0x18a4);
    if ((mode > 0 || (!Field<int>(self, 0x27e0) && !self[0x19f1])) && Field<int>(self, 0x2a4c) > 0)
        time = Field<float>(self, 0x1310);
    float delay = mode == 0 ? Field<float>(self, 0x189c) : WeaponDelay_140A58FB0(self);
    float next = Field<float>(self, 0x1304) + delay;
    unsigned clip = Field<u32>(self, 0x1334);
    int size = Field<int>(self, 0x1b58);
    if (!(self[0x1b87] && next > time))
    {
        if (clip >= unsigned(size <= 0 ? 0 : size))
            return false;
        if (!self[0x1bb0])
        {
            if (next + Field<float>(self, 0x1ba4) + Field<float>(self, 0x1e64) >= time)
                return false;
            if (Field<int>(self, 0x1670))
                return false;
        }
    }
    if ((!clip && self[0x26fc]) || self[0x134a] || Field<int>(self, 0x13fc))
        return false;
    return true;
}
