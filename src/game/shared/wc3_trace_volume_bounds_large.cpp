// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: SetTraceVolumeBounds implementation.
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

struct Vector { float x, y, z; };
extern "C" void UpdateVolume_140FB19F0(byte*);
extern "C" void Error_1408DDB70(const char*, ...);

static FORCEINLINE void SetBound(byte* self, int offset, Vector value)
{
    Vector& bound = *reinterpret_cast<Vector*>(self + offset);
    if (value.x != bound.x || value.y != bound.y || value.z != bound.z)
    {
        MarkChanged(self);
        bound.x = value.x;
        bound.y = value.y;
        bound.z = value.z;
    }
}

// @decomp va=0x140fb20e0 symbol=SetTraceVolumeBounds_140FB20E0 status=cleaned name=SetTraceVolumeBounds subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetTraceVolumeBounds_140FB20E0(byte* self, const Vector& mins, const Vector& maxs)
{
    if (mins.x <= maxs.x && mins.y <= maxs.y && mins.z <= maxs.z)
    {
        int& type = *reinterpret_cast<int*>(self + 0xb10);
        if (type != 1)
        {
            MarkChanged(self);
            type = 1;
        }
        SetBound(self, 0xb18, mins);
        SetBound(self, 0xb24, maxs);
        UpdateVolume_140FB19F0(self);
    }
    else
        Error_1408DDB70("Min values cannot be greater than max values.");
}
