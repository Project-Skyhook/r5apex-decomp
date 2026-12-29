// Source Engine: Loads the six skybox face materials (rt, bk, lf, ft, up, dn) and swaps references.

#include "tier0/platform.h"

namespace
{
struct SkyMaterial
{
    struct Methods
    {
        void* pad[12];
        void (*addRef)(SkyMaterial*);
        void (*release)(SkyMaterial*);
        void* reserved[72];
        bool (*isError)(SkyMaterial*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* pad[103];
        SkyMaterial* (*find)(MaterialSystem*, const char*, const char*, int, bool, const char*);
    }* methods;
};
}

extern "C" MaterialSystem* g_materials_14D40B378;
extern "C" SkyMaterial* g_skyMaterials_14B37C800[6];
extern "C" int V_snprintf_14047CBE0(char*, int, const char*, ...);

// @decomp va=0x14022b140 symbol=LoadSkybox_14022B140 status=cleaned name=LoadSkybox_14022B140 subsys=engine_core
extern "C" DECOMP_NOINLINE bool LoadSkybox_14022B140(const char* name)
{
    const char* sides[] = { "rt", "bk", "lf", "ft", "up", "dn" };
    SkyMaterial* materials[6];
    char path[260];
    for (int i = 0; i < 6; ++i)
    {
        V_snprintf_14047CBE0(path, sizeof(path), "skybox/%s%s", name, sides[i]);
        materials[i] = g_materials_14D40B378->methods->find(g_materials_14D40B378, path, nullptr, 8, true, nullptr);
        auto* mat = materials[i];
        if (!mat || mat->methods->isError(mat))
            return false;
    }
    for (unsigned i = 0; i < 6; ++i)
    {
        auto& mat = g_skyMaterials_14B37C800[i];
        if (mat)
        {
            mat->methods->release(mat);
            mat = nullptr;
        }
        mat = materials[i];
        mat->methods->addRef(mat);
    }
    return true;
}
