// Source Engine: Computes decal width and height from material and random scale parameters.
#include "tier0/platform.h"
// @decomp-flags /fp:precise

struct DecalMaterial
{
    struct Methods
    {
        void *pad[5];
        int (*GetMappingWidth)(DecalMaterial *);
        int (*GetMappingHeight)(DecalMaterial *);
        void *pad2[94];
        short (*FindVar)(DecalMaterial *, const char *, int, unsigned *);
        void *pad3[6];
        float (*GetFloat)(DecalMaterial *, u16);
    } *vt;
};

struct DecalRandom
{
    struct Methods
    {
        void *pad[2];
        float (*RandomFloat)(DecalRandom *, float, float);
    } *vt;
};

extern DecalRandom g_DecalRandom;
extern unsigned g_DecalScale, g_DecalScaleVariation;

// @decomp va=0x14027b800 symbol=GetDecalSize_14027B800 status=cleaned name=GetDecalSize subsys=engine_core
extern "C" DECOMP_NOINLINE void GetDecalSize_14027B800(DecalMaterial *material, float *__restrict width, float *height)
{
    float scale = 1.0f;
    short var = material->vt->FindVar(material, "$decalScale", 1, &g_DecalScale);
    if (var != -1)
        scale = material->vt->GetFloat(material, var);

    var = material->vt->FindVar(material, "$decalScaleVariation", 1, &g_DecalScaleVariation);
    if (var != -1)
    {
        float variation = material->vt->GetFloat(material, var);
        variation = variation < 0.0f ? 0.0f : (variation > 0.99f ? 0.99f : variation);
        scale += g_DecalRandom.vt->RandomFloat(&g_DecalRandom, -variation, variation) * scale;
    }

    *width = material->vt->GetMappingWidth(material) * scale;
    *height = material->vt->GetMappingHeight(material) * scale;
}
