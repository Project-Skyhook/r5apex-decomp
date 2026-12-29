// Engine renderer: updates fog volume rendering state and bottom material lookup.
#include "tier0/platform.h"
#include <intrin.h>

struct FogVolume
{
    float height, depth;
    unsigned material;
};

struct FogWorld
{
    byte pad[0x34];
    int volumeCount;
    FogVolume *volumes;
    byte pad2[0x20];
    unsigned *materialOffsets;
    char *materialNames;
};

struct FogSetting
{
    byte pad[0x6c];
    int enabled;
};

struct FogMaterial
{
    struct Methods
    {
        void *pad[99];
        unsigned short (*FindVar)(FogMaterial *, const char *, int, int);
        void *pad2[13];
        const char *(*GetString)(FogMaterial *, unsigned short);
    } *vt;
};

struct FogState
{
    int mode;
    FogMaterial *material;
    float height;
    int useHeightFog;
    byte pad[0x38];
};

struct FogContext
{
    struct Methods
    {
        void *pad;
        void (*Release)(FogContext *);
        void *pad2[64];
        void (*SetFog)(FogContext *, const FogState *);
    } *vt;
};

struct FogMaterialSystem
{
    struct Methods
    {
        void *pad[103];
        FogMaterial *(*FindMaterial)(FogMaterialSystem *, const char *, byte, int, bool, void *);
        void *pad2[22];
        FogContext *(*GetContext)(FogMaterialSystem *);
    } *vt;
};

extern "C" FogMaterialSystem *g_pFogMaterials_14D40B378;
extern "C" FogSetting *g_pDrawFog_14173EC08;
extern "C" FogWorld *g_pFogWorld_141740D58;

// @decomp va=0x140286870 symbol=CVRenderView_SetFogVolumeState_140286870 status=cleaned name=CVRenderView::SetFogVolumeState subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_SetFogVolumeState_140286870(void *, int volume, bool useHeightFog)
{
    auto *context = reinterpret_cast<FogContext*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(g_pFogMaterials_14D40B378->vt->GetContext(g_pFogMaterials_14D40B378)))));
    FogState state;
    _ReadWriteBarrier();
    if (g_pDrawFog_14173EC08->enabled && volume >= 0 && volume <= g_pFogWorld_141740D58->volumeCount)
    {
        unsigned index = g_pFogWorld_141740D58->volumes[volume].material;
        const char *name = g_pFogWorld_141740D58->materialNames + g_pFogWorld_141740D58->materialOffsets[index];
        auto *material = g_pFogMaterials_14D40B378->vt->FindMaterial(g_pFogMaterials_14D40B378, name, 7, 10, true, nullptr);
        if (!useHeightFog)
        {
            auto var = material->vt->FindVar(material, "$bottommaterial", 7, 0);
            if (short(var) != -1)
            {
                const char *bottom = material->vt->GetString(material, var);
                if (bottom)
                    material = g_pFogMaterials_14D40B378->vt->FindMaterial(g_pFogMaterials_14D40B378, bottom, 7, 10, true, nullptr);
            }
        }
        if (material)
        {
            auto *volumes = g_pFogWorld_141740D58->volumes;
            state.mode = 2;
            state.material = material;
            state.height = volumes[volume].height;
            state.useHeightFog = useHeightFog;
            context->vt->SetFog(context, &state);
            goto done;
        }
    }
    context->vt->SetFog(context, nullptr);
done:
    context->vt->Release(context);
}
