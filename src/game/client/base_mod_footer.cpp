#include "tier0/platform.h"
#include <intrin.h>

namespace BaseModFooter
{
template<class T>
static FORCEINLINE T DispatchPointer(T v)
{
    return reinterpret_cast<T>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(v))));
}

struct Footer;
struct FooterButton;
struct Scheme;
struct SchemeManager;
struct FooterMethods {
    void* pad00[0x268 / 8];
    void (*SetProportional)(Footer*, bool);
    void* pad270[(0x2e8 - 0x270) / 8];
    unsigned int* (*GetColor)(Footer*, unsigned int*, const char*, Scheme*);
};
struct FooterButtonMethods {
    void* pad00[0x798 / 8];
    void (*SetTextOffset)(FooterButton*, int, int);
    void* pad7a0[(0x7f0 - 0x7a0) / 8];
    void (*SetFont)(FooterButton*, int);
    void* pad7f8[(0x9e0 - 0x7f8) / 8];
    void (*SetName)(FooterButton*, const char*);
};
struct SchemeMethods {
    void* pad00;
    const char* (*Read)(Scheme*, const char*);
    void* pad10;
    int (*GetFont)(Scheme*, const char*, bool);
};
struct SchemeManagerMethods {
    void* pad00[0x58 / 8];
    int (*Scale)(SchemeManager*, int);
    void* pad60[(0x500 - 0x60) / 8];
    unsigned short (*GetFont)(SchemeManager*, const char*);
};
struct Scheme { SchemeMethods* methods; };
struct SchemeManager { SchemeManagerMethods* methods; };
struct FooterButton {
    FooterButtonMethods* methods;
    unsigned char pad008[0x370 - 8];
    unsigned short focusSound;
};
struct Footer {
    FooterMethods* methods;
    unsigned char pad008[0x9a0 - 8];
    FooterButton* buttons[6];
    int buttonFont;
    int textFont;
    unsigned short buttonFontRui;
    unsigned short textFontRui;
    int buttonHeightRui;
    int textHeightRui;
    int textX;
    int textY;
    int buttonGapX;
    int buttonGapY;
    int buttonPaddingX;
    unsigned int textColor;
    unsigned int gameTextColor;
    bool layoutPending;
};
struct ButtonName {
    void* methods;
    unsigned char flags;
    char text[256];
    u64 length;
    u64 state;
};

extern "C" SchemeManager* g_FontManager_14D40B3B0;
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" unsigned char g_SoundSymbols_1641E4FB0;
extern "C" void ApplyBase_140928A40(Footer*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" unsigned short* AddSymbol_140480280(void*, unsigned short*, const char*);
extern "C" void* StudioLog_CtorFormat(void**, const char*, ...);
extern "C" void FooterPanel_UpdateLayout_14093E940(Footer*);

static FORCEINLINE void ReadScaled(Scheme* scheme, const char* key, int& field) {
    const int value = ParseInt_1411ADD80(scheme->methods->Read(scheme, key));
    SchemeManager* manager = g_SchemeManager_14D40B3A8;
    field = value;
    field = manager->methods->Scale(manager, value);
}

// @decomp va=0x14093e600 symbol=FooterPanel_ApplySchemeSettings status=cleaned name=BaseModUI::CBaseModFooterPanel::ApplySchemeSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void FooterPanel_ApplySchemeSettings(Footer* panel, Scheme* scheme) {
    ApplyBase_140928A40(panel, scheme);
    panel->methods->SetProportional(panel, true);
    const char* buttonFont = scheme->methods->Read(scheme, "FooterPanel.ButtonFont");
    const int buttonHandle = scheme->methods->GetFont(scheme, buttonFont, true);
    SchemeManager* buttonManager = g_FontManager_14D40B3B0;
    const char* buttonKey = "FooterPanel.ButtonFontRui";
    panel->buttonFont = buttonHandle;
    SchemeManagerMethods* buttonMethods = buttonManager->methods;
    panel->buttonFontRui = buttonMethods->GetFont(DispatchPointer(buttonManager), scheme->methods->Read(scheme, buttonKey));
    panel->buttonHeightRui = ParseInt_1411ADD80(scheme->methods->Read(scheme, "FooterPanel.ButtonFontHeightRui"));
    const char* textFont = scheme->methods->Read(scheme, "FooterPanel.TextFont");
    const int textHandle = scheme->methods->GetFont(scheme, textFont, true);
    SchemeManager* textManager = g_FontManager_14D40B3B0;
    const char* textKey = "FooterPanel.ButtonFontHeightRui";
    panel->textFont = textHandle;
    SchemeManagerMethods* textMethods = textManager->methods;
    panel->textFontRui = textMethods->GetFont(DispatchPointer(textManager), scheme->methods->Read(scheme, textKey));
    panel->textHeightRui = ParseInt_1411ADD80(scheme->methods->Read(scheme, "FooterPanel.ButtonTextFontHeightRui"));

    {
        union { unsigned int color; unsigned short sound; } result;
        const unsigned int textColor = *panel->methods->GetColor(panel, &result.color, "FooterPanel.TextColor", scheme);
        panel->textColor = textColor;
        FooterMethods* colorMethods = DispatchPointer(panel)->methods;
        panel->gameTextColor = *colorMethods->GetColor(DispatchPointer(panel), &result.color, "FooterPanel.InGameTextColor", scheme);
        ReadScaled(scheme, "FooterPanel.TextOffsetX", panel->textX);
        ReadScaled(scheme, "FooterPanel.TextOffsetY", panel->textY);
        ReadScaled(scheme, "FooterPanel.ButtonGapX", panel->buttonGapX);
        ReadScaled(scheme, "FooterPanel.ButtonGapY", panel->buttonGapY);
        ReadScaled(scheme, "FooterPanel.ButtonPaddingX", panel->buttonPaddingX);
        for (int index = 0; index < 6; ++index) {
            panel->buttons[index]->methods->SetFont(panel->buttons[index], panel->textFont);
            FooterButton* button = panel->buttons[index];
            button->focusSound = *AddSymbol_140480280(&g_SoundSymbols_1641E4FB0, &result.sound, "UI_Menu_Focus");
            ButtonName name;
            ButtonName* formatted = static_cast<ButtonName*>(StudioLog_CtorFormat(&name.methods, "Btn%d", index));
            panel->buttons[index]->methods->SetName(panel->buttons[index], formatted->text);
            if (panel->textX || panel->textY) {
                panel->buttons[index]->methods->SetTextOffset(panel->buttons[index], panel->textX, panel->textY);
            }
        }
    }
    panel->layoutPending = true;
    FooterPanel_UpdateLayout_14093E940(panel);
}
} // namespace BaseModFooter
