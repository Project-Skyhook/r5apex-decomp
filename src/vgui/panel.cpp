#include "tier0/platform.h"

namespace vgui
{

typedef u32 HScheme;
typedef u32 HFont;
typedef u64 VPANEL;

class Color
{
public:
    Color() {}
    Color(u8 _r, u8 _g, u8 _b, u8 _a) : r(_r), g(_g), b(_b), a(_a) {}

    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

class IBorder;

class ISchemePanelRaw
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual Color* GetColor(Color* out, const char* colorName, Color defaultColor) = 0; // 0x28
};

class ISchemePanel
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual IBorder* GetBorder(const char* borderName) = 0;                    // 0x10
    virtual HFont GetFont(const char* fontName, bool proportional) = 0;        // 0x18
    virtual const char* GetFontName(const HFont& font) = 0;                    // 0x20
    virtual Color GetColor(const char* colorName, Color defaultColor) = 0;     // 0x28
};

class Panel
{
public:
    virtual VPANEL GetVPanel() = 0;                                            // 0x00
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual HScheme GetScheme() = 0;                                           // 0xD0
    virtual bool IsProportional() = 0;                                         // 0xD8
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void SetBgColor(Color color) = 0;                                  // 0x210
    virtual void SetFgColor(Color color) = 0;                                  // 0x218
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void pad_72() = 0;
    virtual void pad_73() = 0;
    virtual void SetBorder(IBorder* border) = 0;                               // 0x250
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void pad_81() = 0;
    virtual void pad_82() = 0;
    virtual void pad_83() = 0;
    virtual void pad_84() = 0;
    virtual void pad_85() = 0;
    virtual void pad_86() = 0;
    virtual void pad_87() = 0;
    virtual void pad_88() = 0;
    virtual void pad_89() = 0;
    virtual void pad_90() = 0;
    virtual void pad_91() = 0;
    virtual Color GetSchemeColor(const char* keyName, ISchemePanel* pScheme) = 0;                     // 0x2E8
    virtual Color GetSchemeColor(const char* keyName, Color defaultColor, ISchemePanel* pScheme) = 0; // 0x2E0
};

} // namespace vgui

extern "C"
{
extern const char g_szBasePanelDesc[];
extern const char g_szScalableImageDescFmt[];
extern const char g_szLabelDescFmt[];

extern int V_snprintf_panel(char* dest, int destLen, const char* fmt, ...);
extern int V_snprintf_alt(char* dest, int destLen, const char* fmt, ...);
extern void Panel_ApplySchemeSettings(vgui::Panel* panel, vgui::ISchemePanel* pScheme);
extern int __cdecl iswalnum(u16 c);
extern u16 __cdecl towlower(u16 c);
}

// @decomp va=0x1404cc560 symbol=Panel_GetSchemeColorDefault status=cleaned name=vgui::Panel::GetSchemeColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::Color* Panel_GetSchemeColorDefault(vgui::Panel* self, vgui::Color* out, const char* keyName, vgui::Color defaultColor, vgui::ISchemePanelRaw* pScheme)
{
    (void)self;
    pScheme->GetColor(out, keyName, defaultColor);
    return out;
}

// @decomp va=0x1404cc530 symbol=Panel_GetSchemeColor status=cleaned name=vgui::Panel::GetSchemeColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::Color* Panel_GetSchemeColor(vgui::Panel* self, vgui::Color* out, const char* keyName, vgui::ISchemePanelRaw* pScheme)
{
    (void)self;
    pScheme->GetColor(out, keyName, vgui::Color(255, 255, 255, 255));
    return out;
}

// @decomp va=0x1404ab570 symbol=Label_CalculateHotkey status=cleaned name=vgui::Label::CalculateHotkey subsys=vgui_and_input
extern "C" DECOMP_NOINLINE wchar_t Label_CalculateHotkey(void* self, const wchar_t* text)
{
    (void)self;
    if (text)
    {
        for (const wchar_t* ch = text; *ch != 0; ch++)
        {
            if (*ch == '&')
            {
                ch++;
                if (*ch == '&')
                    continue;
                if (*ch == 0)
                    break;
                if (iswalnum(*ch))
                    return towlower(*ch);
            }
        }
    }
    return 0;
}

// @decomp va=0x140483930 symbol=AnalogBar_GetDescription status=cleaned name=vgui::AnalogBar::GetDescription subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* AnalogBar_GetDescription(void* self)
{
    (void)self;
    static char buf[1024];
    V_snprintf_panel(buf, sizeof(buf), "%s, string analogValue, string variable", g_szBasePanelDesc);
    return buf;
}

