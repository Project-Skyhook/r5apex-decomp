// @decomp-ltcg
#include "tier0/memalloc.h"
#include "tier0/platform.h"
#include "tier1/stricmp.h"
#include <cstring>
#include <intrin.h>

namespace BaseModHybridButtonApply
{

struct Color
{
    u8 r, g, b, a;
    FORCEINLINE Color() {}
    FORCEINLINE Color(u8 _r, u8 _g, u8 _b, u8 _a) : r(_r), g(_g), b(_b), a(_a) {}
};

struct KeyValues
{
    u8 pad0[3];
    u8 keyNameLow;           // +0x03
    u8 pad4[4];
    const char* strValue;    // +0x08
    const wchar_t* wstrVal;  // +0x10
    s32 iValue;              // +0x18
    u8 pad1c[0xc];
    s8 dataType;             // +0x28
    u8 pad29;
    u16 keyNameHigh;         // +0x2a
    u8 pad2c[4];
    KeyValues* peer;         // +0x30
    KeyValues* sub;          // +0x38
};

struct KeyValuesSystem
{
    struct Methods
    {
        void* pad[4];
        const char* (*GetStringForSymbol)(KeyValuesSystem*, int);
    }* methods;
};

struct IScheme
{
    struct Methods
    {
        void* pad0;
        const char* (*GetResourceString)(IScheme*, const char*);           // +0x08
        void* pad10[3];
        Color* (*GetColor)(IScheme*, Color*, const char*, Color);          // +0x28
    }* methods;

