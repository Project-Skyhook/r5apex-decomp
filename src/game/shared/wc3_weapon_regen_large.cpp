// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: ShouldRegenAmmo implementation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
extern "C" float WeaponDelay_14101BF40(byte*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

// @decomp va=0x14101ce40 symbol=ShouldRegenAmmo_14101CE40 status=cleaned name=ShouldRegenAmmo subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ShouldRegenAmmo_14101CE40(byte* self)
{
    if (Field<float>(self, 0x1b10) <= 0.f || Field<float>(self, 0x11f4) == 0.f)
        return false;

    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    int mode = Field<int>(self, 0x1814);
    if ((mode > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    float delay = mode == 0 ? Field<float>(self, 0x180c) : WeaponDelay_14101BF40(self);
    float next = Field<float>(self, 0x11f4) + delay;
    unsigned clip = Field<u32>(self, 0x1224);
    int size = Field<int>(self, 0x1ac8);
    if (!(self[0x1af7] && next > time))
    {
        if (clip >= unsigned(size <= 0 ? 0 : size))
            return false;
        if (!self[0x1b20])
        {
            if (next + Field<float>(self, 0x1b14) + Field<float>(self, 0x1dd4) >= time)
                return false;
            if (Field<int>(self, 0x1560))
                return false;
        }
    }
    if ((!clip && self[0x266c]) || self[0x123a] || Field<int>(self, 0x12ec))
        return false;
    return true;
}
