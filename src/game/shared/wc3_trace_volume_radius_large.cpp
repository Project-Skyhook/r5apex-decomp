// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: SetTraceVolumeRadius implementation.
#include "tier0/platform.h"
#include <intrin.h>

struct Globals
{
    byte pad[0x78];
    short* flags;
};

extern "C" Globals* g_Globals_14D4EC368;
static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

extern "C" void UpdateVolume_140FB19F0(byte*);

// @decomp va=0x140fb2060 symbol=SetTraceVolumeRadius_140FB2060 status=cleaned name=SetTraceVolumeRadius subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetTraceVolumeRadius_140FB2060(byte* self, float radius)
{
    int& type = *reinterpret_cast<int*>(self + 0xb10);
    if (type != 0)
    {
        MarkChanged(self);
        type = 0;
    }
    float& current = *reinterpret_cast<float*>(self + 0xb14);
    if (current != radius)
    {
        MarkChanged(self);
        current = radius;
    }
    UpdateVolume_140FB19F0(self);
}