    FORCEINLINE Color GetColor(const char* name, Color defaultColor)
    {
        Color out;
        return *methods->GetColor(this, &out, name, defaultColor);
    }
};

struct ISchemeManager
{
    struct Methods
    {
        void* pad00[9];
        IScheme* (*GetIScheme)(ISchemeManager*, u32);                      // +0x48
        void* pad50;
        s32 (*GetProportionalScaledValue)(ISchemeManager*, s32);           // +0x58
    }* methods;
};

struct ISurface
{
    struct Methods
    {
        void* pad00[0x130 / 8];
        s32 (*FindTextureId)(ISurface*, const char*);                      // +0x130
        void* pad138;
        void (*DrawSetTextureFile)(ISurface*, s32, const char*, s32, bool);// +0x140
        void* pad148[11];
        s32 (*CreateNewTextureID)(ISurface*, bool);                        // +0x1a0
        void* pad1a8[0x500 / 8 - 0x1a8 / 8];
        u16 (*FindRuiFont)(ISurface*, const char*);                        // +0x500
    }* methods;
};

struct IVGuiPanel;
struct Panel;

struct IVGuiPanelVtbl
{
    u8 pad00[0x18];
    void (*GetPos)(IVGuiPanel*, u64, s32*, s32*);                          // +0x18
    u8 pad20[0x38];
    void (*SetSize)(IVGuiPanel*, u64, s32, s32);                           // +0x58
    void (*GetSize)(IVGuiPanel*, u64, s32*, s32*);                         // +0x60
    u8 pad68[0xa0];
    s32 (*GetChildCount)(IVGuiPanel*, u64);                                // +0x108
    u64 (*GetChild)(IVGuiPanel*, u64, s32);                                // +0x110
    u8 pad118[0x158];
    Panel* (*Client)(IVGuiPanel*, u64, const char*);                       // +0x270
};

struct IVGuiPanel
{
    IVGuiPanelVtbl* vtbl;
};

struct Panel
{
    virtual u64 GetVPanel() = 0;
    virtual void _pad_8() = 0;
    virtual void _pad_10() = 0;
    virtual void _pad_18() = 0;
    virtual void _pad_20() = 0;
    virtual void _pad_28() = 0;
    virtual void _pad_30() = 0;
    virtual void _pad_38() = 0;
    virtual void _pad_40() = 0;
    virtual void _pad_48() = 0;
    virtual void _pad_50() = 0;
    virtual void _pad_58() = 0;
    virtual void _pad_60() = 0;
    virtual void _pad_68() = 0;
    virtual void _pad_70() = 0;
    virtual void _pad_78() = 0;
    virtual void _pad_80() = 0;
    virtual void _pad_88() = 0;
    virtual void _pad_90() = 0;
    virtual void _pad_98() = 0;
    virtual void _pad_a0() = 0;
    virtual void _pad_a8() = 0;
    virtual void _pad_b0() = 0;
    virtual void _pad_b8() = 0;
    virtual const char* GetName() = 0;
    virtual void _pad_c8() = 0;
    virtual u32 GetScheme() = 0;
    virtual void _pad_d8() = 0;
    virtual void _pad_e0() = 0;
    virtual void _pad_e8() = 0;
    virtual void _pad_f0() = 0;
    virtual void _pad_f8() = 0;
    virtual void _pad_100() = 0;
    virtual void _pad_108() = 0;
    virtual void _pad_110() = 0;
    virtual void _pad_118() = 0;
    virtual void _pad_120() = 0;
    virtual void _pad_128() = 0;
    virtual void _pad_130() = 0;
    virtual void _pad_138() = 0;
    virtual void _pad_140() = 0;
    virtual void _pad_148() = 0;
    virtual void _pad_150() = 0;
    virtual void _pad_158() = 0;
    virtual void _pad_160() = 0;
    virtual void _pad_168() = 0;
    virtual void _pad_170() = 0;
    virtual void _pad_178() = 0;
    virtual void _pad_180() = 0;
    virtual void _pad_188() = 0;
    virtual void _pad_190() = 0;
    virtual void _pad_198() = 0;
    virtual void _pad_1a0() = 0;
    virtual void _pad_1a8() = 0;
    virtual void AddActionSignalTarget(Panel* target) = 0;
    virtual void _pad_1b8() = 0;
    virtual void _pad_1c0() = 0;
    virtual void _pad_1c8() = 0;
    virtual void _pad_1d0() = 0;
    virtual void _pad_1d8() = 0;
    virtual void _pad_1e0() = 0;
    virtual void _pad_1e8() = 0;
    virtual void _pad_1f0() = 0;
    virtual bool IsEnabled() = 0;
    virtual void _pad_200() = 0;
    virtual void _pad_208() = 0;
    virtual void _pad_210() = 0;
    virtual void _pad_218() = 0;
    virtual void _pad_220() = 0;
    virtual void _pad_228() = 0;
    virtual void _pad_230() = 0;
    virtual void _pad_238() = 0;
    virtual void _pad_240() = 0;
    virtual void _pad_248() = 0;
    virtual void _pad_250() = 0;
    virtual void _pad_258() = 0;
    virtual void _pad_260() = 0;
    virtual void _pad_268() = 0;
    virtual void _pad_270() = 0;
    virtual void _pad_278() = 0;
    virtual void _pad_280() = 0;
    virtual void _pad_288() = 0;
    virtual void _pad_290() = 0;
    virtual void _pad_298() = 0;
    virtual void _pad_2a0() = 0;
    virtual void _pad_2a8() = 0;
    virtual void _pad_2b0() = 0;
    virtual void _pad_2b8() = 0;
    virtual void _pad_2c0() = 0;
    virtual void _pad_2c8() = 0;
    virtual void _pad_2d0() = 0;
    virtual void _pad_2d8() = 0;
    virtual Color GetSchemeColor(const char* name, IScheme* scheme) = 0;
    virtual Color GetSchemeColor(const char* name, Color defaultColor, IScheme* scheme) = 0;
    virtual void _pad_2f0() = 0;
    virtual void _pad_2f8() = 0;
    virtual void _pad_300() = 0;
    virtual void _pad_308() = 0;
    virtual void _pad_310() = 0;
    virtual void _pad_318() = 0;
    virtual void _pad_320() = 0;
    virtual void _pad_328() = 0;
    virtual void _pad_330() = 0;
    virtual void _pad_338() = 0;
    virtual void _pad_340() = 0;
    virtual void _pad_348() = 0;
    virtual void _pad_350() = 0;
    virtual void _pad_358() = 0;
    virtual void _pad_360() = 0;
    virtual void _pad_368() = 0;
    virtual void _pad_370() = 0;
    virtual void _pad_378() = 0;
    virtual void _pad_380() = 0;
    virtual void _pad_388() = 0;
    virtual void _pad_390() = 0;
    virtual void _pad_398() = 0;
    virtual void _pad_3a0() = 0;
    virtual void _pad_3a8() = 0;
    virtual void _pad_3b0() = 0;
    virtual void _pad_3b8() = 0;
    virtual void _pad_3c0() = 0;
    virtual void _pad_3c8() = 0;
    virtual void _pad_3d0() = 0;
    virtual void _pad_3d8() = 0;
    virtual void _pad_3e0() = 0;
    virtual void _pad_3e8() = 0;
    virtual void _pad_3f0() = 0;
    virtual void _pad_3f8() = 0;
    virtual void _pad_400() = 0;
    virtual void _pad_408() = 0;
    virtual void _pad_410() = 0;
    virtual void _pad_418() = 0;
    virtual void _pad_420() = 0;
    virtual void _pad_428() = 0;
    virtual void _pad_430() = 0;
    virtual void _pad_438() = 0;
    virtual void _pad_440() = 0;
    virtual void _pad_448() = 0;
    virtual void _pad_450() = 0;
    virtual void _pad_458() = 0;
    virtual void _pad_460() = 0;
    virtual void _pad_468() = 0;
    virtual void _pad_470() = 0;
    virtual void _pad_478() = 0;
    virtual void _pad_480() = 0;
    virtual void _pad_488() = 0;
    virtual void _pad_490() = 0;
    virtual void _pad_498() = 0;
    virtual void _pad_4a0() = 0;
    virtual void _pad_4a8() = 0;
    virtual void _pad_4b0() = 0;
    virtual void _pad_4b8() = 0;
    virtual void _pad_4c0() = 0;
    virtual void _pad_4c8() = 0;
    virtual void _pad_4d0() = 0;
    virtual void _pad_4d8() = 0;
    virtual void _pad_4e0() = 0;
    virtual void _pad_4e8() = 0;
    virtual void _pad_4f0() = 0;
    virtual void _pad_4f8() = 0;
    virtual void _pad_500() = 0;
    virtual void _pad_508() = 0;
    virtual void _pad_510() = 0;
    virtual void _pad_518() = 0;
    virtual void _pad_520() = 0;
    virtual void _pad_528() = 0;
    virtual void _pad_530() = 0;
    virtual void _pad_538() = 0;
    virtual void _pad_540() = 0;
    virtual void _pad_548() = 0;
    virtual void _pad_550() = 0;
    virtual void _pad_558() = 0;
    virtual void _pad_560() = 0;
    virtual void _pad_568() = 0;
    virtual void _pad_570() = 0;
    virtual void _pad_578() = 0;
    virtual void _pad_580() = 0;
    virtual void _pad_588() = 0;
    virtual void _pad_590() = 0;
    virtual void _pad_598() = 0;
    virtual void _pad_5a0() = 0;
    virtual void _pad_5a8() = 0;
    virtual void _pad_5b0() = 0;
    virtual void _pad_5b8() = 0;
    virtual void _pad_5c0() = 0;
    virtual void _pad_5c8() = 0;
    virtual void _pad_5d0() = 0;
    virtual void RequestFocus() = 0;
    virtual void _pad_5e0() = 0;
    virtual void _pad_5e8() = 0;
    virtual void _pad_5f0() = 0;
    virtual void _pad_5f8() = 0;
    virtual void _pad_600() = 0;
    virtual void _pad_608() = 0;
    virtual void _pad_610() = 0;
    virtual void _pad_618() = 0;
    virtual void _pad_620() = 0;
    virtual void _pad_628() = 0;
    virtual void _pad_630() = 0;
    virtual void _pad_638() = 0;
    virtual void _pad_640() = 0;
    virtual void _pad_648() = 0;
    virtual void _pad_650() = 0;
    virtual void _pad_658() = 0;
    virtual void _pad_660() = 0;
    virtual void _pad_668() = 0;
    virtual void _pad_670() = 0;
    virtual void _pad_678() = 0;
    virtual void _pad_680() = 0;
    virtual void _pad_688() = 0;
    virtual void _pad_690() = 0;
    virtual void _pad_698() = 0;
    virtual void _pad_6a0() = 0;
    virtual void _pad_6a8() = 0;
    virtual void _pad_6b0() = 0;
    virtual void _pad_6b8() = 0;
    virtual void _pad_6c0() = 0;
    virtual void _pad_6c8() = 0;
    virtual void _pad_6d0() = 0;
    virtual void _pad_6d8() = 0;
    virtual void _pad_6e0() = 0;
    virtual void _pad_6e8() = 0;
    virtual void _pad_6f0() = 0;
    virtual void _pad_6f8() = 0;
    virtual void _pad_700() = 0;
    virtual void _pad_708() = 0;
    virtual void _pad_710() = 0;
    virtual void _pad_718() = 0;
    virtual void _pad_720() = 0;
    virtual void _pad_728() = 0;
    virtual void _pad_730() = 0;
    virtual void _pad_738() = 0;
    virtual void _pad_740() = 0;
    virtual void _pad_748() = 0;
    virtual void _pad_750() = 0;
    virtual void _pad_758() = 0;
    virtual void _pad_760() = 0;
    virtual void _pad_768() = 0;
    virtual void _pad_770() = 0;
    virtual void _pad_778() = 0;
    virtual void _pad_780() = 0;
    virtual void _pad_788() = 0;
    virtual void _pad_790() = 0;
    virtual void _pad_798() = 0;
    virtual void _pad_7a0() = 0;
    virtual void _pad_7a8() = 0;
    virtual void _pad_7b0() = 0;
    virtual void _pad_7b8() = 0;
    virtual void _pad_7c0() = 0;
    virtual void _pad_7c8() = 0;
    virtual void _pad_7d0() = 0;
    virtual void _pad_7d8() = 0;
    virtual void _pad_7e0() = 0;
    virtual void _pad_7e8() = 0;
    virtual void _pad_7f0() = 0;
    virtual void _pad_7f8() = 0;
    virtual void _pad_800() = 0;
    virtual void _pad_808() = 0;
    virtual void _pad_810() = 0;
    virtual void _pad_818() = 0;
    virtual void _pad_820() = 0;
    virtual void _pad_828() = 0;
    virtual void _pad_830() = 0;
    virtual void _pad_838() = 0;
    virtual void _pad_840() = 0;
    virtual void _pad_848() = 0;
    virtual void _pad_850() = 0;
    virtual void _pad_858() = 0;
    virtual void _pad_860() = 0;
    virtual void _pad_868() = 0;
    virtual void _pad_870() = 0;
    virtual void _pad_878() = 0;
    virtual void _pad_880() = 0;
    virtual void _pad_888() = 0;
    virtual void _pad_890() = 0;
    virtual void _pad_898() = 0;
    virtual void _pad_8a0() = 0;
    virtual void _pad_8a8() = 0;
    virtual void _pad_8b0() = 0;
    virtual void _pad_8b8() = 0;
    virtual void _pad_8c0() = 0;
    virtual void _pad_8c8() = 0;
    virtual void _pad_8d0() = 0;
    virtual void _pad_8d8() = 0;
    virtual void _pad_8e0() = 0;
    virtual void _pad_8e8() = 0;
    virtual void _pad_8f0() = 0;
    virtual void _pad_8f8() = 0;
    virtual void _pad_900() = 0;
    virtual void _pad_908() = 0;
    virtual void _pad_910() = 0;
    virtual void _pad_918() = 0;
    virtual void _pad_920() = 0;
    virtual void _pad_928() = 0;
    virtual void _pad_930() = 0;
    virtual void _pad_938() = 0;
    virtual void _pad_940() = 0;
    virtual void _pad_948() = 0;
    virtual void _pad_950() = 0;
    virtual void SetActivationType(s32 type) = 0;
};

struct UtlString
{
    char* data;
    s64 capacity;
    s64 growSize;
    s64 count;

