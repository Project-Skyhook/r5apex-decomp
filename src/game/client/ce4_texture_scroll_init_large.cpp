#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CTextureScrollMaterialProxy::vfunc_0 (TextureScroll_Init).
// ---------------------------------------------------------------------------

namespace
{
struct Material
{
    struct Methods
    {
        void* slots[100];
        s16 (*FindVar)(Material*, const char*, const int*, int, int, int*);
    }* methods;
};
struct FloatInput
{
    byte data[24];
};
struct ScrollProxy
{
    void* methods;
    Material* material;
    s16 variable;
    int type;
    FloatInput rate, angle, scale;
};
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" bool InitFloat_1406E74C0(FloatInput*, Material*, void*, const char*, bool, float);
}

// @decomp va=0x140747310 symbol=TextureScroll_Init_140747310 status=cleaned name=CTextureScrollMaterialProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool TextureScroll_Init_140747310(ScrollProxy* proxy, Material* material, void* keys)
{
    const char* name = GetString_140474AE0(keys, "textureScrollVar", "");
    if (!name)
        return false;
    int types[] = { 2, 3, 6 };
    proxy->variable = material->methods->FindVar(material, name, types, 3, 0, &proxy->type);
    if (proxy->variable == -1)
        return false;
    InitFloat_1406E74C0(&proxy->rate, material, keys, "textureScrollRate", true, 1.0f);
    InitFloat_1406E74C0(&proxy->angle, material, keys, "textureScrollAngle", true, 0.0f);
    InitFloat_1406E74C0(&proxy->scale, material, keys, "textureScale", true, 1.0f);
    proxy->material = material;
    return true;
}
