#include "tier0/platform.h"

namespace
{
struct DecalMaterial
{
    struct Methods
    {
        void* reserved[13];
        void (*Release)(DecalMaterial*);
    }* methods;
};

struct DecalMaterialRef
{
    DecalMaterial* material;
    bool borrowed;
};
struct RenderDecal
{
    const void* methods;
    byte reserved08[0xa8];
    byte cachedGeometry[0x88];
    DecalMaterialRef materials[4];
    DecalMaterialRef fallbackMaterials[4];
};

extern "C" const void* g_MaterialSystem_14D40B378;
extern "C" const byte RenderBaseMethods_1414BE6F0;
extern "C" void PurgeDecalGeometry_140AFCC90(void* geometry);

FORCEINLINE void ReleaseMaterials(DecalMaterialRef (&items)[4])
{
    DecalMaterialRef* end = items + 4;
    size_t remaining = 4;
    do
    {
        DecalMaterial* material = (--end)->material;
        --remaining;
        if (material && g_MaterialSystem_14D40B378)
        {
            if (!end->borrowed)
                material->methods->Release(material);
            end->material = nullptr;
        }
    } while (remaining);
}
}

// @decomp va=0x140afcb40 symbol=Destroy_140AFCB40 status=matched name=C_OP_RenderDecal::~C_OP_RenderDecal subsys=particles
extern "C" DECOMP_NOINLINE void Destroy_140AFCB40(void* object)
{
    auto* op = static_cast<RenderDecal*>(object);
    ReleaseMaterials(op->fallbackMaterials);
    ReleaseMaterials(op->materials);
    PurgeDecalGeometry_140AFCC90(op->cachedGeometry);
    op->methods = &RenderBaseMethods_1414BE6F0;
}