    FORCEINLINE void Set(const char* str);
};

struct ListItem
{
    UtlString key;
    UtlString value;
    bool enabled;
    u8 pad41[7];
};
static_assert(sizeof(ListItem) == 72, "ListItem size");

struct HybridButton : Panel
{
    u8 pad008[0x46c - 0x08];
    s32 m_nOriginalTall;           // +0x46c (1132)
    bool m_bHasScriptSound;        // +0x470 (1136)
    u8 pad471[3];
    s32 m_nTextInsetX;             // +0x474 (1140)
    s32 m_nTextInsetY;             // +0x478 (1144)
    u8 pad47c[4];
    s32 m_nListInsetX;             // +0x480 (1152)
    u8 pad484[2];
    bool m_bOnlyActiveUser;        // +0x486 (1158)
    bool m_bIgnoreButtonA;         // +0x487 (1159)
    u8 pad488[4];
    s32 m_nUsablePlayerIndex;      // +0x48c (1164)
    s32 m_nEnableCondition;        // +0x490 (1168)
    s32 m_nStyle;                  // +0x494 (1172)
    u8 pad498[8];
    s32 m_nFontHeight;             // +0x4a0 (1184)
    u16 m_FontSymbol;              // +0x4a4 (1188)
    u16 m_SymbolFontSymbol;        // +0x4a6 (1190)
    u8 pad4a8[4];
    bool m_bShowDropDownIndicator; // +0x4ac (1196)
    bool m_bDropDownOpen;          // +0x4ad (1197)
    u8 pad4ae[10];
    s32 m_nDropDownIndicatorSize;  // +0x4b8 (1208)
    s32 m_nWideAtOpen;             // +0x4bc (1212)
    u8 pad4c0[4];
    Color m_Colors[2];
    Color m_CursorColor;           // +0x4cc (1228)
    Color m_DisabledColor;         // +0x4d0 (1232)
    Color m_LockedColor;           // +0x4d4 (1236)
    Color m_FocusDisabledColor;    // +0x4d8 (1240)
    Color m_SelectedColor;         // +0x4dc (1244)
    Color m_ListActiveColor;       // +0x4e0 (1248)
    Color m_ListInactiveColor;     // +0x4e4 (1252)
    bool m_bUseNonDefaultColor;    // +0x4e8 (1256)
    Color m_NonDefaultColor;       // +0x4e9 (1257)
    u8 pad4ed;
    u16 m_RuiFont;                 // +0x4ee (1262)
    s32 m_nRuiFontHeight;          // +0x4f0 (1264)
    bool m_bAllCaps;               // +0x4f4 (1268)
    u8 pad4f5[3];
    s32 m_nCursorHeight;           // +0x4f8 (1272)
    s32 m_nMultiLine;              // +0x4fc (1276)
    s32 m_nBitmapEnabled;          // +0x500 (1280)
    s32 m_nBitmapFocus;            // +0x504 (1284)
    u8 pad508[16];
    void* m_pConVarRef;            // +0x518 (1304)
    u8 pad520[32];
    u8 m_nGamemodeIdx;             // +0x540 (1344)
    u8 pad541[7];
    ListItem* m_pListItems;        // +0x548 (1352)
    s64 m_nListCapacity;           // +0x550 (1360)
    s64 m_nListGrowSize;           // +0x558 (1368)
    s32 m_nListCount;              // +0x560 (1376)
    u8 pad564[4];
    UtlString m_ExtraStrings[10];  // +0x568 (1384)
    Panel* m_pRightButton;         // +0x6a8 (1704)
    Panel* m_pLeftButton;          // +0x6b0 (1712)
    Panel* m_pValueButton;         // +0x6b8 (1720)
};

struct FmtStr
{
    void* vtable;
    u8 flags;
    char buf[256];
    size_t length;

