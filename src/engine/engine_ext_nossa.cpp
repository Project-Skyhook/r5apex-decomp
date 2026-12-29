// @decomp-flags /d2SSAOptimizer-
// Source Engine engine: CModelLoader::UpdateBrushModelMaterialFlags implementation.
#include "tier0/platform.h"

namespace
{
struct Material
{
    struct Methods
    {
        void* slots0[19];
        bool (*vfunc_19)(Material*);
        void* slots20[1];
        bool (*vfunc_21)(Material*);
        void* slots22[9];
        bool (*vfunc_31)(Material*);
        void* slots32[4];
        bool (*vfunc_36)(Material*, int);
        void* slots37[11];
        bool (*vfunc_48)(Material*);
        void* slots49[30];
        bool (*vfunc_79)(Material*);
    }* methods;
};

struct Surface
{
    unsigned flags;
    byte reserved[12];
    Material* material;
};

struct BrushData
{
    int modelCount;
    byte reserved[0x74];
    Surface* surfaces;
};

struct Model
{
    byte reserved0[0x114];
    unsigned materialFlags;
    byte reserved1[0x28];
    BrushData* brushData;
    unsigned firstSurface;
    int surfaceCount;
    byte reserved2[0x10];
};

static_assert(sizeof(Model) == 0x160, "Model layout");

struct ModelLoader
{
    byte reserved[0x68];
    Model* brushModels;
};
}

// @decomp va=0x140255790 symbol=UpdateBrushModelMaterialFlags_140255790 status=cleaned name=CModelLoader::UpdateBrushModelMaterialFlags subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateBrushModelMaterialFlags_140255790(ModelLoader* loader, Model* world)
{
    for (int modelIndex = 0; modelIndex < world->brushData->modelCount; ++modelIndex)
    {
        Model& model = loader->brushModels[modelIndex];
        const int count = model.surfaceCount;
        BrushData* brush = model.brushData;
        model.materialFlags = 0;
        for (int surfaceIndex = 0; surfaceIndex < count; ++surfaceIndex)
        {
            Surface& surface = brush->surfaces[model.firstSurface + surfaceIndex];
            Material* material = surface.material;
            if (material->methods->vfunc_31(material))
                model.materialFlags |= 8;
            if (material->methods->vfunc_36(material, 0))
                model.materialFlags |= 0x10;
            if (!(surface.flags & 0x100) && !material->methods->vfunc_19(material))
            {
                model.materialFlags |= 1;
            }
            else
            {
                model.materialFlags |= 2;
                surface.flags |= 0x100;
            }
            if (!material->methods->vfunc_79(material) ||
                material->methods->vfunc_48(material) ||
                material->methods->vfunc_21(material))
                surface.flags |= 0x400;
        }
    }
}

