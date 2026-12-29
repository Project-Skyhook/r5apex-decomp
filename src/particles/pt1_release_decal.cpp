// Source Engine particles: C_OP_RenderDecal::~C_OP_RenderDecal and C_OP_RenderDecal::vfunc_45 (ReloadDecalMaterials) implementations.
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
    int materialCount;
};

extern "C" const void* g_MaterialSystem_14D40B378;
extern "C" const byte RenderBaseMethods_1414BE6F0;
extern "C" void ObjAfcc_Purge4(u8* geometry);

extern "C" void LoadDecalMaterials_140AFA990(RenderDecal*);

FORCEINLINE void ReleaseMaterial(DecalMaterialRef& item)
{
    DecalMaterial* material = item.material;
    if (material && g_MaterialSystem_14D40B378)
    {
        if (!item.borrowed)
            material->methods->Release(material);
        item.material = nullptr;
    }
}

FORCEINLINE void ReleaseMaterials(DecalMaterialRef (&items)[4])
{
    DecalMaterialRef* end = items + 4;
    size_t remaining = 4;
    do
    {
        --end;
        --remaining;
        ReleaseMaterial(*end);
    } while (remaining);
}
}

// @decomp va=0x140afcb40 symbol=Destroy_140AFCB40 status=cleaned name=C_OP_RenderDecal::~C_OP_RenderDecal subsys=particles
extern "C" DECOMP_NOINLINE void Destroy_140AFCB40(void* object)
{
    auto* op = static_cast<RenderDecal*>(object);
    ReleaseMaterials(op->fallbackMaterials);
    ReleaseMaterials(op->materials);
    ObjAfcc_Purge4(reinterpret_cast<u8*>(op->cachedGeometry));
    op->methods = &RenderBaseMethods_1414BE6F0;
}


// @decomp va=0x140afac40 symbol=ReloadDecalMaterials_140AFAC40 status=cleaned name=C_OP_RenderDecal::vfunc_45 subsys=particles
extern "C" DECOMP_NOINLINE void ReloadDecalMaterials_140AFAC40(RenderDecal* op)
{
    for (int i = 0; i != op->materialCount; ++i)
    {
        ReleaseMaterial(op->materials[i]);
        ReleaseMaterial(op->fallbackMaterials[i]);
    }
    LoadDecalMaterials_140AFA990(op);
}