    FORCEINLINE FmtStr() {}
    FORCEINLINE FmtStr* Ptr() { return this; }
    FORCEINLINE const char* Access() const { return buf; }
};

struct EnableConditionEntry
{
    s32 condition;
    char name[64];
};

extern "C" ISchemeManager* g_SchemeManager_14D40B3A8;
extern "C" ISurface* g_Surface_14D40B3B0;
extern "C" IVGuiPanel* g_PanelSurface_14D40B358;
extern "C" void* g_SymbolTable_14D40E7D0;
extern "C" KeyValuesSystem g_KeyValuesSystem_141F105C0;
extern "C" const char* g_ExtraKeyNames_14131AA60[10];
extern "C" EnableConditionEntry g_EnableConditions_141723760[2];
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" const u8 g_PanelType_1428825B0[];
extern "C" const u8 g_ButtonType_14288DC98[];

extern "C" void Button_ApplySettings_140499450(Panel*, KeyValues*);
extern "C" s32 ParseInt_1411ADD80(const char*);
extern "C" s32 ParseWideInt_1411ADD54(const wchar_t*);
extern "C" int IsDigit_1411BADD8(int);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetUtlString_14047FA30(UtlString*, const char*, s64);

FORCEINLINE void UtlString::Set(const char* str)
{
    SetUtlString_14047FA30(this, str, str ? static_cast<s64>(strlen(str)) + 1 : 0);
}
extern "C" s32 ScanInts_1401DBD60(const char*, const char*, ...);
extern "C" FmtStr* FormatString_140222110(FmtStr*, const char*, ...);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" void EnsureSymbolTable_14047FDC0();
extern "C" __declspec(noalias) const char* LookupSymbol_14033D690(void*, const u16*);
extern "C" void ApplyFonts_140946950(HybridButton*, IScheme*, const char*, const char*);
extern "C" void DisableButton_1409447E0(HybridButton*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void InitConVarRef_140925080(void*, const char*);
extern "C" void SetPlaylistVarName_140948CB0(HybridButton*, const char*);
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" void UpdateListSelection_140948760(HybridButton*);
extern "C" void RefreshListState_1409495A0(HybridButton*);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

static DECOMP_NOINLINE s32 FindOrLoadUIResource_14092C820(void*, const char* name)
{
    s32 id = g_Surface_14D40B3B0->methods->FindTextureId(g_Surface_14D40B3B0, name);
    if (id == -1)
    {
        id = g_Surface_14D40B3B0->methods->CreateNewTextureID(g_Surface_14D40B3B0, false);
        g_Surface_14D40B3B0->methods->DrawSetTextureFile(g_Surface_14D40B3B0, id, name, 1, false);
    }
    return id;
}

static FORCEINLINE const char* SymbolString(u16 sym)
{
    u16 tmp = sym;
    EnsureSymbolTable_14047FDC0();
    return LookupSymbol_14033D690(g_SymbolTable_14D40E7D0, &tmp);
}

static FORCEINLINE s32 KVGetInt(KeyValues* kv, const char* name, s32 defVal = 0)
{
    KeyValues* k = FindKey_1404744E0(kv, name, false);
    if (k)
    {
        switch (k->dataType)
        {
        case 1:
            return ParseInt_1411ADD80(k->strValue);
        case 3:
            return static_cast<s32>(*reinterpret_cast<float*>(&k->iValue));
        case 5:
            return ParseWideInt_1411ADD54(k->wstrVal);
        case 7:
            return 0;
        default:
            return k->iValue;
        }
    }
    return defVal;
}

static FORCEINLINE void Panel_SetSize(Panel* self, s32 w, s32 h)
{
    IVGuiPanel* ps = g_PanelSurface_14D40B358;
    IVGuiPanelVtbl* psVtbl = ps->vtbl;
    psVtbl->SetSize(ps, self->GetVPanel(), w, h);
}

static FORCEINLINE Panel* FindChildByName(Panel* self, const char* name)
{
    for (int i = 0; ; ++i)
    {
        IVGuiPanel* m = g_PanelSurface_14D40B358;
        int n;
        if (m)
        {
            IVGuiPanelVtbl* t = m->vtbl;
            n = t->GetChildCount(m, self->GetVPanel());
            m = g_PanelSurface_14D40B358;
        }
        else
        {
            n = 0;
        }
        if (i >= n)
            return nullptr;
        IVGuiPanelVtbl* t = m->vtbl;
        u64 child = t->GetChild(m, self->GetVPanel(), i);
        Panel* p = t->Client(m, child, g_ClientModule_167F4FAF0);
        if (p && V_stricmp_Unrolled(p->GetName(), name) == 0)
            return p;
    }
}

static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
{
    if (nGrowSize)
    {
        s64 prior = nNewSize - 1;
        nGrowSize -= prior % nGrowSize;
        unsigned __int64 val;
        _addcarry_u64(0, nGrowSize, prior, &val);
        nAllocationCount = val;
    }
    else
    {
        if (!nAllocationCount)
            nAllocationCount = 1;
        while (nAllocationCount < nNewSize)
            nAllocationCount *= 2;
    }
    return nAllocationCount;
}

static FORCEINLINE s32 AddListItem(HybridButton* self)
{
    s32 idx = self->m_nListCount;
    s64 needed = idx + 1;
    if (needed - self->m_nListCapacity > 0 && self->m_nListGrowSize >= 0)
    {
        s64 nNew = CalcNewAlloc(self->m_nListCapacity, self->m_nListGrowSize, needed);
        if (nNew < needed)
        {
            if (nNew == 0 && needed < 0)
                nNew = -1;
            else
            {
                while (nNew < needed)
                    nNew = (nNew + needed) / 2;
            }
        }
        self->m_nListCapacity = nNew;
        ListItem*& storage = self->m_pListItems;
        if (storage)
            self->m_pListItems = static_cast<ListItem*>(MemAlloc_Get()->ReallocImpl(storage, self->m_nListCapacity * sizeof(ListItem)));
        else
        {
            s64 bytes = nNew * sizeof(ListItem);
            self->m_pListItems = static_cast<ListItem*>(MemAlloc_Get()->AllocImpl(bytes));
        }
    }
    ++self->m_nListCount;
    ListItem* item = &self->m_pListItems[idx];
    item->key.data = nullptr;
    item->key.capacity = 0;
    item->key.growSize = 0;
    item->key.count = 0;
    item->value.data = nullptr;
    item->value.capacity = 0;
    item->value.growSize = 0;
    item->value.count = 0;
    item->enabled = true;
    return idx;
}

} // namespace BaseModHybridButtonApply

using namespace BaseModHybridButtonApply;

// @decomp va=0x140946bf0 symbol=BaseModHybridButton_ApplySettings_140946BF0 status=cleaned name=BaseModUI::BaseModHybridButton::vfunc_95 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void BaseModHybridButton_ApplySettings_140946BF0(HybridButton* self, KeyValues* inResourceData)
{
    Button_ApplySettings_140499450(self, inResourceData);

    ISchemeManager* schemeMgr = g_SchemeManager_14D40B3A8;
    ISchemeManager::Methods* schemeMgrVtbl = schemeMgr->methods;
    IScheme* scheme = schemeMgrVtbl->GetIScheme(schemeMgr, self->GetScheme());
    if (!scheme)
        return;

    self->m_Colors[0] = self->GetSchemeColor("HybridButton.TextColor", scheme);
    self->m_Colors[1] = self->GetSchemeColor("HybridButton.FocusColor", scheme);
    self->m_CursorColor = self->GetSchemeColor("HybridButton.CursorColor", scheme);
    self->m_DisabledColor = self->GetSchemeColor("HybridButton.DisabledColor", scheme);
    self->m_LockedColor = self->GetSchemeColor("HybridButton.LockedColor", scheme);
    self->m_FocusDisabledColor = self->GetSchemeColor("HybridButton.FocusDisabledColor", scheme);
    self->m_SelectedColor = self->GetSchemeColor("HybridButton.SelectedColor", scheme);
    self->m_ListActiveColor = self->GetSchemeColor("HybridButton.ListButtonActiveColor", scheme);
    self->m_ListInactiveColor = self->GetSchemeColor("HybridButton.ListButtonInactiveColor", scheme);

    const char* defaultFont = scheme->methods->GetResourceString(scheme, "HybridButton.Font");
    const char* symbolFont = scheme->methods->GetResourceString(scheme, "HybridButton.SymbolFont");
    const char* defaultSymbolFont = *symbolFont ? symbolFont : "DefaultSystemUI";

    self->m_bAllCaps = ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "HybridButton.AllCaps")) != 0;

    s32 insetX = ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "HybridButton.TextInsetX"));
    self->m_nTextInsetX = insetX;
    self->m_nTextInsetX = g_SchemeManager_14D40B3A8->methods->GetProportionalScaledValue(g_SchemeManager_14D40B3A8, insetX);

    s32 insetY = ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "HybridButton.TextInsetY"));
    self->m_nTextInsetY = insetY;
    self->m_nTextInsetY = g_SchemeManager_14D40B3A8->methods->GetProportionalScaledValue(g_SchemeManager_14D40B3A8, insetY);

    s32 cursorHeight = ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "HybridButton.CursorHeight"));
    self->m_nCursorHeight = cursorHeight;
    self->m_nCursorHeight = g_SchemeManager_14D40B3A8->methods->GetProportionalScaledValue(g_SchemeManager_14D40B3A8, cursorHeight);

    s32 multiLine = ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "HybridButton.MultiLine"));
    self->m_nMultiLine = multiLine;
    self->m_nMultiLine = g_SchemeManager_14D40B3A8->methods->GetProportionalScaledValue(g_SchemeManager_14D40B3A8, multiLine);

    ISurface* surface = g_Surface_14D40B3B0;
    ISurface::Methods* surfaceVtbl = surface->methods;
    self->m_RuiFont = surfaceVtbl->FindRuiFont(surface, scheme->methods->GetResourceString(scheme, "HybridButton.RuiFont"));
    self->m_nRuiFontHeight = ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "HybridButton.RuiFontHeight"));

    const char* style = GetString_140474AE0(inResourceData, "Style", nullptr);
    if (!style)
        style = "DefaultButton";

    for (u32 i = 0; i < 10; ++i)
    {
        const char* val = GetString_140474AE0(inResourceData, g_ExtraKeyNames_14131AA60[i], nullptr);
        if (val)
            SetUtlString_14047FA30(&self->m_ExtraStrings[static_cast<s32>(i)], val, static_cast<s64>(strlen(val)) + 1);
    }

    const char* nonDefaultColor = GetString_140474AE0(inResourceData, "nonDefaultColor", nullptr);
    if (nonDefaultColor)
    {
        s32 r = 0, g = 0, b = 0, a = 255;
        if (ScanInts_1401DBD60(nonDefaultColor, "%d %d %d %d", &r, &g, &b, &a) >= 3)
        {
            Color c;
            c.r = static_cast<u8>(r);
            c.g = static_cast<u8>(g);
            c.b = static_cast<u8>(b);
            c.a = static_cast<u8>(a);
            self->m_NonDefaultColor = c;
        }
        else
        {
            ISchemeManager* sm2 = g_SchemeManager_14D40B3A8;
            ISchemeManager::Methods* sm2Vtbl = sm2->methods;
            IScheme* s2 = sm2Vtbl->GetIScheme(sm2, self->GetScheme());
            Color defC(0, 0, 0, 0);
            self->m_NonDefaultColor = s2->GetColor(nonDefaultColor, defC);
        }
        self->m_bUseNonDefaultColor = true;
    }

    self->m_nStyle = 0;
    const char* styleStr = scheme->methods->GetResourceString(scheme, FormatString_140222110(FmtStr().Ptr(), "%s.Style", style)->Access());
    if (styleStr && *styleStr)
        self->m_nStyle = ParseInt_1411ADD80(styleStr);

    self->m_Colors[0] = self->GetSchemeColor(FormatString_140222110(FmtStr().Ptr(), "%s.TextColor", style)->Access(), self->m_Colors[0], scheme);
    self->m_Colors[1] = self->GetSchemeColor(FormatString_140222110(FmtStr().Ptr(), "%s.FocusColor", style)->Access(), self->m_Colors[1], scheme);
    self->m_CursorColor = self->GetSchemeColor(FormatString_140222110(FmtStr().Ptr(), "%s.CursorColor", style)->Access(), self->m_CursorColor, scheme);
    self->m_DisabledColor = self->GetSchemeColor(FormatString_140222110(FmtStr().Ptr(), "%s.DisabledColor", style)->Access(), self->m_DisabledColor, scheme);
    self->m_LockedColor = self->GetSchemeColor(FormatString_140222110(FmtStr().Ptr(), "%s.LockedColor", style)->Access(), self->m_LockedColor, scheme);
    self->m_FocusDisabledColor = self->GetSchemeColor(FormatString_140222110(FmtStr().Ptr(), "%s.FocusDisabledColor", style)->Access(), self->m_FocusDisabledColor, scheme);
    self->m_SelectedColor = self->GetSchemeColor(FormatString_140222110(FmtStr().Ptr(), "%s.SelectedColor", style)->Access(), self->m_SelectedColor, scheme);
    self->m_ListActiveColor = self->GetSchemeColor(FormatString_140222110(FmtStr().Ptr(), "%s.ListButtonActiveColor", style)->Access(), self->m_ListActiveColor, scheme);
    self->m_ListInactiveColor = self->GetSchemeColor(FormatString_140222110(FmtStr().Ptr(), "%s.ListButtonInactiveColor", style)->Access(), self->m_ListInactiveColor, scheme);

    const char* styleFont = scheme->methods->GetResourceString(scheme, FormatString_140222110(FmtStr().Ptr(), "%s.Font", style)->Access());
    const char* fontOverride = GetString_140474AE0(inResourceData, "font", styleFont);
    InitSymbol_14047FE40(&self->m_FontSymbol, *fontOverride ? fontOverride : defaultFont);

    const char* styleSymFont = scheme->methods->GetResourceString(scheme, FormatString_140222110(FmtStr().Ptr(), "%s.SymbolFont", style)->Access());
    InitSymbol_14047FE40(&self->m_SymbolFontSymbol, *styleSymFont ? styleSymFont : defaultSymbolFont);

    ApplyFonts_140946950(self, scheme, SymbolString(self->m_FontSymbol), SymbolString(self->m_SymbolFontSymbol));

    const char* chStr = scheme->methods->GetResourceString(scheme, FormatString_140222110(FmtStr().Ptr(), "%s.%s", style, "CursorHeight")->Access());
    if (*chStr)
    {
        ISchemeManager* sm = g_SchemeManager_14D40B3A8;
        ISchemeManager::Methods* vt = sm->methods;
        self->m_nCursorHeight = vt->GetProportionalScaledValue(sm, ParseInt_1411ADD80(chStr));
    }

    const char* mlStr = scheme->methods->GetResourceString(scheme, FormatString_140222110(FmtStr().Ptr(), "%s.%s", style, "MultiLine")->Access());
    if (*mlStr)
    {
        ISchemeManager* sm = g_SchemeManager_14D40B3A8;
        ISchemeManager::Methods* vt = sm->methods;
        self->m_nMultiLine = vt->GetProportionalScaledValue(sm, ParseInt_1411ADD80(mlStr));
    }

    const char* acStr = scheme->methods->GetResourceString(scheme, FormatString_140222110(FmtStr().Ptr(), "%s.%s", style, "AllCaps")->Access());
    if (*acStr)
        self->m_bAllCaps = ParseInt_1411ADD80(acStr) != 0;

    const char* liStr = scheme->methods->GetResourceString(scheme, FormatString_140222110(FmtStr().Ptr(), "%s.%s", style, "ListInsetX")->Access());
    if (*liStr)
    {
        ISchemeManager* sm = g_SchemeManager_14D40B3A8;
        ISchemeManager::Methods* vt = sm->methods;
        self->m_nListInsetX = vt->GetProportionalScaledValue(sm, ParseInt_1411ADD80(liStr));
    }

    {
        ISchemeManager* sm = g_SchemeManager_14D40B3A8;
        self->m_nWideAtOpen = sm->methods->GetProportionalScaledValue(sm, KVGetInt(inResourceData, "wideatopen"));
    }

    const char* ixStr = GetString_140474AE0(inResourceData, "ButtonTextInsetX", scheme->methods->GetResourceString(scheme, FormatString_140222110(FmtStr().Ptr(), "%s.%s", style, "TextInsetX")->Access()));
    if (*ixStr)
    {
        ISchemeManager* sm = g_SchemeManager_14D40B3A8;
        ISchemeManager::Methods* vt = sm->methods;
        self->m_nTextInsetX = vt->GetProportionalScaledValue(sm, ParseInt_1411ADD80(ixStr));
    }

    const char* iyStr = GetString_140474AE0(inResourceData, "ButtonTextInsetY", scheme->methods->GetResourceString(scheme, FormatString_140222110(FmtStr().Ptr(), "%s.%s", style, "TextInsetY")->Access()));
    if (*iyStr)
    {
        ISchemeManager* sm = g_SchemeManager_14D40B3A8;
        ISchemeManager::Methods* vt = sm->methods;
        self->m_nTextInsetY = vt->GetProportionalScaledValue(sm, ParseInt_1411ADD80(iyStr));
    }

    if (KVGetInt(inResourceData, "tabPosition") == 1)
        self->RequestFocus();

    s32 activationType = KVGetInt(inResourceData, "ActivationType", 1);
    s32 overrideTall = KVGetInt(inResourceData, "OverrideTallIfNotBitmap", 0);
    self->SetActivationType(activationType);

    s32 x, y, w, h;
    {
        IVGuiPanel* ps = g_PanelSurface_14D40B358;
        IVGuiPanelVtbl* psVtbl = ps->vtbl;
        psVtbl->GetPos(ps, self->GetVPanel(), &x, &y);
    }
    {
        IVGuiPanel* ps = g_PanelSurface_14D40B358;
        IVGuiPanelVtbl* psVtbl = ps->vtbl;
        psVtbl->GetSize(ps, self->GetVPanel(), &w, &h);
    }
    self->m_nOriginalTall = h;
    if (self->m_nStyle != 10 && overrideTall)
    {
        h = self->m_nFontHeight > self->m_nCursorHeight ? self->m_nFontHeight : self->m_nCursorHeight;
        Panel_SetSize(self, w, h);
    }

    self->m_nUsablePlayerIndex = -1;
    const char* usablePlayer = GetString_140474AE0(inResourceData, "usablePlayerIndex", "");
    if (usablePlayer)
    {
        if (Compare_140466D30("primary", usablePlayer) == 0)
            self->m_nUsablePlayerIndex = 255;
        else if (Compare_140466D30("nobody", usablePlayer) == 0)
            self->m_nUsablePlayerIndex = -2;
        else if (IsDigit_1411BADD8(usablePlayer[0]))
            self->m_nUsablePlayerIndex = ParseInt_1411ADD80(usablePlayer);
    }

    const char* enableCond = GetString_140474AE0(inResourceData, "EnableCondition", "");
    for (u32 i = 0; i < 2; ++i)
    {
        if (Compare_140466D30(enableCond, g_EnableConditions_141723760[i].name) == 0)
        {
            self->m_nEnableCondition = g_EnableConditions_141723760[i].condition;
            break;
        }
    }
    if (self->m_nEnableCondition == 2 && self->IsEnabled())
        DisableButton_1409447E0(self);

    self->m_bOnlyActiveUser = KVGetInt(inResourceData, "OnlyActiveUser") != 0;
    self->m_bIgnoreButtonA = KVGetInt(inResourceData, "IgnoreButtonA") != 0;
    self->m_bHasScriptSound = KVGetInt(inResourceData, "hasScriptSound") != 0;
    self->m_bShowDropDownIndicator = KVGetInt(inResourceData, "ShowDropDownIndicator") != 0;
    self->m_bDropDownOpen = false;
    {
        ISchemeManager* sm = g_SchemeManager_14D40B3A8;
        self->m_nDropDownIndicatorSize = sm->methods->GetProportionalScaledValue(sm, KVGetInt(inResourceData, "DropDownIndicatorSize", 8));
    }

    if (self->m_nStyle == 3)
    {
        if (self->m_pConVarRef)
        {
            SizedDelete_14117FCF0(self->m_pConVarRef, 16);
            self->m_pConVarRef = nullptr;
        }
        const char* convarName = GetString_140474AE0(inResourceData, "ConVar", nullptr);
        if (convarName)
        {
            void* mem = MemAlloc_Get()->AllocImpl(16);
            if (mem)
                InitConVarRef_140925080(mem, convarName);
            else
                mem = nullptr;
            self->m_pConVarRef = mem;
        }
        KeyValues* listKv = FindKey_1404744E0(inResourceData, "list", false);
        if (listKv)
        {
            for (KeyValues* sub = listKv->sub; sub; sub = sub->peer)
            {
                s32 idx = AddListItem(self);
                const char* keyName = g_KeyValuesSystem_141F105C0.methods->GetStringForSymbol(&g_KeyValuesSystem_141F105C0, sub->keyNameLow | (static_cast<u32>(sub->keyNameHigh) << 8));
                self->m_pListItems[idx].key.Set(keyName);
                ListItem* items = self->m_pListItems;
                const char* valStr = GetString_140474AE0(sub, nullptr, "");
                UtlString* dst = &items[idx].value;
                SetUtlString_14047FA30(dst, valStr, valStr ? static_cast<s64>(strlen(valStr)) + 1 : 0);
            }
        }
        SetPlaylistVarName_140948CB0(self, GetString_140474AE0(inResourceData, "playlistVarName", nullptr));
        self->m_nGamemodeIdx = static_cast<u8>(KVGetInt(inResourceData, "gamemodeIdx"));

        self->m_pRightButton = DynamicCast_14119FA5C(FindChildByName(self, "RightButton"), 0, g_PanelType_1428825B0, g_ButtonType_14288DC98, 0);
        if (self->m_pRightButton)
            self->m_pRightButton->AddActionSignalTarget(self);

        self->m_pLeftButton = DynamicCast_14119FA5C(FindChildByName(self, "LeftButton"), 0, g_PanelType_1428825B0, g_ButtonType_14288DC98, 0);
        if (self->m_pLeftButton)
            self->m_pLeftButton->AddActionSignalTarget(self);

        self->m_pValueButton = FindChildByName(self, "ValueButton");
        if (self->m_pValueButton)
            self->m_pValueButton->AddActionSignalTarget(self);

        UpdateListSelection_140948760(self);
        RefreshListState_1409495A0(self);
    }
    else if (self->m_nStyle == 10)
    {
        const char* bmpEnabled = GetString_140474AE0(inResourceData, "bitmap_enabled", "");
        if (*bmpEnabled)
            self->m_nBitmapEnabled = FindOrLoadUIResource_14092C820(self, bmpEnabled);
        const char* bmpFocus = GetString_140474AE0(inResourceData, "bitmap_focus", "");
        if (*bmpFocus)
            self->m_nBitmapFocus = FindOrLoadUIResource_14092C820(self, bmpFocus);
    }
}
