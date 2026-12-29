// CMatSystemSurface texture dictionary binding forwarders
#include "tier0/platform.h"

struct TextureDictionary
{
    using Method = void (*)(TextureDictionary*, int, const u8*, int, int, int, int);
    Method* methods;
};
extern "C" TextureDictionary g_TextureDictionary_141F0B080;

// @decomp va=0x1405488b0 symbol=MatSurface_SetTexture_42 status=cleaned name=CMatSystemSurface::vfunc_42 subsys=physics
extern "C" DECOMP_NOINLINE void MatSurface_SetTexture_42(void*, int id, const u8* pixels, int width, int height)
{
    auto& textures = g_TextureDictionary_141F0B080;
    textures.methods[11](&textures, id, pixels, width, height, 0, 2);
}

// @decomp va=0x1405488f0 symbol=MatSurface_SetTexture_185 status=cleaned name=CMatSystemSurface::vfunc_185 subsys=physics
extern "C" DECOMP_NOINLINE void MatSurface_SetTexture_185(void*, int id, const u8* pixels, int width, int height)
{
    auto& textures = g_TextureDictionary_141F0B080;
    textures.methods[11](&textures, id, pixels, width, height, 0, 1);
}

// @decomp va=0x140548930 symbol=MatSurface_SetTexture_147 status=cleaned name=CMatSystemSurface::vfunc_147 subsys=physics
extern "C" DECOMP_NOINLINE void MatSurface_SetTexture_147(void*, int id, const u8* pixels, int width, int height, int flags)
{
    auto& textures = g_TextureDictionary_141F0B080;
    textures.methods[11](&textures, id, pixels, width, height, flags, 2);
}
