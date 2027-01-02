// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "tier1/utl_buffer_purge.h"
#include <intrin.h>

namespace VideoOptionsRefresh
{

struct ConVarParent
{
    u8 pad00[0x50];
    const char* defaultValue; // +0x50
};

struct ConVarValue
{
    u8 pad00[0x48];
    ConVarParent* parent;     // +0x48
    u8 pad50[0x18];
    float fValue;             // +0x68
    s32 iValue;               // +0x6c
};

struct ConVarSlot
{
    void* m_pConVar;
    ConVarValue* m_pConVarState;
};

struct ConVarRef
{
    ConVarSlot slots[1];
};

struct MaterialSystemConfig
{
    u8 pad00[0x14];
    u8 flags0;                // +0x14
    u8 flags1;                // +0x15
    u8 pad16;
    u8 field17;               // +0x17
    u8 field18;               // +0x18
    u8 pad19[3];
    float gamma;              // +0x1c
    s32 aaMode;               // +0x20
    u32 texFilter;            // +0x24
    u8 pad28[4];
    bool useFilter;           // +0x2c
};

struct IMaterialSystem
{
    struct Methods
    {
        void* slots[48];
        MaterialSystemConfig* (*GetCurrentConfig)(IMaterialSystem*); // +0x180
    }* methods;
};



struct Text
{
    BufferCleanup::Buffer storage;
    s64 size;

    FORCEINLINE void Destroy()
    {
        size = 0;
        BufferCleanup::Purge(storage);
    }
};

struct Option
{
    Text label;
    Text value;
    s32 flags;

    FORCEINLINE void Destroy()
    {
        value.Destroy();
        label.Destroy();
    }
};

struct OptionList
{
    BufferCleanup::Buffer storage;
    s32 count;

    FORCEINLINE Option& operator[](int i)
    {
        return static_cast<Option*>(storage.data)[i];
    }

    FORCEINLINE void Clear()
    {
        _ReadBarrier();
        for (int i = count - 1; i >= 0; --i)
            (*this)[i].Destroy();
        count = 0;
        BufferCleanup::Purge(storage);
    }
};

struct OptionButton
{
    struct Methods
    {
        void* slots0[239];
        void (*SetText)(OptionButton*, const char*);    // +0x778
        void* slots1[81];
        void (*SetDisabled)(OptionButton*, bool);       // +0xa08
    }* methods;
    u8 pad08[0x148];
    struct Listener
    {
        struct Methods
        {
            void* reserved;
            void (*Notify)(Listener*, s32);
        }* methods;
    }* listeners[2];                                    // +0x150
    u8 pad160[0x348];
    s32 selected;                                       // +0x4a8
    u8 pad4ac[0x9c];
    OptionList options;                                 // +0x548 (count at +0x560)

