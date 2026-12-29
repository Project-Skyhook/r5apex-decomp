// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Plane { float x, y, z, d; };
struct State
{
    byte pad[0xf8];
    u8 flags;
    byte reserved[7];
    Plane* planes;
    byte rest[16];
    int count;
};
struct Device
{
    struct Methods
    {
        void* slots[10];
        int (*Limit)(Device*);
    }* methods;
};
extern "C" Device g_Device_141F03730;
extern "C" Plane g_ClipPlane_14198A140;
extern "C" u32 g_Dirty_141989D64, g_Flags_14D3FC740;
extern "C" void UpdatePlane_14040A960();

static FORCEINLINE void SetPlane(const Plane& plane)
{
    g_ClipPlane_14198A140.x = plane.x;
    g_ClipPlane_14198A140.y = plane.y;
    g_ClipPlane_14198A140.z = plane.z;
    g_ClipPlane_14198A140.d = -plane.d;
    UpdatePlane_14040A960();
    g_Dirty_141989D64 |= 4;
}
}

// @decomp va=0x1403d2ff0 symbol=ApplyClipPlanes_1403D2FF0 status=cleaned name=ApplyClipPlanes subsys=rendering
extern "C" DECOMP_NOINLINE void ApplyClipPlanes_1403D2FF0(State* state)
{
    int max = g_Device_141F03730.methods->Limit(&g_Device_141F03730);
    int count = state->flags & 1 ? state->count : 0;
    union { u32 bits; float value; } disabled;
    // The all-ones NaN marks unused clip planes.
    disabled.bits = ~0u;
    if (max >= count)
    {
        int i = 0;
        for (; i < count; ++i)
        {
            SetPlane(state->planes[i]);
            g_Flags_14D3FC740 |= 4;
        }
        for (; i < max; ++i)
        {
            g_Flags_14D3FC740 &= ~4u;
            SetPlane({disabled.value, disabled.value, disabled.value, disabled.value});
        }
    }
    else
    {
        for (int i = count - max; i < count; ++i)
        {
            SetPlane(state->planes[i]);
            g_Flags_14D3FC740 |= 4;
        }
    }
}
