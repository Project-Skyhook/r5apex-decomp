// @decomp-ltcg
#include "tier0/platform.h"

namespace ClientPostProcess
{
struct KeyValues
{
    u32 name : 24;
    u32 caseLow : 8;
    char* text;
    wchar_t* wide;
    union
    {
        void* pointer;
        int number;
    };
    byte reserved[8];
    u8 type;
    u8 escaped;
    u16 caseHigh;
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    u64 reserved48;
};
static_assert(sizeof(KeyValues) == 80, "KeyValues layout");

struct KeySystem
{
    struct Methods
    {
        void* unused;
        KeyValues* (*Alloc)(KeySystem*, int);
        void* gap[8];
        int (*GetSymbol)(KeySystem*, int&, const char*, bool);
    }* methods;
};

struct Material
{
    struct Methods
    {
        void* unused[12];
        void (*AddRef)(Material*);
        void* gap[86];
        u16 (*FindParam)(Material*, const char*, int, bool);
    }* methods;
};
struct Texture;
struct MaterialSystem
{
    struct Methods
    {
        void* unused[101];
        Material* (*CreateMaterial)(MaterialSystem*, const char*, int, KeyValues*);
        void* gap;
        Material* (*FindMaterial)(MaterialSystem*, const char*, int, int, bool, const char*);
        void* gap2[7];
        Texture* (*FindTexture)(MaterialSystem*, const char*, bool);
    }* methods;
};

extern "C"
{
    extern MaterialSystem* g_Materials_14D40B378;
    extern KeySystem g_Keys_141F105C0;
    extern const char* g_FilterNames_14131A200[];
    extern const char* g_FilterParams_14131A1D0[];
    extern int g_FilterTypes_14131A0E0[];
    extern Material* g_Filters_16859AC50[6];
    extern const char* g_FilterTextures_1422E1C30[6][2];
    extern u16 g_FilterHandles_168592D50[6][5];
    extern int g_Order_16859AC08[4];
    extern bool g_Ready_14D415265;
    KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
    void SetString_140474FD0(KeyValues*, const char*);
    extern Material* g_mat_tsaa_168590B40;
    extern Material* g_mat_tsaa_depthUpscale_168591380;
    extern Material* g_mat_tsaa_supersample_168592D98;
    extern Material* g_mat_tsaa_monitor_168590DC0;
    extern Material* g_mat_tsaa_monitor_supersample_16859ACA0;
    extern Material* g_mat_exposure_logluminance_168592DD8;
    extern Material* g_mat_exposure_downsample4x4_168590E88;
    extern Material* g_mat_exposure_adaptation_168590E78;
    extern Material* g_mat_downsample_bloom_168592CF0;
    extern Material* g_mat_downsample_backbuffer_1685913B8;
    extern Material* g_mat_blurfilter_168592DA8;
    extern Material* g_mat_engine_post_16859AC48;
    extern Texture* g_rtSmallFB0_168590B48;
    extern Texture* g_rtSmallFB1_16859AC88;
    extern Texture* g_rtTinyFB0_168592DB8;
    extern Texture* g_rtTinyFB1_168591B90;
    extern Texture* g_rtStreakMid_0_16859ACA8;
    extern Texture* g_rtStreakSmall_0_168591370;
    extern Texture* g_rtStreakSmall_1_168592D90;
    extern Texture* g_rtTemp128_168591368;
    extern Texture* g_rtTemp16_168592DC0;
    extern Texture* g_rtTemp2_16859AC18;
    extern Texture* g_rtExposure0_1685913B0;
    extern Texture* g_rtExposure1_168592D48;
    extern Texture* g_rtDoF_Small_16859ACB8;
    extern Texture* g_rtFullFrameFB_168592DB0;
    extern Texture* g_rtTSAA_0_168591390;
    extern Texture* g_rtTSAA_1_168591398;
    extern Texture* g_rtTSAA_2_1685913A0;
    extern Texture* g_rtMRT2_TSAA_0_168592D00;
    extern Texture* g_rtMRT2_TSAA_1_168592D08;
    extern Texture* g_rtMRT2_TSAA_2_168592D10;
    extern u16 g_prevFrameTexture_16859AC90;
    extern u16 g_prevFrameTextureMRT2_16859ABE0;
    extern u16 g_jitterX_168592D20;
    extern u16 g_jitterY_168590DE8;
    extern u16 g_prevFrameTexture_16859AC92;
    extern u16 g_prevFrameTextureMRT2_16859ABE2;
    extern u16 g_jitterX_168592D22;
    extern u16 g_jitterY_168590DEA;
    extern u16 g_prevFrameTexture_16859AC94;
    extern u16 g_prevFrameTextureMRT2_16859ABE4;
    extern u16 g_jitterX_168592D24;
    extern u16 g_jitterY_168590DEC;
    extern u16 g_prevFrameTexture_16859AC96;
    extern u16 g_prevFrameTextureMRT2_16859ABE6;
    extern u16 g_jitterX_168592D26;
    extern u16 g_jitterY_168590DEE;
    extern u16 g_prevFrameTexture_16859AC98;
    extern u16 g_prevFrameTextureMRT2_16859ABE8;
    extern u16 g_jitterX_168592D28;
    extern u16 g_jitterY_168590DF0;
    extern u16 g_spotMeteringScreenRatio_16859AC2C;
    extern u16 g_basetexture_168590DFC;
    extern u16 g_exposureMin_168590E84;
    extern u16 g_exposureMax_16859AC80;
    extern u16 g_exposureCompensation_16859138C;
    extern u16 g_adaptationRate_168592D1C;
    extern u16 g_snapExposure_168592D2C;
    extern u16 g_basetexture_16859AC28;
    extern u16 g_coctexture_1685913A8;
    extern u16 g_downsampleMethod_168590E80;
    extern u16 g_bloomCutoff_16859ABEC;
    extern u16 g_bloomCutoffExposureAdapt_168590DF8;
    extern u16 g_bloomExp_16859ACE0;
    extern u16 g_basetexture_16859ACB4;
    extern u16 g_kernel_168592DC8;
    extern u16 g_blurDirection_168592D18;
    extern u16 g_dofenabled_168590B3C;
    extern u16 g_minUVs_16859AC84;
    extern u16 g_uvRangeWidth_168590B38;
    extern Material* g_mat_frame_color_168591378;
    extern u16 g_clear_168592CF8;
    extern u16 g_spotMeteringScreenRatio_168590B34;
    extern u16 g_averageColorScale_168592DCC;
    extern u16 g_averageColorBias_16859AC9C;
    extern u16 g_isMonitor_168592D3C;
    extern u16 g_fbTexture_168592D38;
    extern u16 g_cocTexture_168591B98;
    extern u16 g_texMinX_168592D8C;
    extern u16 g_texMinY_168592D8E;
    extern u16 g_texWidth_168590B30;
    extern u16 g_texHeight_168590B32;
}

static FORCEINLINE KeyValues* CreateFilter()
{
    auto* kv = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (kv)
    {
        kv->name = 0;
        kv->caseLow = 0;
        int symbol = -1;
        kv->type = 0;
        kv->escaped = 0;
        kv->caseHigh = 0;
        kv->child = nullptr;
        kv->peer = nullptr;
        kv->chain = nullptr;
        kv->text = nullptr;
        kv->wide = nullptr;
        kv->pointer = nullptr;
        int original = g_Keys_141F105C0.methods->GetSymbol(&g_Keys_141F105C0, symbol, "DoFBlurFilterCompute", true);
        kv->name = symbol;
        kv->caseLow = original;
        kv->caseHigh = original >> 8;
        return kv;
    }
    return nullptr;
}

static FORCEINLINE void SetTexture(KeyValues* kv, const char* name, const char* texture)
{
    KeyValues* key = FindKey_1404744E0(kv, name, true);
    if (key)
        SetString_140474FD0(key, texture);
}

static FORCEINLINE u16 Param(Material* mat, const char* name, int type)
{
    return mat->methods->FindParam(mat, name, type, false);
}

static FORCEINLINE void InitFilters(unsigned first)
{
    auto* kv = CreateFilter();
    for (unsigned i = first; i < first + 6; i += 2)
    {
        SetTexture(kv, "$basetexture", g_FilterTextures_1422E1C30[i][0]);
        SetTexture(kv, "$output", g_FilterTextures_1422E1C30[i][1]);
        KeyValues* direction = FindKey_1404744E0(kv, "$filterDirection", true);
        if (direction)
        {
            direction->number = i;
            direction->type = 2;
        }
        g_Filters_16859AC50[i] = g_Materials_14D40B378->methods->CreateMaterial(g_Materials_14D40B378, g_FilterNames_14131A200[i - first], 0, kv);
        for (unsigned j = 0; j < 5; ++j)
            g_FilterHandles_168592D50[i][j] = Param(g_Filters_16859AC50[i], g_FilterParams_14131A1D0[j], g_FilterTypes_14131A0E0[j]);
    }
}

static FORCEINLINE Texture* Target(const char* name)
{
    return g_Materials_14D40B378->methods->FindTexture(g_Materials_14D40B378, name, true);
}

// @decomp va=0x1407541a0 symbol=InitPostProcess_1407541A0 status=cleaned name=InitPostProcess subsys=client_entities
extern "C" DECOMP_NOINLINE void InitPostProcess_1407541A0()
{
    g_mat_tsaa_168590B40 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/tsaa", 0, 10, true, nullptr);
    g_mat_tsaa_168590B40->methods->AddRef(g_mat_tsaa_168590B40);
    g_mat_tsaa_depthUpscale_168591380 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/tsaa_depthUpscale", 0, 10, true, nullptr);
    g_mat_tsaa_depthUpscale_168591380->methods->AddRef(g_mat_tsaa_depthUpscale_168591380);
    g_mat_tsaa_supersample_168592D98 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/tsaa_supersample", 0, 10, true, nullptr);
    g_mat_tsaa_supersample_168592D98->methods->AddRef(g_mat_tsaa_supersample_168592D98);
    g_mat_tsaa_monitor_168590DC0 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/tsaa_monitor", 0, 10, true, nullptr);
    g_mat_tsaa_monitor_168590DC0->methods->AddRef(g_mat_tsaa_monitor_168590DC0);
    g_mat_tsaa_monitor_supersample_16859ACA0 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/tsaa_monitor_supersample", 0, 10, true, nullptr);
    g_mat_tsaa_monitor_supersample_16859ACA0->methods->AddRef(g_mat_tsaa_monitor_supersample_16859ACA0);
    g_mat_exposure_logluminance_168592DD8 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/exposure_logluminance", 0, 10, true, nullptr);
    g_mat_exposure_logluminance_168592DD8->methods->AddRef(g_mat_exposure_logluminance_168592DD8);
    g_mat_exposure_downsample4x4_168590E88 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/exposure_downsample4x4", 0, 10, true, nullptr);
    g_mat_exposure_downsample4x4_168590E88->methods->AddRef(g_mat_exposure_downsample4x4_168590E88);
    g_mat_exposure_adaptation_168590E78 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/exposure_adaptation", 0, 10, true, nullptr);
    g_mat_exposure_adaptation_168590E78->methods->AddRef(g_mat_exposure_adaptation_168590E78);
    g_mat_downsample_bloom_168592CF0 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/downsample_bloom", 0, 10, true, nullptr);
    g_mat_downsample_bloom_168592CF0->methods->AddRef(g_mat_downsample_bloom_168592CF0);
    g_mat_downsample_backbuffer_1685913B8 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/downsample_backbuffer", 0, 10, true, nullptr);
    g_mat_downsample_backbuffer_1685913B8->methods->AddRef(g_mat_downsample_backbuffer_1685913B8);
    g_mat_blurfilter_168592DA8 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/blurfilter", 0, 10, true, nullptr);
    g_mat_blurfilter_168592DA8->methods->AddRef(g_mat_blurfilter_168592DA8);
    g_mat_engine_post_16859AC48 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/engine_post", 0, 10, true, nullptr);
    g_mat_engine_post_16859AC48->methods->AddRef(g_mat_engine_post_16859AC48);

    g_rtSmallFB0_168590B48 = Target("_rt_SmallFB0");
    g_rtSmallFB1_16859AC88 = Target("_rt_SmallFB1");
    g_rtTinyFB0_168592DB8 = Target("_rt_TinyFB0");
    g_rtTinyFB1_168591B90 = Target("_rt_TinyFB1");
    g_rtStreakMid_0_16859ACA8 = Target("_rt_StreakMid_0");
    Target("_rt_StreakMid_1");
    g_rtStreakSmall_0_168591370 = Target("_rt_StreakSmall_0");
    g_rtStreakSmall_1_168592D90 = Target("_rt_StreakSmall_1");
    g_rtTemp128_168591368 = Target("_rt_Temp128");
    g_rtTemp16_168592DC0 = Target("_rt_Temp16");
    g_rtTemp2_16859AC18 = Target("_rt_Temp2");
    g_rtExposure0_1685913B0 = Target("_rt_Exposure0");
    g_rtExposure1_168592D48 = Target("_rt_Exposure1");
    g_rtDoF_Small_16859ACB8 = Target("_rt_DoF_Small");
    g_rtFullFrameFB_168592DB0 = Target("_rt_FullFrameFB");
    g_rtTSAA_0_168591390 = Target("_rt_TSAA_0");
    g_rtTSAA_1_168591398 = Target("_rt_TSAA_1");
    g_rtTSAA_2_1685913A0 = Target("_rt_TSAA_2");
    g_rtMRT2_TSAA_0_168592D00 = Target("_rt_MRT2_TSAA_0");
    g_rtMRT2_TSAA_1_168592D08 = Target("_rt_MRT2_TSAA_1");
    g_rtMRT2_TSAA_2_168592D10 = Target("_rt_MRT2_TSAA_2");
    g_Order_16859AC08[0] = 0;
    g_Order_16859AC08[1] = 2;
    g_Order_16859AC08[2] = -1;
    g_Order_16859AC08[3] = 1;
    Target("_rt_MRT1");
    Target("_rt_MRT2");

    g_prevFrameTexture_16859AC90 = Param(g_mat_tsaa_168590B40, "$prevFrameTexture", 8);
    g_prevFrameTextureMRT2_16859ABE0 = Param(g_mat_tsaa_168590B40, "$prevFrameTextureMRT2", 8);
    g_jitterX_168592D20 = Param(g_mat_tsaa_168590B40, "$jitterX", 1);
    g_jitterY_168590DE8 = Param(g_mat_tsaa_168590B40, "$jitterY", 1);
    g_prevFrameTexture_16859AC92 = Param(g_mat_tsaa_depthUpscale_168591380, "$prevFrameTexture", 8);
    g_prevFrameTextureMRT2_16859ABE2 = Param(g_mat_tsaa_depthUpscale_168591380, "$prevFrameTextureMRT2", 8);
    g_jitterX_168592D22 = Param(g_mat_tsaa_depthUpscale_168591380, "$jitterX", 1);
    g_jitterY_168590DEA = Param(g_mat_tsaa_depthUpscale_168591380, "$jitterY", 1);
    g_prevFrameTexture_16859AC94 = Param(g_mat_tsaa_supersample_168592D98, "$prevFrameTexture", 8);
    g_prevFrameTextureMRT2_16859ABE4 = Param(g_mat_tsaa_supersample_168592D98, "$prevFrameTextureMRT2", 8);
    g_jitterX_168592D24 = Param(g_mat_tsaa_supersample_168592D98, "$jitterX", 1);
    g_jitterY_168590DEC = Param(g_mat_tsaa_supersample_168592D98, "$jitterY", 1);
    g_prevFrameTexture_16859AC96 = Param(g_mat_tsaa_monitor_168590DC0, "$prevFrameTexture", 8);
    g_prevFrameTextureMRT2_16859ABE6 = Param(g_mat_tsaa_monitor_168590DC0, "$prevFrameTextureMRT2", 8);
    g_jitterX_168592D26 = Param(g_mat_tsaa_monitor_168590DC0, "$jitterX", 1);
    g_jitterY_168590DEE = Param(g_mat_tsaa_monitor_168590DC0, "$jitterY", 1);
    g_prevFrameTexture_16859AC98 = Param(g_mat_tsaa_monitor_supersample_16859ACA0, "$prevFrameTexture", 8);
    g_prevFrameTextureMRT2_16859ABE8 = Param(g_mat_tsaa_monitor_supersample_16859ACA0, "$prevFrameTextureMRT2", 8);
    g_jitterX_168592D28 = Param(g_mat_tsaa_monitor_supersample_16859ACA0, "$jitterX", 1);
    g_jitterY_168590DF0 = Param(g_mat_tsaa_monitor_supersample_16859ACA0, "$jitterY", 1);
    g_spotMeteringScreenRatio_16859AC2C = Param(g_mat_exposure_logluminance_168592DD8, "$spotMeteringScreenRatio", 1);
    g_basetexture_168590DFC = Param(g_mat_exposure_downsample4x4_168590E88, "$basetexture", 8);
    g_exposureMin_168590E84 = Param(g_mat_exposure_adaptation_168590E78, "$exposureMin", 1);
    g_exposureMax_16859AC80 = Param(g_mat_exposure_adaptation_168590E78, "$exposureMax", 1);
    g_exposureCompensation_16859138C = Param(g_mat_exposure_adaptation_168590E78, "$exposureCompensation", 1);
    g_adaptationRate_168592D1C = Param(g_mat_exposure_adaptation_168590E78, "$adaptationRate", 1);
    g_snapExposure_168592D2C = Param(g_mat_exposure_adaptation_168590E78, "$snapExposure", 0);
    g_basetexture_16859AC28 = Param(g_mat_downsample_bloom_168592CF0, "$basetexture", 8);
    g_coctexture_1685913A8 = Param(g_mat_downsample_bloom_168592CF0, "$coctexture", 8);
    g_downsampleMethod_168590E80 = Param(g_mat_downsample_bloom_168592CF0, "$downsampleMethod", 0);
    g_bloomCutoff_16859ABEC = Param(g_mat_downsample_bloom_168592CF0, "$bloomCutoff", 1);
    g_bloomCutoffExposureAdapt_168590DF8 = Param(g_mat_downsample_bloom_168592CF0, "$bloomCutoffExposureAdapt", 1);
    g_bloomExp_16859ACE0 = Param(g_mat_downsample_bloom_168592CF0, "$bloomExp", 1);
    Param(g_mat_downsample_bloom_168592CF0, "$jitterX", 1);
    Param(g_mat_downsample_bloom_168592CF0, "$jitterY", 1);
    g_basetexture_16859ACB4 = Param(g_mat_blurfilter_168592DA8, "$basetexture", 8);
    g_kernel_168592DC8 = Param(g_mat_blurfilter_168592DA8, "$kernel", 0);
    g_blurDirection_168592D18 = Param(g_mat_blurfilter_168592DA8, "$blurDirection", 0);
    g_dofenabled_168590B3C = Param(g_mat_downsample_bloom_168592CF0, "$dofenabled", 0);
    Param(g_mat_blurfilter_168592DA8, "$smallRT", 8);
    g_minUVs_16859AC84 = Param(g_mat_blurfilter_168592DA8, "$minUVs", 2);
    g_uvRangeWidth_168590B38 = Param(g_mat_blurfilter_168592DA8, "$uvRangeWidth", 2);
    g_mat_frame_color_168591378 = g_Materials_14D40B378->methods->FindMaterial(g_Materials_14D40B378, "dev/frame_color", 0, 10, true, nullptr);
    g_mat_frame_color_168591378->methods->AddRef(g_mat_frame_color_168591378);
    g_clear_168592CF8 = Param(g_mat_frame_color_168591378, "$clear", 0);
    g_spotMeteringScreenRatio_168590B34 = Param(g_mat_frame_color_168591378, "$spotMeteringScreenRatio", 1);
    g_averageColorScale_168592DCC = Param(g_mat_frame_color_168591378, "$averageColorScale", 1);
    g_averageColorBias_16859AC9C = Param(g_mat_frame_color_168591378, "$averageColorBias", 1);
    g_isMonitor_168592D3C = Param(g_mat_engine_post_16859AC48, "$isMonitor", 0);

    // Horizontal and vertical passes share the material name for each pair.
    InitFilters(0);
    auto* kv = CreateFilter();
    for (unsigned i = 1; i < 7; i += 2)
    {
        SetTexture(kv, "$basetexture", g_FilterTextures_1422E1C30[i][0]);
        SetTexture(kv, "$output", g_FilterTextures_1422E1C30[i][1]);
        KeyValues* direction = FindKey_1404744E0(kv, "$filterDirection", true);
        if (direction)
        {
            direction->number = i;
            direction->type = 2;
        }
        g_Filters_16859AC50[i] = g_Materials_14D40B378->methods->CreateMaterial(g_Materials_14D40B378, g_FilterNames_14131A200[i - 1], 0, kv);
        auto* output = g_FilterHandles_168592D50[i];
        for (size_t n = 5; n > 0; --n)
            output[5 - n] = Param(g_Filters_16859AC50[i], g_FilterParams_14131A1D0[5 - n], g_FilterTypes_14131A0E0[5 - n]);
    }

    g_fbTexture_168592D38 = Param(g_mat_engine_post_16859AC48, "$fbTexture", 8);
    g_cocTexture_168591B98 = Param(g_mat_engine_post_16859AC48, "$cocTexture", 8);
    g_texMinX_168592D8C = Param(g_mat_engine_post_16859AC48, "$texMinX", 0);
    g_texMinY_168592D8E = Param(g_mat_engine_post_16859AC48, "$texMinY", 0);
    g_texWidth_168590B30 = Param(g_mat_engine_post_16859AC48, "$texWidth", 0);
    g_texHeight_168590B32 = Param(g_mat_engine_post_16859AC48, "$texHeight", 0);

    g_Ready_14D415265 = true;
}
}