    FORCEINLINE void Select(s32 index)
    {
        if (selected != index)
        {
            selected = index;
            for (int i = 0; i < 2; ++i)
            {
                auto listener = listeners[i];
                if (listener)
                    listener->methods->Notify(listener, 3);
            }
        }
    }
};

struct VideoOptionsPanel
{
    u8 pad000[0x3e8];
    void* m_pBrightnessSlider;          // +0x3e8 (1000)
    OptionButton* m_pBtn1008;           // +0x3f0 (1008)
    OptionButton* m_pDisplayMode;       // +0x3f8 (1016)
    OptionButton* m_pResolution;        // +0x400 (1024)
    OptionButton* m_pModelDetail;       // +0x408 (1032)
    OptionButton* m_pTextureBudget;     // +0x410 (1040)
    OptionButton* m_pBtn1048;           // +0x418 (1048)
    OptionButton* m_pColorblind;        // +0x420 (1056)
    OptionButton* m_pBtn1064;           // +0x428 (1064)
    OptionButton* m_pBtn1072;           // +0x430 (1072)
    void* m_pAdaptiveResSlider;         // +0x438 (1080)
    OptionButton* m_pAdaptiveResLabel;  // +0x440 (1088)
    OptionButton* m_pBtn1096;           // +0x448 (1096)
    OptionButton* m_pParticleDetail;    // +0x450 (1104)
    OptionButton* m_pImpactMarks;       // +0x458 (1112)
    OptionButton* m_pRagdolls;          // +0x460 (1120)
    OptionButton* m_pAntiAliasing;      // +0x468 (1128)
    OptionButton* m_pTexFilter;         // +0x470 (1136)
    OptionButton* m_pSpotShadowDetail;  // +0x478 (1144)
    OptionButton* m_pDynamicShadows;    // +0x480 (1152)
    OptionButton* m_pAnisoFilter;       // +0x488 (1160)
    OptionButton* m_pAmbientOcclusion;  // +0x490 (1168)
    OptionButton* m_pBtn1176;           // +0x498 (1176)
    void* m_pFovSlider;                 // +0x4a0 (1184)
    u8 pad4a8[0x24];
    s32 m_nTable1228[15];               // +0x4cc (1228)
    s32 m_nTable1288[16];               // +0x508 (1288)
    u8 pad548[0x25c];
    bool m_bDirty;                      // +0x7a4 (1956)
};

struct StdString
{
    union
    {
        char buf[16];
        char* ptr;
    };
    u64 size;
    u64 capacity;
};

extern "C" s32 g_SplitScreenSlot_14D4DCF8C;
extern "C" ConVarValue* g_pConVar_1422B4BD8;
extern "C" IMaterialSystem* g_pMaterialSystem_14D40B378;
extern "C" ConVarValue* g_pConVar_142336F18;
extern "C" ConVarValue* g_pConVar_141988318;
extern "C" ConVarValue* g_pConVar_141872B18;
extern "C" const float g_LodThresholds_14131AB70[3];
extern "C" const u32 g_StreamBudgetThresholds_141306FB0[7];

extern "C" __declspec(noalias) void ConVarRef_Init_140925080(ConVarRef*, const char*);
extern "C" void SetSliderValue_14094DD90(void*, float, bool);
extern "C" void RefreshResolutions_1409AD2F0(VideoOptionsPanel*);
extern "C" void RefreshAspectRatios_1409AE910(VideoOptionsPanel*);
extern "C" s32 ParseInt_1411ADD80(const char*);
extern "C" u32 GetAdaptiveResTarget_140368780();
extern "C" StdString* StdString_Assign_1401E1300(StdString*, const char*, u64);
extern "C" __declspec(noreturn) void InvalidParam_1411BABF4();
extern "C" void SizedDelete_14117FCF0(void*, u64);
extern "C" void UpdateVSync_1409AC350(VideoOptionsPanel*, bool);

static FORCEINLINE float ConVarRef_GetFloat(const ConVarRef& ref)
{
    return ref.slots[g_SplitScreenSlot_14D4DCF8C].m_pConVarState->fValue;
}

static FORCEINLINE s32 ConVarRef_GetInt(const ConVarRef& ref)
{
    return ref.slots[g_SplitScreenSlot_14D4DCF8C].m_pConVarState->iValue;
}

} // namespace VideoOptionsRefresh

using namespace VideoOptionsRefresh;

