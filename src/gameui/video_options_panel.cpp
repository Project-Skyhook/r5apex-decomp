// @decomp-flags /GA
// VideoOptionsPanel constructor and control registration.
#include "tier0/memalloc.h"
#include <intrin.h>
#include "tier0/pointer_bits.h"
#include <string.h>

namespace VideoOptions
{

struct PanelMap
{
    u8 pad00[0x28];
    PanelMap* base;
    void* (*factory)();
};

struct AnimMap
{
    u8 pad00[0x20];
    AnimMap* base;
    void* (*factory)();
};

struct VarMap
{
    u8 pad00[0x28];
    VarMap* base;
    u8 pad30[0x40];
    void* (*factory)();
};

struct Handler
{
    void (*fn)();
    s32 adj;
    s32 vbptr;
    s32 vbase;
};

struct MessageEntry
{
    const char* name;       // +0x00
    s32 id;                 // +0x08
    Handler handler;        // +0x10 (0x18 bytes)
    s32 numParams;          // +0x28
    s32 param1Type;         // +0x2c
    const char* param1Name; // +0x30
    s32 param2Type;         // +0x38
    const char* param2Name; // +0x40
    s32 index1;             // +0x48
    s32 index2;             // +0x4c
    s32 flags;              // +0x50
    s32 pad54;              // +0x54
};

struct CUtlString
{
    char* ptr;
    u8 pad08[0x18];
};

struct SwitchOption
{
    CUtlString text;   // +0x00
    CUtlString value;  // +0x20
    u8 pad40[0x08];
};
static_assert(sizeof(SwitchOption) == 0x48, "SwitchOption size");

struct SwitchOptionList
{
    SwitchOption* data;
};

struct ControlVtbl
{
    u8 pad00[0xa08];
    void (*SetDisabled)(void*, bool);
};

struct SwitchControl
{
    ControlVtbl* vtbl;
    u8 pad08[0x48c];
    s32 m_nMaxVisible;        // +0x494
    u8 pad498[0xb0];
    SwitchOptionList options; // +0x548
};

struct MaterialSystemVtbl
{
    u8 pad00[0x128];
    bool (*SupportsSunShadow)(void*);      // +0x128
    s32 (*GetShadowQualityCap)(void*);     // +0x130
    u8 pad138[0x28];
    bool (*SupportsSpotShadows)(void*);    // +0x160
};
struct MaterialSystem { MaterialSystemVtbl* vtbl; };

struct DisplayInfoVtbl
{
    u8 pad00[0x138];
    void (*RegisterCallback138)(void*, void*);
    void (*RegisterCallback140)(void*, void*);
    u8 pad148[0x68];
    void (*GetMSAAMode)(void*, s32* outIndex, u8* outType, char* outName, s32 nameBufSize);
};
struct DisplayInfo { DisplayInfoVtbl* vtbl; };

struct KeyValues;
struct KeyValuesSystemVtbl
{
    void* v0;
    KeyValues* (*Alloc)(void*, u32);
    void* v2[8];
    s32 (*FindSymbol)(void*, s32*, const char*, bool);
};
struct KeyValuesSystem { KeyValuesSystemVtbl* vtbl; };

struct KeyValues
{
    u32 nameAndFlags; // +0x00
    u32 pad04;
    void* s8;         // +0x08
    void* s10;        // +0x10
    void* s18;        // +0x18
    u8 pad20[0x8];
    s32 type;         // +0x28
    u8 pad2c[0x4];
    void* p30;        // +0x30
    void* p38;        // +0x38
    void* p40;        // +0x40
};

struct VideoOptionsPanel
{
    void* vtbl;                         // +0x000
    u8 pad008[0x3e0];
    void* m_pSldBrightness;             // +0x3e8
    SwitchControl* m_pSwchResolution;   // +0x3f0
    SwitchControl* m_pSwchDisplayMode;  // +0x3f8
    SwitchControl* m_pSwchAspectRatio;  // +0x400
    SwitchControl* m_pSwchModelDetail;  // +0x408
    SwitchControl* m_pSwchTextureDetail;// +0x410
    SwitchControl* m_pSwchAntialiasing; // +0x418
    SwitchControl* m_pSwchColorBlind;   // +0x420
    SwitchControl* m_pSwchSprintCam;    // +0x428
    SwitchControl* m_pSwchVSync;        // +0x430
    void* m_pSldAdaptiveRes;            // +0x438
    void* m_pTextAdaptiveRes;           // +0x440
    SwitchControl* m_pSwchAdaptiveSS;   // +0x448
    SwitchControl* m_pSwchEffects;      // +0x450
    SwitchControl* m_pSwchImpactMarks;  // +0x458
    SwitchControl* m_pSwchRagdolls;     // +0x460
    SwitchControl* m_pSwchSunCoverage;  // +0x468
    SwitchControl* m_pSwchSunDetail;    // +0x470
    SwitchControl* m_pSwchSpotDetail;   // +0x478
    SwitchControl* m_pSwchDynSpot;      // +0x480
    SwitchControl* m_pSwchFiltering;    // +0x488
    SwitchControl* m_pSwchAO;           // +0x490
    SwitchControl* m_pSwchVolumetric;   // +0x498
    void* m_pSldFOV;                    // +0x4a0
    void* m_pTextFOV;                   // +0x4a8
    void* m_pLblTexWarn;                // +0x4b0
    s32 m_nAACount;                     // +0x4b8
    u8 m_AAModes[0x10];                 // +0x4bc
    s32 m_AAModeToIdx[13];              // +0x4cc .. +0x4ff
    u8 pad500[0x2a4];
    u16 m_w7a4;                         // +0x7a4
    u8 m_b7a6;                          // +0x7a6
    u8 m_b7a7;                          // +0x7a7
    u8 pad7a8;
    u8 m_b7a9;                          // +0x7a9
};

extern "C" DisplayInfo* g_pDisplay_14D40B378;
extern "C" MaterialSystem* g_pMatSys_14D40B340;
extern "C" VideoOptionsPanel* g_pActiveVidPanel_14D4E6D08;
extern "C" KeyValuesSystem g_KVSystem_141F105C0;

extern "C" void* g_Vtbl_1414902C8[];
extern "C" const char g_Empty_141324120[];

extern "C" bool g_GuardPanel_1696E9C7B;
extern "C" bool g_GuardAnim_1696E9C78;
extern "C" bool g_GuardVar_1696E9C9E;
extern "C" bool g_GuardMsg1_1696E9C93;
extern "C" bool g_GuardMsg2_1696E9C94;
extern "C" bool g_GuardMsg3_1696E9BC7;

extern "C" void* Factory_1409A9C50();
extern "C" void MsgFn1_140229224();
extern "C" void MsgFn2_140229278();
extern "C" void MsgFn3_140229230();
extern "C" void Callback_1409A9CB0();
extern "C" void Callback_1409A9D10();

extern "C" void BasePanel_Ctor_1409795D0(VideoOptionsPanel*, void*, const char*);
extern "C" void* GetPanelMaps_1404D4770();
extern "C" PanelMap* FindPanelMap_1404D4190(void*, const char*);
extern "C" void* GetAnimMaps_140489E10();
extern "C" AnimMap* FindAnimMap_140489AF0(void*, const char*);
extern "C" void* GetVarMaps_1404D4800();
extern "C" VarMap* FindVarMap_1404D4540(void*, const char*);
extern "C" void AddMessage_1402227B0(void*, const MessageEntry&);

extern "C" void* Slider_Ctor_14094D9B0(void*, void*, const char*);
extern "C" void* TextEntry_Ctor_1404EF2C0(void*, void*, const char*);
extern "C" SwitchControl* Switch_Ctor_140938BD0(void*, void*, const char*, const char*);
extern "C" void* Label_Ctor_1404AAA00(void*, void*, const char*, const char*);
extern "C" s32 SwitchList_Add_140950310(SwitchOptionList*);
extern "C" void UtlStr_Set_14047FA30(CUtlString*, const char*, size_t);
extern "C" void PopulateDisplayModes_1409AD2F0(VideoOptionsPanel*);
extern "C" KeyValues* KV_FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void KV_SetString_140474FD0(KeyValues*, const char*);
extern "C" void ApplySettings_1409ABE20(VideoOptionsPanel*, KeyValues*);

static FORCEINLINE void* MemAlloc(size_t sz)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538->AllocImpl(sz);
}

