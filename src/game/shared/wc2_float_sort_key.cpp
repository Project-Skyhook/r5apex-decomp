// Source Engine game/shared: FloatSortKey implementation.
#include "tier0/platform.h"
#include <cstring>

// @decomp va=0x140a809b0 symbol=FloatSortKey_140A809B0 status=cleaned name=FloatSortKey subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 FloatSortKey_140A809B0(f32 value)
{
    s32 bits;
    std::memcpy(&bits, &value, sizeof(bits));
    if (bits < 0)
        return ~static_cast<u32>(bits);

    return static_cast<u32>(bits) | 0x80000000u;
}