// @decomp va=0x1409adc20 symbol=VideoOptionsPanel_Refresh_1409ADC20 status=cleaned name=sub_1409adc20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void VideoOptionsPanel_Refresh_1409ADC20(VideoOptionsPanel* self)
{
    ConVarRef cl_fovScale;
    ConVarRef_Init_140925080(&cl_fovScale, "cl_fovScale");
    ConVarRef colorblind_mode;
    ConVarRef_Init_140925080(&colorblind_mode, "colorblind_mode");

    SetSliderValue_14094DD90(self->m_pFovSlider, ConVarRef_GetFloat(cl_fovScale), true);
    self->m_pColorblind->Select(ConVarRef_GetInt(colorblind_mode));
    self->m_pBtn1064->Select(g_pConVar_1422B4BD8->iValue);

    IMaterialSystem* matSys = g_pMaterialSystem_14D40B378;
    self->m_bDirty = false;
    MaterialSystemConfig* cfg = matSys->methods->GetCurrentConfig(matSys);

    s32 displayMode;
    if (cfg->flags0 & 1)
    {
        if (cfg->flags0 & 2)
            displayMode = 2;
        else
            displayMode = 1;
    }
    else
    {
        displayMode = 0;
    }
    self->m_pDisplayMode->Select(displayMode);

    OptionButton* resBtn = self->m_pResolution;
    resBtn->selected = 0;
    resBtn->options.Clear();

    RefreshResolutions_1409AD2F0(self);
    RefreshAspectRatios_1409AE910(self);

    ConVarRef stream_memory;
    ConVarRef_Init_140925080(&stream_memory, "stream_memory");
    ConVarRef mat_mip_linear;
    ConVarRef_Init_140925080(&mat_mip_linear, "mat_mip_linear");
    ConVarRef mat_forceaniso;
    ConVarRef_Init_140925080(&mat_forceaniso, "mat_forceaniso");
    ConVarRef dlight_enable;
    ConVarRef_Init_140925080(&dlight_enable, "dlight_enable");
    ConVarRef shadow_enable;
    ConVarRef_Init_140925080(&shadow_enable, "shadow_enable");
    ConVarRef shadow_depth_dimen_min;
    ConVarRef_Init_140925080(&shadow_depth_dimen_min, "shadow_depth_dimen_min");
    ConVarRef shadow_depth_upres_factor_max;
    ConVarRef_Init_140925080(&shadow_depth_upres_factor_max, "shadow_depth_upres_factor_max");
    ConVarRef shadow_maxdynamic;
    ConVarRef_Init_140925080(&shadow_maxdynamic, "shadow_maxdynamic");
    ConVarRef particle_cpu_level;
    ConVarRef_Init_140925080(&particle_cpu_level, "particle_cpu_level");
    ConVarRef r_decals;
    ConVarRef_Init_140925080(&r_decals, "r_decals");
    ConVarRef r_createmodeldecals;
    ConVarRef_Init_140925080(&r_createmodeldecals, "r_createmodeldecals");
    ConVarRef cl_ragdoll_maxcount;
    ConVarRef_Init_140925080(&cl_ragdoll_maxcount, "cl_ragdoll_maxcount");
    ConVarRef cl_gib_allow;
    ConVarRef_Init_140925080(&cl_gib_allow, "cl_gib_allow");
    ConVarRef dvs_enable;
    ConVarRef_Init_140925080(&dvs_enable, "dvs_enable");
    ConVarRef cl_is_softened_locale;
    ConVarRef_Init_140925080(&cl_is_softened_locale, "cl_is_softened_locale");

    SetSliderValue_14094DD90(self->m_pBrightnessSlider, (cfg->gamma - 1.75f) / -1.5f, true);

    float lodVal = g_pConVar_142336F18->fValue;
    if (lodVal < 0.6f)
        lodVal = 0.6f;
    s32 lodIdx = 0;
    for (u64 i = 0; i < 3; ++i)
    {
        if (lodVal >= g_LodThresholds_14131AB70[i])
            lodIdx = static_cast<s32>(i);
    }
    self->m_pModelDetail->Select(lodIdx);

    u32 streamBudget = static_cast<u32>(ConVarRef_GetInt(stream_memory));
    s32 budgetIdx = 0;
    for (s32 i = 6; i >= 0; --i)
    {
        if (streamBudget >= g_StreamBudgetThresholds_141306FB0[i])
        {
            budgetIdx = i;
            break;
        }
    }
    self->m_pTextureBudget->Select(budgetIdx);

    s32 maxAa = self->m_pAntiAliasing->options.count - 1;
    s32 aaIdx = cfg->aaMode == 2 ? 1 : 0;
    self->m_pAntiAliasing->Select(aaIdx < maxAa ? aaIdx : maxAa);

    s32 filterIdx = 0;
    if (cfg->useFilter)
    {
        unsigned long bit;
        filterIdx = _BitScanReverse(&bit, cfg->texFilter >> 9) ? static_cast<s32>(bit) : -1;
    }
    s32 maxFilter = self->m_pTexFilter->options.count - 1;
    s32 val = filterIdx < 0 ? 0 : filterIdx;
    self->m_pTexFilter->Select(val < maxFilter ? val : maxFilter);

    s32 shadowIdx = 0;
    if (ConVarRef_GetInt(shadow_enable))
    {
        shadowIdx = 1;
        s32 dimen = ConVarRef_GetInt(shadow_depth_dimen_min);
        if (dimen > 256)
            shadowIdx = 3;
        else if (dimen > 128)
            shadowIdx = 2;
    }
    self->m_pSpotShadowDetail->Select(shadowIdx);

    self->m_pDynamicShadows->Select(ConVarRef_GetInt(shadow_maxdynamic) > 0 ? 1 : 0);
    self->m_pParticleDetail->Select(ConVarRef_GetInt(particle_cpu_level));

    s32 decalIdx = 0;
    if (ConVarRef_GetInt(r_decals) > 0)
    {
        decalIdx = 1;
        if (ConVarRef_GetInt(r_createmodeldecals))
            decalIdx = 2;
    }
    self->m_pImpactMarks->Select(decalIdx);

    s32 defaultRagdolls = ParseInt_1411ADD80(cl_ragdoll_maxcount.slots[0].m_pConVarState->parent->defaultValue);
    s32 slot = g_SplitScreenSlot_14D4DCF8C;
    s32 curRagdolls = cl_ragdoll_maxcount.slots[slot].m_pConVarState->iValue;
    s32 ragdollIdx = 0;
    if (curRagdolls >= defaultRagdolls / 2)
    {
        ragdollIdx = 1;
        if (curRagdolls >= defaultRagdolls && !cl_is_softened_locale.slots[slot].m_pConVarState->iValue && cl_gib_allow.slots[slot].m_pConVarState->iValue)
            ragdollIdx = 2;
    }
    OptionButton* ragdolls = self->m_pRagdolls;
    if (ragdolls->selected != ragdollIdx)
    {
        ragdolls->selected = ragdollIdx;
        for (int i = 0; i < 2; ++i)
        {
            auto listener = ragdolls->listeners[i];
            if (listener)
                listener->methods->Notify(listener, 3);
        }
        slot = g_SplitScreenSlot_14D4DCF8C;
    }

    switch (mat_forceaniso.slots[slot].m_pConVarState->iValue)
    {
    case 2:
        self->m_pAnisoFilter->Select(2);
        break;
    case 4:
        self->m_pAnisoFilter->Select(3);
        break;
    case 8:
        self->m_pAnisoFilter->Select(4);
        break;
    case 16:
        self->m_pAnisoFilter->Select(5);
        break;
    default:
        if (mat_mip_linear.slots[slot].m_pConVarState->iValue)
            self->m_pAnisoFilter->Select(1);
        else
            self->m_pAnisoFilter->Select(0);
        break;
    }

    self->m_pBtn1048->Select(self->m_nTable1228[cfg->field18]);

    ConVarRef ssao_enabled;
    ConVarRef_Init_140925080(&ssao_enabled, "ssao_enabled");
    if (ConVarRef_GetInt(ssao_enabled))
        self->m_pAmbientOcclusion->Select(3 - g_pConVar_141988318->iValue);
    else
        self->m_pAmbientOcclusion->Select(0);

    bool dvsOn;
    if (ConVarRef_GetInt(dvs_enable))
    {
        u32 target = GetAdaptiveResTarget_140368780();
        SetSliderValue_14094DD90(self->m_pAdaptiveResSlider, static_cast<float>(target), false);
        char numBuf[21];
        char* end = numBuf + 21;
        char* p = end;
        do
        {
            *--p = static_cast<char>(target % 10 + '0');
            target /= 10;
        } while (target);

        StdString str;
        str.buf[0] = '\0';
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&str.size), _mm_set_epi64x(15, 0));
        if (p != end)
            StdString_Assign_1401E1300(&str, p, static_cast<u64>(end - p));
        const char* cstr = str.capacity >= 16 ? str.ptr : str.buf;
        self->m_pAdaptiveResLabel->methods->SetText(self->m_pAdaptiveResLabel, cstr);
        u64 cap = str.capacity;
        if (cap >= 16)
        {
            void* ptr = str.ptr;
            u64 bytes = cap + 1;
            if (bytes >= 0x1000)
            {
                void* orig = reinterpret_cast<void**>(ptr)[-1];
                bytes += 39;
                u64 backShift = reinterpret_cast<u64>(ptr) - reinterpret_cast<u64>(orig);
                if (backShift < 8 || backShift > 39)
                    InvalidParam_1411BABF4();
                ptr = orig;
            }
            SizedDelete_14117FCF0(ptr, bytes);
        }
        dvsOn = true;
    }
    else
    {
        SetSliderValue_14094DD90(self->m_pAdaptiveResSlider, 0.0f, false);
        self->m_pAdaptiveResLabel->methods->SetText(self->m_pAdaptiveResLabel, "0");
        dvsOn = false;
    }
    UpdateVSync_1409AC350(self, dvsOn);

    self->m_pBtn1072->Select(self->m_nTable1288[cfg->field17]);
    self->m_pBtn1096->Select((cfg->flags0 >> 3) & 1);
    self->m_pBtn1176->Select((cfg->flags1 & 0xc) == 8 ? 1 : 0);

    if (g_pConVar_141872B18->iValue)
    {
        self->m_pBtn1008->methods->SetDisabled(self->m_pBtn1008, true);
        self->m_pResolution->methods->SetDisabled(self->m_pResolution, true);
    }
    else
    {
        self->m_pBtn1008->methods->SetDisabled(self->m_pBtn1008, false);
        self->m_pResolution->methods->SetDisabled(self->m_pResolution, false);
    }
}
