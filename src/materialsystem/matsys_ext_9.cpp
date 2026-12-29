// Source Engine materialsystem: CreateRegisteredRenderTexture implementation.
#include "tier0/platform.h"

namespace
{
struct Texture
{
    void** methods;
};
extern "C" Texture* CreateTexRaw_1403D5620(const char*, int, int, int, int, int, int);
struct MaterialTree;
extern "C" MaterialTree g_MaterialTree_141986B60;
extern "C" void InsertTex_1403E6A30(MaterialTree*, const char*, Texture**);
}

// @decomp va=0x1403e5840 symbol=CreateRegisteredRenderTexture_1403E5840 status=cleaned name=CreateRegisteredRenderTexture subsys=rendering
extern "C" DECOMP_NOINLINE Texture* CreateRegisteredRenderTexture_1403E5840(
    const char* name, int id, int width, int height, int, int format, int flags)
{
    Texture* texture = CreateTexRaw_1403D5620(name, id, width, height, 1, format, flags);
    if (!texture)
        return nullptr;

    const char* textureName = reinterpret_cast<const char* (*)(Texture*)>(texture->methods[0])(texture);
    InsertTex_1403E6A30(&g_MaterialTree_141986B60, textureName, &texture);
    Texture* registered = texture;
    reinterpret_cast<void (*)(Texture*, int, int, int)>(registered->methods[0x88 / 8])(registered, 0, 0, 0);
    return registered;
}