static FORCEINLINE void AddOption(SwitchControl* sw, const char* label)
{
    SwitchOptionList* list = &sw->options;
    s64 idx = SwitchList_Add_140950310(list);
    UtlStr_Set_14047FA30(&list->data[idx].text, label, strlen(label) + 1);
    UtlStr_Set_14047FA30(&list->data[idx].value, "", 1);
}

static FORCEINLINE void AddFirstOption(SwitchControl* sw, const char* label)
{
    SwitchOptionList* list = &sw->options;
    s64 idx = SwitchList_Add_140950310(list);
    UtlStr_Set_14047FA30(&list->data[idx].text, label, strlen(label) + 1);

    UtlStr_Set_14047FA30(&sw->options.data[idx].value, "", 1);
}

static FORCEINLINE void AddOptionWithValueOffset(SwitchControl* sw, const char* label)
{
    SwitchOptionList* list = &sw->options;
    s64 idx = SwitchList_Add_140950310(list);
    UtlStr_Set_14047FA30(&list->data[idx].text, label, strlen(label) + 1);
    const size_t byteOffset = idx * sizeof(SwitchOption);
    const size_t valueOffset = byteOffset + offsetof(SwitchOption, value);
    u64 address;
    _addcarry_u64(0, valueOffset, reinterpret_cast<u64>(list->data), &address);
    UtlStr_Set_14047FA30(reinterpret_cast<CUtlString*>(address), "", 1);
}

