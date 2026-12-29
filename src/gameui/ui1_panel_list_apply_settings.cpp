// Source Engine gameui: BaseModUI::GenericPanelList::vfunc_95 (GenericPanelList_ApplySettings) implementation.
#include "tier0/platform.h"

namespace
{
struct Settings
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte padding[0xc];
    signed char type;
};

struct Panel
{
    struct Methods
    {
        void* reserved[6];
        void (*ApplySettings)(Panel*, Settings*);
    }* methods;
    byte pad[0x90];
    u32 flags;
};

struct GenericPanelList
{
    struct Methods
    {
        void* slots0[26];
        int (*GetScheme)(GenericPanelList*);
        void* slots1[50];
        void (*SetPaintBackground)(GenericPanelList*, bool);
        void* slots2[198];
        void (*SetScrollPosition)(GenericPanelList*, int);
    }* methods;
    byte reserved[0x92];
    u8 proportionalFlags;
    byte reserved2[0x1e5];
    Panel* backdrop;
    byte reserved3[0x100];
    Panel* scrollPanel;
    byte reserved4[0x28];
    int panelBorder;
    byte reserved5[7];
    bool wrap;
};

struct SchemeManager
{
    struct Methods
    {
        void* slots[15];
        int (*Scale)(SchemeManager*, int, int);
    }* methods;
};

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void Panel_ApplySettings_1404CA510(GenericPanelList*, Settings*);
extern "C" Settings* FindSetting_1404744E0(Settings*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(Settings* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
}

// @decomp va=0x140942ff0 symbol=GenericPanelList_ApplySettings_140942FF0 status=cleaned name=BaseModUI::GenericPanelList::vfunc_95 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void GenericPanelList_ApplySettings_140942FF0(GenericPanelList* panel, Settings* settings)
{
    Panel_ApplySettings_1404CA510(panel, settings);
    auto backdrop = panel->backdrop;
    backdrop->methods->ApplySettings(backdrop, settings);
    auto noDraw = FindSetting_1404744E0(settings, "NoDrawPanel", false);
    if (noDraw && ReadInt(noDraw))
        panel->methods->SetPaintBackground(panel, false);

    auto manager = g_SchemeManager_14D40B3A8;
    auto borderSetting = FindSetting_1404744E0(settings, "panelBorder", false);
    int border;
    if (borderSetting)
        border = ReadInt(borderSetting);
    else
        border = 4;
    auto methods = manager->methods;
    panel->panelBorder = methods->Scale(manager, panel->methods->GetScheme(panel), border);
    panel->methods->SetScrollPosition(panel, 0);
    auto noWrap = FindSetting_1404744E0(settings, "NoWrap", false);
    int wrapSetting = 0;
    if (noWrap)
        wrapSetting = ReadInt(noWrap);
    panel->wrap = wrapSetting == 0;

    auto child = panel->scrollPanel;
    const u8 proportional = panel->proportionalFlags;
    const u32 proportionalFlag = 1 << 16;
    const u32 flags = child->flags;
    child->flags = (proportional & 1) ? flags | proportionalFlag : flags & ~proportionalFlag;
}

