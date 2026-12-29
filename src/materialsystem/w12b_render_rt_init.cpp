// @decomp-flags /GA
#include "tier0/platform.h"

namespace RenderTargetInit
{

extern "C"
{
extern u32 g_TexGenCount_14D403070;

void AllocTexHandles_140412D40(u16* out, s32 count);
void CreateTex_1404126D0(u16 handle, u32 w, u32 h, u32 depth, u32 fmt, u32 mip, u32 a7, u32 a8, u32 flags, const void* initData, s32 a11, const char* name, u8 a13);
}

static FORCEINLINE void CreateTexList(u16* outHandles, s32 count, u32 w, u32 h, u32 depth, u32 fmt, u32 mip, u32 a8, u32 a9, u32 flags, const void* initData, s32 a12, const char* name, u8 a14)
{
    ++g_TexGenCount_14D403070;
    if (flags & 0x80)
    {
        flags &= ~0x80u;
    }
    else
    {
        AllocTexHandles_140412D40(outHandles, count);
    }
    for (s32 i = 0; i < count; ++i)
    {
        CreateTex_1404126D0(outHandles[i], w, h, depth, fmt, mip, a8, a9, flags, initData, a12, name, a14);
    }
}

} // namespace RenderTargetInit

using namespace RenderTargetInit;

// Builds dynamic render-target flags, clamps unsupported formats to 0x2A, and allocates/creates a single 2D/3D texture.
// @decomp va=0x140411820 symbol=CreateDynamicRT_140411820 status=cleaned name=CreateDynamicRenderTarget subsys=rendering
extern "C" DECOMP_NOINLINE u16 CreateDynamicRT_140411820(
    u32 fmt, u32 w, u32 h, u32 depth,
    const char* name, u8 bit19, u8 bit20, u8 bit21, u8 bit28, u32 extraFlags)
{
    u32 flags = ((u32)bit19 << 19) + 8;
    flags |= extraFlags;
    if (bit20)
        flags |= (1u << 20);
    if (bit21)
        flags |= (1u << 21);
    if (bit28)
        flags |= (1u << 28);

    bool validFmt = ((u32)(fmt - 0x27) <= 0x0a) || (fmt == 0x47);
    u32 finalFmt = validFmt ? fmt : 0x2a;

    u16 hTex;
    CreateTexList(&hTex, 1, w, h, 1, finalFmt, 1, 0, depth, flags, nullptr, -1, name, 0x16);
    return hTex;
}
