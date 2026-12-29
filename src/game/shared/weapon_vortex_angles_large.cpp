// Source Engine: Computes orientation angles for a client vortex sphere entity.
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Slot
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" Slot g_Entities_141F33F58[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle != ~0u)
    {
        auto& slot = g_Entities_141F33F58[handle & 0xFFFF];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

extern "C" const float* GetAngles_1409FDC10(byte*);
}

// @decomp va=0x1409fd980 symbol=Vortex_GetAngles_1409FD980 status=cleaned name=Vortex_GetAngles subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float* Vortex_GetAngles_1409FD980(byte* self, float* angles)
{
    byte* owner = Resolve(*reinterpret_cast<unsigned*>(self + 0x43C));
    byte* parent = Resolve(*reinterpret_cast<unsigned*>(self + 0x118));
    if (owner && parent)
    {
        using Query = void (*)(byte*, float*);
        (*reinterpret_cast<Query**>(owner))[0x648 / 8](owner, angles);
    }
    else
    {
        _mm_store_ss(angles + 1, _mm_load_ss(GetAngles_1409FDC10(self) + 1));
        angles[0] = 0;
        angles[2] = 0;
    }
    return angles;
}