// @decomp va=0x1404aa3c0 symbol=ImagePanel_GetDescription status=cleaned name=vgui::ImagePanel::GetDescription subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* ImagePanel_GetDescription(void* self)
{
    (void)self;
    static char buf[1024];
    V_snprintf_panel(buf, sizeof(buf), "%s, string image, string border, string fillcolor, bool scaleImage", g_szBasePanelDesc);
    return buf;
}

// @decomp va=0x1404d7680 symbol=PanelListPanel_GetDescription status=cleaned name=vgui::PanelListPanel::GetDescription subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* PanelListPanel_GetDescription(void* self)
{
    (void)self;
    static char buf[1024];
    V_snprintf_alt(buf, sizeof(buf), "%s, bool showScrollBar, bool allowMouseWheel, bool overrideChildPanelWidth", g_szBasePanelDesc);
    return buf;
}

// @decomp va=0x1404d8380 symbol=ProgressBar_GetDescription status=cleaned name=vgui::ProgressBar::GetDescription subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* ProgressBar_GetDescription(void* self)
{
    (void)self;
    static char buf[1024];
    V_snprintf_panel(buf, sizeof(buf), "%s, string progress, string variable", g_szBasePanelDesc);
    return buf;
}

// @decomp va=0x1404e3450 symbol=ScalableImagePanel_GetDescription status=cleaned name=vgui::ScalableImagePanel::GetDescription subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* ScalableImagePanel_GetDescription(void* self)
{
    (void)self;
    static char buf[1024];
    V_snprintf_panel(buf, sizeof(buf), g_szScalableImageDescFmt, g_szBasePanelDesc);
    return buf;
}

// @decomp va=0x1404ed160 symbol=Slider_GetDescription status=cleaned name=vgui::Slider::GetDescription subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* Slider_GetDescription(void* self)
{
    (void)self;
    static char buf[1024];
    V_snprintf_alt(buf, sizeof(buf), "%s, string leftText, string rightText", g_szBasePanelDesc);
    return buf;
}

// @decomp va=0x14050bc40 symbol=URLLabel_GetDescription status=cleaned name=vgui::URLLabel::GetDescription subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* URLLabel_GetDescription(void* self)
{
    (void)self;
    static char labelBuf[1024];
    static char urlBuf[1024];
    V_snprintf_alt(labelBuf, sizeof(labelBuf), g_szLabelDescFmt, g_szBasePanelDesc);
    V_snprintf_panel(urlBuf, sizeof(urlBuf), "%s, string URLText", labelBuf);
    return urlBuf;
}

// @decomp va=0x1404d9850 symbol=RadioButton_GetDescription status=cleaned name=vgui::RadioButton::GetDescription subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* RadioButton_GetDescription(void* self)
{
    (void)self;
    static char labelBuf[1024];
    static char buttonBuf[1024];
    static char radioBuf[1024];
    V_snprintf_alt(labelBuf, sizeof(labelBuf), g_szLabelDescFmt, g_szBasePanelDesc);
    V_snprintf_alt(buttonBuf, sizeof(buttonBuf), "%s, string command, int default", labelBuf);
    V_snprintf_alt(radioBuf, sizeof(radioBuf), "%s, int SubTabPosition", buttonBuf);
    return radioBuf;
}

// @decomp va=0x14050c0d0 symbol=MenuSeparator_ApplySchemeSettings status=cleaned name=vgui::MenuSeparator::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuSeparator_ApplySchemeSettings(vgui::Panel* self, vgui::ISchemePanel* pScheme)
{
    Panel_ApplySchemeSettings(self, pScheme);
    self->SetFgColor(pScheme->GetColor("Menu.SeparatorColor", vgui::Color(142, 142, 142, 255)));
    self->SetBgColor(pScheme->GetColor("Menu.BgColor", vgui::Color(0, 0, 0, 255)));
}

// @decomp va=0x1404a8a40 symbol=GraphPanel_ApplySchemeSettings status=cleaned name=vgui::GraphPanel::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GraphPanel_ApplySchemeSettings(vgui::Panel* self, vgui::ISchemePanel* pScheme)
{
    Panel_ApplySchemeSettings(self, pScheme);
    self->SetFgColor(self->GetSchemeColor("GraphPanel.FgColor", pScheme));
    self->SetBgColor(self->GetSchemeColor("GraphPanel.BgColor", pScheme));
    self->SetBorder(pScheme->GetBorder("ButtonDepressedBorder"));
}