static FORCEINLINE void AddOptionWithResolvedList(SwitchControl* sw, const char* label)
{
    SwitchOptionList* list = &sw->options;
    s64 idx = SwitchList_Add_140950310(list);
    UtlStr_Set_14047FA30(&list->data[idx].text, label, strlen(label) + 1);
    UtlStr_Set_14047FA30(&PointerOps::ThroughSimd(list)->data[idx].value, "", 1);
}

static FORCEINLINE void AddDynamicOption(SwitchControl* sw, const char* label)
{
    SwitchOptionList* list = &sw->options;
    int idx = SwitchList_Add_140950310(list);
    CUtlString* text = PointerOps::ThroughCarry(&list->data[idx].text);
    size_t n = strlen(label);
    UtlStr_Set_14047FA30(text, label, n + 1);
    UtlStr_Set_14047FA30(&list->data[idx].value, "", 1);
}

static FORCEINLINE void SetKV(KeyValues* kv, const char* key, const char* val)
{
    KeyValues* sub = KV_FindKey_1404744E0(kv, key, true);
    if (sub)
        KV_SetString_140474FD0(sub, val);
}

} // namespace VideoOptions
using namespace VideoOptions;

// @decomp va=0x1409a9d30 symbol=VideoOptionsPanel_Ctor_1409A9D30 status=cleaned name=VideoOptionsPanel::VideoOptionsPanel subsys=hud_and_rui
extern "C" DECOMP_NOINLINE VideoOptionsPanel* VideoOptionsPanel_Ctor_1409A9D30(VideoOptionsPanel* __restrict self, void* parent, const char* name)
{
    BasePanel_Ctor_1409795D0(self, parent, name);
    self->vtbl = g_Vtbl_1414902C8;

    if (!g_GuardPanel_1696E9C7B)
    {
        g_GuardPanel_1696E9C7B = 1;
        PanelMap* m = FindPanelMap_1404D4190(GetPanelMaps_1404D4770(), "VideoOptionsPanel");
        m->factory = Factory_1409A9C50;
        m->base = FindPanelMap_1404D4190(GetPanelMaps_1404D4770(), "CNestedPanel");
    }
    if (!g_GuardAnim_1696E9C78)
    {
        g_GuardAnim_1696E9C78 = 1;
        AnimMap* m = FindAnimMap_140489AF0(GetAnimMaps_140489E10(), "VideoOptionsPanel");
        m->factory = Factory_1409A9C50;
        m->base = FindAnimMap_140489AF0(GetAnimMaps_140489E10(), "CNestedPanel");
    }
    if (!g_GuardVar_1696E9C9E)
    {
        g_GuardVar_1696E9C9E = 1;
        VarMap* m = FindVarMap_1404D4540(GetVarMaps_1404D4800(), "VideoOptionsPanel");
        m->factory = Factory_1409A9C50;
        m->base = FindVarMap_1404D4540(GetVarMaps_1404D4800(), "CNestedPanel");
    }
    if (!g_GuardMsg1_1696E9C93)
    {
        g_GuardMsg1_1696E9C93 = 1;
        Handler h = { MsgFn1_140229224, 0, 0, 0 };
        PanelMap* m = FindPanelMap_1404D4190(GetPanelMaps_1404D4770(), "VideoOptionsPanel");
        alignas(16) MessageEntry e;
        e.name = "ControlModified";
        e.handler = h;
        e.numParams = 0;
        e.param1Type = 0;
        e.param1Name = nullptr;
        e.param2Type = 0;
        e.param2Name = nullptr;
        e.index1 = 0;
        e.index2 = 0;
        e.flags = 0;
        AddMessage_1402227B0(m, e);
    }
    if (!g_GuardMsg2_1696E9C94)
    {
        g_GuardMsg2_1696E9C94 = 1;
        Handler h = { MsgFn2_140229278, 0, 0, 0 };
        PanelMap* m = FindPanelMap_1404D4190(GetPanelMaps_1404D4770(), "VideoOptionsPanel");
        alignas(16) MessageEntry e;
        e.name = "TextChanged";
        e.handler = h;
        e.numParams = 2;
        e.param1Type = 5;
        e.param1Name = "panel";
        e.param2Type = 1;
        e.param2Name = "text";
        e.index1 = 0;
        e.index2 = 0;
        e.flags = 0;
        AddMessage_1402227B0(m, e);
    }
    if (!g_GuardMsg3_1696E9BC7)
    {
        g_GuardMsg3_1696E9BC7 = 1;
        Handler h = { MsgFn3_140229230, 0, 0, 0 };
        PanelMap* m = FindPanelMap_1404D4190(GetPanelMaps_1404D4770(), "VideoOptionsPanel");
        alignas(16) MessageEntry e;
        e.name = "LaunchBenchmark";
        e.handler = h;
        e.numParams = 0;
        e.param1Type = 0;
        e.param1Name = nullptr;
        e.param2Type = 0;
        e.param2Name = nullptr;
        e.index1 = 0;
        e.index2 = 0;
        e.flags = 0;
        AddMessage_1402227B0(m, e);
    }

    self->m_w7a4 = 0;
    self->m_b7a9 = 0;
    void* p = MemAlloc(0x368);
    self->m_pSldFOV = p ? Slider_Ctor_14094D9B0(p, self, "SldFOV") : nullptr;

    p = MemAlloc(0x768);
    self->m_pTextFOV = p ? TextEntry_Ctor_1404EF2C0(p, self, "TextEntrySldFOV") : nullptr;
    self->m_b7a7 = 0;

    p = MemAlloc(0x770);
    self->m_pSwchColorBlind = p ? Switch_Ctor_140938BD0(p, self, "SwchColorBlindMode", g_Empty_141324120) : nullptr;
    AddOption(self->m_pSwchColorBlind, "#SETTING_OFF");
    AddOption(self->m_pSwchColorBlind, "#SETTING_PROTANOPIA");
    AddOption(self->m_pSwchColorBlind, "#SETTING_DEUTERANOPIA");
    AddOption(self->m_pSwchColorBlind, "#SETTING_TRITANOPIA");

    p = MemAlloc(0x770);
    self->m_pSwchSprintCam = p ? Switch_Ctor_140938BD0(p, self, "SwchSprintCameraSmoothing", g_Empty_141324120) : nullptr;
    AddOption(self->m_pSwchSprintCam, "#SETTING_NORMAL");
    AddOption(self->m_pSwchSprintCam, "#SETTING_MINIMAL");

    p = MemAlloc(0x368);
    self->m_pSldBrightness = p ? Slider_Ctor_14094D9B0(p, self, "SldBrightness") : nullptr;

    p = MemAlloc(0x770);
    self->m_pSwchDisplayMode = p ? Switch_Ctor_140938BD0(p, self, "SwchDisplayMode", g_Empty_141324120) : nullptr;
    AddOption(self->m_pSwchDisplayMode, "#GameUI_Fullscreen");
    AddOption(self->m_pSwchDisplayMode, "#GameUI_Windowed");
    AddOption(self->m_pSwchDisplayMode, "#GameUI_BorderlessWindow");

    p = MemAlloc(0x770);
    self->m_pSwchResolution = p ? Switch_Ctor_140938BD0(p, self, "SwchResolution", g_Empty_141324120) : nullptr;

    p = MemAlloc(0x770);
    if (p)
        self->m_pSwchAspectRatio = Switch_Ctor_140938BD0(p, self, "SwchAspectRatio", g_Empty_141324120);
    else
        self->m_pSwchAspectRatio = nullptr;
    self->m_pSwchAspectRatio->m_nMaxVisible = 3;

    PopulateDisplayModes_1409AD2F0(self);

    p = MemAlloc(0x318);
    self->m_pLblTexWarn = p ? Label_Ctor_1404AAA00(p, self, "LblTextureStreamWarning", g_Empty_141324120) : nullptr;

    p = MemAlloc(0x770);
    self->m_pSwchModelDetail = p ? Switch_Ctor_140938BD0(p, self, "SwchModelDetail", g_Empty_141324120) : nullptr;
    AddFirstOption(self->m_pSwchModelDetail, "#gameui_low");
    AddOption(self->m_pSwchModelDetail, "#gameui_medium");
    AddOption(self->m_pSwchModelDetail, "#gameui_high");

    p = MemAlloc(0x770);
    self->m_pSwchTextureDetail = p ? Switch_Ctor_140938BD0(p, self, "SwchTextureDetail", g_Empty_141324120) : nullptr;
    AddOption(self->m_pSwchTextureDetail, "#setting_none");
    AddOption(self->m_pSwchTextureDetail, "#setting_texture_stream_budget_very_low");
    AddOption(self->m_pSwchTextureDetail, "#setting_texture_stream_budget_low");
    AddOption(self->m_pSwchTextureDetail, "#setting_texture_stream_budget_medium");
    AddOption(self->m_pSwchTextureDetail, "#setting_texture_stream_budget_high");
    AddOption(self->m_pSwchTextureDetail, "#setting_texture_stream_budget_very_high");
    AddOption(self->m_pSwchTextureDetail, "#setting_texture_stream_budget_insane");

    self->m_nAACount = 0;
    p = MemAlloc(0x770);
    self->m_pSwchAntialiasing = p ? Switch_Ctor_140938BD0(p, self, "SwchAntialiasing", g_Empty_141324120) : nullptr;
    for (s32 i = 0; i < 13; i++)
        self->m_AAModeToIdx[i] = 0;

    char aaName[32];
    u8 aaType;
    s32 aaIdx = 0;
    for (s32 i = 0; i < 13; i++)
    {
        g_pDisplay_14D40B378->vtbl->GetMSAAMode(g_pDisplay_14D40B378, &aaIdx, &aaType, aaName, 32);
        if (aaIdx < 0)
            break;
        if (aaType == 0 || aaType == 12)
        {
            AddDynamicOption(self->m_pSwchAntialiasing, aaName);
            self->m_AAModes[self->m_nAACount] = aaType;
            self->m_AAModeToIdx[aaType] = self->m_nAACount;
            self->m_nAACount++;
        }
    }
    self->m_pSwchAntialiasing->vtbl->SetDisabled(self->m_pSwchAntialiasing, false);

    p = MemAlloc(0x770);
    self->m_pSwchFiltering = p ? Switch_Ctor_140938BD0(p, self, "SwchFilteringMode", g_Empty_141324120) : nullptr;
    AddOptionWithValueOffset(self->m_pSwchFiltering, "#GameUI_Bilinear");
    AddOption(self->m_pSwchFiltering, "#GameUI_Trilinear");
    AddOption(self->m_pSwchFiltering, "#GameUI_Anisotropic2X");
    AddOption(self->m_pSwchFiltering, "#GameUI_Anisotropic4X");
    AddOption(self->m_pSwchFiltering, "#GameUI_Anisotropic8X");
    AddOption(self->m_pSwchFiltering, "#GameUI_Anisotropic16X");

    p = MemAlloc(0x770);
    self->m_pSwchEffects = p ? Switch_Ctor_140938BD0(p, self, "SwchEffectsDetail", g_Empty_141324120) : nullptr;
    AddOption(self->m_pSwchEffects, "#gameui_low");
    AddOption(self->m_pSwchEffects, "#gameui_medium");
    AddOption(self->m_pSwchEffects, "#gameui_high");

    p = MemAlloc(0x770);
    self->m_pSwchAO = p ? Switch_Ctor_140938BD0(p, self, "SwchAmbientOcclusionQuality", g_Empty_141324120) : nullptr;
    AddOption(self->m_pSwchAO, "#gameui_disabled");
    AddOption(self->m_pSwchAO, "#gameui_low");
    AddOption(self->m_pSwchAO, "#gameui_medium");
    AddOption(self->m_pSwchAO, "#gameui_high");

    p = MemAlloc(0x770);
    self->m_pSwchImpactMarks = p ? Switch_Ctor_140938BD0(p, self, "SwchImpactMarks", g_Empty_141324120) : nullptr;
    AddOptionWithResolvedList(self->m_pSwchImpactMarks, "#gameui_disabled");
    AddOption(self->m_pSwchImpactMarks, "#gameui_low");
    AddOption(self->m_pSwchImpactMarks, "#gameui_high");

    p = MemAlloc(0x770);
    self->m_pSwchRagdolls = p ? Switch_Ctor_140938BD0(p, self, "SwchRagdolls", g_Empty_141324120) : nullptr;
    AddOptionWithResolvedList(self->m_pSwchRagdolls, "#gameui_low");
    AddOption(self->m_pSwchRagdolls, "#gameui_medium");
    AddOption(self->m_pSwchRagdolls, "#gameui_high");

    p = MemAlloc(0x770);
    self->m_pSwchSunCoverage = p ? Switch_Ctor_140938BD0(p, self, "SwchSunShadowCoverage", g_Empty_141324120) : nullptr;
    if (g_pMatSys_14D40B340->vtbl->SupportsSunShadow(g_pMatSys_14D40B340))
    {
        AddOption(self->m_pSwchSunCoverage, "#gameui_low");
        AddOption(self->m_pSwchSunCoverage, "#gameui_high");
    }
    else
    {
        self->m_pSwchSunCoverage->vtbl->SetDisabled(self->m_pSwchSunCoverage, true);
    }

    p = MemAlloc(0x770);
    self->m_pSwchSunDetail = p ? Switch_Ctor_140938BD0(p, self, "SwchSunShadowDetail", g_Empty_141324120) : nullptr;
    if (g_pMatSys_14D40B340->vtbl->SupportsSunShadow(g_pMatSys_14D40B340))
    {
        AddOption(self->m_pSwchSunDetail, "#gameui_low");
        if (g_pMatSys_14D40B340->vtbl->GetShadowQualityCap(g_pMatSys_14D40B340) >= 1)
            AddOption(self->m_pSwchSunDetail, "#gameui_high");
    }
    else
    {
        self->m_pSwchSunDetail->vtbl->SetDisabled(self->m_pSwchSunDetail, true);
    }

    bool spotOk = g_pMatSys_14D40B340->vtbl->SupportsSpotShadows(g_pMatSys_14D40B340);

    p = MemAlloc(0x770);
    self->m_pSwchSpotDetail = p ? Switch_Ctor_140938BD0(p, self, "SwchSpotShadowDetail", g_Empty_141324120) : nullptr;
    AddFirstOption(self->m_pSwchSpotDetail, "#gameui_disabled");
    if (spotOk)
    {
        AddFirstOption(self->m_pSwchSpotDetail, "#gameui_low");
        AddOption(self->m_pSwchSpotDetail, "#gameui_high");
        AddOption(self->m_pSwchSpotDetail, "#gameui_ultra");
    }
    else
    {
        self->m_pSwchSpotDetail->vtbl->SetDisabled(self->m_pSwchSpotDetail, true);
    }

    p = MemAlloc(0x770);
    self->m_pSwchDynSpot = p ? Switch_Ctor_140938BD0(p, self, "SwchDynamicSpotShadows", g_Empty_141324120) : nullptr;
    AddOption(self->m_pSwchDynSpot, "#gameui_disabled");
    if (spotOk)
    {
        AddOption(self->m_pSwchDynSpot, "#gameui_enabled");
    }
    else
    {
        self->m_pSwchDynSpot->vtbl->SetDisabled(self->m_pSwchDynSpot, true);
    }

    p = MemAlloc(0x770);
    self->m_pSwchVSync = p ? Switch_Ctor_140938BD0(p, self, "SwchVSync", g_Empty_141324120) : nullptr;

    p = MemAlloc(0x368);
    self->m_pSldAdaptiveRes = p ? Slider_Ctor_14094D9B0(p, self, "SldAdaptiveRes") : nullptr;

    p = MemAlloc(0x768);
    self->m_pTextAdaptiveRes = p ? TextEntry_Ctor_1404EF2C0(p, self, "TextEntryAdaptiveRes") : nullptr;
    self->m_b7a6 = 0;
    p = MemAlloc(0x770);
    self->m_pSwchAdaptiveSS = p ? Switch_Ctor_140938BD0(p, self, "SwchAdaptiveSupersample", g_Empty_141324120) : nullptr;
    AddOptionWithValueOffset(self->m_pSwchAdaptiveSS, "#gameui_disabled");
    AddOption(self->m_pSwchAdaptiveSS, "#gameui_enabled");

    p = MemAlloc(0x770);
    self->m_pSwchVolumetric = p ? Switch_Ctor_140938BD0(p, self, "SwchVolumetricLighting", g_Empty_141324120) : nullptr;
    AddOptionWithValueOffset(self->m_pSwchVolumetric, "#gameui_disabled");
    AddOption(self->m_pSwchVolumetric, "#gameui_enabled");

    g_pActiveVidPanel_14D4E6D08 = self;
    g_pDisplay_14D40B378->vtbl->RegisterCallback140(g_pDisplay_14D40B378, Callback_1409A9CB0);
    g_pDisplay_14D40B378->vtbl->RegisterCallback138(g_pDisplay_14D40B378, Callback_1409A9D10);

    KeyValues* kv = g_KVSystem_141F105C0.vtbl->Alloc(&g_KVSystem_141F105C0, 0x50);
    if (kv)
    {
        kv->nameAndFlags &= 0xff000000u;
        kv->nameAndFlags &= 0x00ffffffu;
        kv->type = 0;
        kv->p38 = nullptr;
        kv->p30 = nullptr;
        kv->p40 = nullptr;
        kv->s8 = nullptr;
        kv->s10 = nullptr;
        kv->s18 = nullptr;
        s32 sym = -1;
        s32 found = g_KVSystem_141F105C0.vtbl->FindSymbol(&g_KVSystem_141F105C0, &sym, "VideoOptionsPanelSettings.res", true);
        kv->nameAndFlags = (kv->nameAndFlags & 0xff000000u) | (sym & 0xffffffu);
        ((u8*)kv)[3] = (u8)found;
        *(u16*)((u8*)kv + 0x2a) = (u16)(found >> 8);
    }
    else
    {
        kv = nullptr;
    }
    SetKV(kv, "xpos", "320");
    SetKV(kv, "ypos", "64");
    SetKV(kv, "wide", "f0");
    SetKV(kv, "tall", "f0");
    ApplySettings_1409ABE20(self, kv);
    return self;
}
