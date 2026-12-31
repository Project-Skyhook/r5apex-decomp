#include "render_texture_array.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"

using namespace RenderTexture;

extern "C" u32 g_FmtMap_14130AAD0[];
extern "C" int g_nScreenWidth_14D3F7F50;
extern "C" int g_nScreenHeight_14D3F7F54;
extern "C" u16* g_ReflectionTargets_14D3F7D88;

// @decomp va=0x1403fdcf0 symbol=CreateReflectionTargets_1403FDCF0 status=cleaned name=CreateReflectionTargets subsys=rendering
extern "C" DECOMP_NOINLINE void CreateReflectionTargets_1403FDCF0()
{
    const size_t index = static_cast<u32>(static_cast<s16>(g_TexHandleBase_141322DF8 + 33) - g_TexPoolBase_141322F68);
    const u32 format = g_TexPool_167200588[index >> 7]->bytes[(index & 127) * 0x58 + 0x4b];

    u16 handle;
    CreateTexArray_140412EF0(&handle, 1, g_nScreenWidth_14D3F7F50, g_nScreenHeight_14D3F7F54,
        1, IndexOps::ThroughCarry(g_FmtMap_14130AAD0[format]), 1, 0, 1, 0x80080008,
        nullptr, -1, "ssr_previous_depth", 6);
    PointerOps::ThroughCarry(g_ReflectionTargets_14D3F7D88)[0] = handle;
    CreateTexArray_140412EF0(&handle, 1, g_nScreenWidth_14D3F7F50, g_nScreenHeight_14D3F7F54,
        1, 24, 1, 0, 1, 0x81080000, nullptr, -1, "ssr_map", 6);
    PointerOps::ThroughCarry(g_ReflectionTargets_14D3F7D88)[1] = handle;
}
