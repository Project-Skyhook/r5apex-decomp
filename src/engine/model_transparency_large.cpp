// Source Engine: Determines transparency mode for a studio model skin and LOD.
#include "tier0/platform.h"

namespace
{
struct Material
{
    struct Methods
    {
        void* pad[18];
        int (*test)(Material*, int);
        void* reserved[78];
        Material* (*overrideFor)(Material*, u16);
    }* methods;
};

struct MaterialList
{
    struct Methods
    {
        void* pad[36];
        int (*query)(MaterialList*, u16, int, int, int, int, Material**);
    }* methods;
};

struct StudioHeader
{
    byte pad[0x12c];
    int overlays;
};

struct ModelCache
{
    struct Methods
    {
        void* pad[13];
        StudioHeader* (*header)(ModelCache*, u16, int);
    }* methods;
};

extern "C" MaterialList* g_MaterialList_14D40B330;
extern "C" ModelCache* g_ModelCache_14D40B328;
}

// @decomp va=0x1402545e0 symbol=GetStudioTransparency_1402545E0 status=cleaned name=GetStudioTransparency subsys=engine_core
extern "C" DECOMP_NOINLINE int GetStudioTransparency_1402545E0(u16 handle, int skin, u16 variant, int body, int lod)
{
    Material* materials[160];
    int flags = 0;
    int count = g_MaterialList_14D40B330->methods->query(g_MaterialList_14D40B330, handle, skin, body, lod, 160, materials);
    for (int i = 0; i < count; ++i)
    {
        Material* material = materials[i];
        if (!material)
            continue;
        if (variant)
        {
            auto* replacement = material->methods->overrideFor(material, variant);
            if (replacement)
                material = replacement;
        }
        flags |= material->methods->test(material, 0x5554) ? 2 : 1;
    }
    if (!(flags & 2) && g_ModelCache_14D40B328->methods->header(g_ModelCache_14D40B328, handle, 0)->overlays)
        flags |= 2;
    return flags;
}
