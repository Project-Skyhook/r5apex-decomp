// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: UpdateVolume implementation.
#include "tier0/platform.h"

struct Vector { float x, y, z; };
extern "C" void SetBounds_140B73330(byte*, const Vector&, const Vector&);

// @decomp va=0x140fb19f0 symbol=UpdateVolume_140FB19F0 status=cleaned name=UpdateVolume subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateVolume_140FB19F0(byte* self)
{
    int type = *reinterpret_cast<int*>(self + 0xb10);
    if (!type)
    {
        float radius = *reinterpret_cast<float*>(self + 0xb14);
        Vector mins = { -radius, -radius, -radius };
        Vector maxs = { radius, radius, radius };
        SetBounds_140B73330(self + 0x328, mins, maxs);
    }
    else if (type == 1)
    {
        SetBounds_140B73330(self + 0x328, *reinterpret_cast<Vector*>(self + 0xb18),
                            *reinterpret_cast<Vector*>(self + 0xb24));
    }
}
