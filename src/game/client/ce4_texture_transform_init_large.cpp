#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CTextureTransformProxy::vfunc_0 (TextureTransform_Init).
// ---------------------------------------------------------------------------

namespace
{
struct Material
{
    struct Methods
    {
        void* slots[99];
        u16 (*FindVar)(Material*, const char*, int, int);
    }* methods;
};
struct TextureTransformProxy
{
    byte base[32];
    u16 center, scale, rotate, translate;
};

extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" bool InitResult_1406E7860(TextureTransformProxy*, Material*, void*, int);

static FORCEINLINE void InitVar(Material* material, void* keys, const char* name, int type, u16& index)
{
    const char* var = GetString_140474AE0(keys, name, "");
    if (var && *var)
        index = material->methods->FindVar(material, var, type, 1);
}
}

// @decomp va=0x140723180 symbol=TextureTransform_Init_140723180 status=cleaned name=CTextureTransformProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool TextureTransform_Init_140723180(TextureTransformProxy* proxy, Material* material, void* keys)
{
    proxy->center = proxy->scale = proxy->rotate = proxy->translate = 0xffff;
    InitVar(material, keys, "centerVar", 2, proxy->center);
    InitVar(material, keys, "scaleVar", 2, proxy->scale);
    InitVar(material, keys, "rotateVar", 1, proxy->rotate);
    InitVar(material, keys, "translateVar", 2, proxy->translate);
    return InitResult_1406E7860(proxy, material, keys, 6);
}
