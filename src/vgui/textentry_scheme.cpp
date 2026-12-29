// @decomp-flags /Od
// vgui::TextEntry scheme settings application
#include "tier0/platform.h"

namespace TextEntryScheme
{
struct Entry;
struct Scheme;
struct Surface;
struct Color { u8 rgba[4]; };

struct EntryMethods
{
    void* gap0[27];
    bool (*isProportional)(Entry*);
    void* gap1[38];
    void (*setBg)(Entry*, Color);
    void (*setFg)(Entry*, Color);
    void* gap2[6];
    void (*setBorder)(Entry*, void*);
    void* gap3[17];
    Color* (*colorWithDefault)(Entry*, Color*, const char*, Color, Scheme*);
    Color* (*color)(Entry*, Color*, const char*, Scheme*);
    void* gap4[185];
    void (*setFont)(Entry*, int);
};
struct Entry
{
    EntryMethods* methods;
    u8 panel[0x41a];
    u16 buttonFont;
    int buttonHeight;
    u8 gap[0x90];
    int font, fallbackFont;
    u8 gap2[0x20];
    Color cursor, disabledText, disabledBg, focusedBg, selectedBg, selectedText, inactiveBg;
    u8 gap3[9];
    Color focusEdge;
    u8 gap4[0x23b];
    Color languageBg;
    int languageHeight;
};
struct SchemeMethods
{
    void* reserved;
    const char* (*resource)(Scheme*, const char*);
    void* (*border)(Scheme*, const char*);
    int (*font)(Scheme*, const char*, bool);
};
struct Scheme { SchemeMethods* methods; };
struct SurfaceMethods { void* reserved[160]; u16 (*fontId)(Surface*, const char*); };
struct Surface { SurfaceMethods* methods; };
static_assert(offsetof(Entry, languageBg) == 0x744, "Unexpected TextEntry layout");
extern "C" void PanelApplyScheme_1404C98C0(Entry*, Scheme*);
extern "C" void CopyColor_1401E0850(Color*, const Color*);
extern "C" Color* GetTextColor_1404C91D0(Entry*, Color*);
extern "C" Color* MakeColor_1401B3200(Color*, int, int, int, int);
extern "C" Surface* GetSurface_1401FD8E0();
extern "C" int Atoi_1411ADD80(const char*);
extern const char kTextColor[]; // 0x14138E1A0
extern const char kBgColor[]; // 0x14138E1B8
extern const char kCursorColor[]; // 0x14138E1D0
extern const char kDisabledTextColor[]; // 0x14138E3D0
extern const char kDisabledBgColor[]; // 0x14138E3F0
extern const char kFocusedBgColor[]; // 0x14138E410
extern const char kSelectedTextColor[]; // 0x14138E430
extern const char kSelectedBgColor[]; // 0x14138E450
extern const char kOutOfFocusSelectedBgColor[]; // 0x14138E470
extern const char kFocusEdgeColor[]; // 0x14138E498
extern const char kButtonFontRui[]; // 0x14138E4B8
extern const char kButtonFontHeightRui[]; // 0x14138E4D0
extern const char kLangIdBgColor[]; // 0x14138E4F0
extern const char kLangIdFontHeight[]; // 0x14138E508
extern const char kButtonDepressedBorder[]; // 0x14133FB70
extern const char kDefault[]; // 0x14133FC80
extern const char kDefaultVerySmall[]; // 0x1413402D8
}
using namespace TextEntryScheme;

// @decomp va=0x1404efaf0 symbol=TextEntry_ApplySchemeSettings_4EFAF0 status=cleaned name=vgui::TextEntry::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ApplySchemeSettings_4EFAF0(Entry* self, Scheme* scheme)
{
    Surface* surface;
    Color fg, bg, cursor, disabledText, disabledBg, focusedBg;
    Color defaultText, selectedText, selectedBg, inactiveBg, clear, focusEdge, languageBg;
    PanelApplyScheme_1404C98C0(self, scheme);
    self->methods->setFg(self, *self->methods->color(self, &fg, kTextColor, scheme));
    self->methods->setBg(self, *self->methods->color(self, &bg, kBgColor, scheme));
    CopyColor_1401E0850(&self->cursor, self->methods->color(self, &cursor, kCursorColor, scheme));
    CopyColor_1401E0850(&self->disabledText, self->methods->color(self, &disabledText, kDisabledTextColor, scheme));
    CopyColor_1401E0850(&self->disabledBg, self->methods->color(self, &disabledBg, kDisabledBgColor, scheme));
    CopyColor_1401E0850(&self->focusedBg, self->methods->color(self, &focusedBg, kFocusedBgColor, scheme));
    CopyColor_1401E0850(&self->selectedText, self->methods->colorWithDefault(self,
        &selectedText, kSelectedTextColor, *GetTextColor_1404C91D0(self, &defaultText), scheme));
    CopyColor_1401E0850(&self->selectedBg, self->methods->color(self, &selectedBg, kSelectedBgColor, scheme));
    CopyColor_1401E0850(&self->inactiveBg, self->methods->color(self, &inactiveBg, kOutOfFocusSelectedBgColor, scheme));
    CopyColor_1401E0850(&self->focusEdge, self->methods->colorWithDefault(self,
        &focusEdge, kFocusEdgeColor, *MakeColor_1401B3200(&clear, 0, 0, 0, 0), scheme));

    surface = GetSurface_1401FD8E0();
    self->buttonFont = surface->methods->fontId(surface, scheme->methods->resource(scheme, kButtonFontRui));
    self->buttonHeight = Atoi_1411ADD80(scheme->methods->resource(scheme, kButtonFontHeightRui));
    CopyColor_1401E0850(&self->languageBg, self->methods->color(self, &languageBg, kLangIdBgColor, scheme));
    self->languageHeight = Atoi_1411ADD80(scheme->methods->resource(scheme, kLangIdFontHeight));
    self->methods->setBorder(self, scheme->methods->border(scheme, kButtonDepressedBorder));
    if (!self->font)
        self->font = scheme->methods->font(scheme, kDefault, self->methods->isProportional(self));
    if (!self->fallbackFont)
        self->fallbackFont = scheme->methods->font(scheme, kDefaultVerySmall, self->methods->isProportional(self));
    self->methods->setFont(self, self->font);
}
