#include "tier0/platform.h"

namespace
{
struct TextureDimensionsPage
{
    u8 bytes[128 * 0x58 + 2];
};

extern "C" u16 g_TexHandleBase_141322DF8;
extern "C" s16 g_TexPoolBase_141322F68;
extern "C" TextureDimensionsPage** g_TexPool_167200588;
}

// @decomp va=0x1403d4730 size=154 symbol=Render_GetTextureDimensions status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Render_GetTextureDimensions(void*, s32* outW, s32* outH, s32 id)
{
    switch (id)
    {
    case 8: case 9: case 10: case 11: case 12:
    case 13: case 14: case 15: case 16: case 17:
    case 19: case 23: case 24: case 25: case 26:
    case 33:
    {
        const u32 index = static_cast<s16>(g_TexHandleBase_141322DF8 + id) - g_TexPoolBase_141322F68;
        const auto* entry = &g_TexPool_167200588[index >> 7]->bytes[(index & 127u) * 0x58ull];
        const auto* dimensions = reinterpret_cast<const u16*>(entry + 0x56);
        *outW = dimensions[0];
        *outH = dimensions[1];
        return;
    }
    default:
        *outH = -1;
        *outW = -1;
        return;
    }
}
