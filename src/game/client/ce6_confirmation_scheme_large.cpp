#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::GenericConfirmation::ApplySchemeSettings.
// ---------------------------------------------------------------------------

namespace
{
struct Color
{
    u32 rgba;
    Color() : rgba(0) {}
};
struct Scheme
{
    struct Methods
    {
        void* reserved;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* getBorder;
        int (*GetFont)(Scheme*, const char*, bool);
        void* getFontName;
        Color (*GetColor)(Scheme*, const char*, Color);
    }* methods;

    const char* Read(const char* name)
    {
        return methods->GetResourceString(this, name);
    }
};
struct SchemeManager
{
    struct Methods
    {
        void* reserved[11];
        int (*Scale)(SchemeManager*, int);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* reserved[40];
        void (*SetTextureFile)(Surface*, int, const char*, int, bool);
        void* pad[11];
        int (*CreateTexture)(Surface*, bool);
        void* fonts[107];
        u16 (*GetRuiFont)(Surface*, const char*);
    }* methods;
};
extern "C" SchemeManager* g_Schemes_14D40B3A8;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" int ParseInt_1411ADD80(const char*);

static FORCEINLINE int Scaled(Scheme* scheme, const char* name)
{
    SchemeManager* manager = g_Schemes_14D40B3A8;
    auto* methods = manager->methods;
    return methods->Scale(manager, ParseInt_1411ADD80(scheme->Read(name)));
}

struct Confirmation
{
    byte pad[0x78d];
    bool dirty;
    int font;
    u16 ruiFont;
    int ruiHeight;
    int textOffset, iconOffset;
};
extern "C" void ApplyBase_140928A40(Confirmation*, Scheme*);
extern "C" void UpdateText_140940290(Confirmation*);
extern "C" void UpdateLayout_140940160(Confirmation*);
}

// @decomp va=0x14093fcb0 symbol=ConfirmationApplyScheme_14093FCB0 status=cleaned name=BaseModUI::GenericConfirmation::ApplySchemeSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void ConfirmationApplyScheme_14093FCB0(Confirmation* __restrict panel, Scheme* scheme)
{
    ApplyBase_140928A40(panel, scheme);
    auto* methods = scheme->methods;
    panel->font = methods->GetFont(scheme, scheme->Read("ConfirmationDialog.TextFont"), true);
    Surface* surface = g_Surface_14D40B3B0;
    auto* surfaceMethods = surface->methods;
    panel->ruiFont = surfaceMethods->GetRuiFont(surface, scheme->Read("ConfirmationDialog.TextFontRui"));
    panel->ruiHeight = ParseInt_1411ADD80(scheme->Read("ConfirmationDialog.TextFontRuiHeight"));
    panel->textOffset = Scaled(scheme, "ConfirmationDialog.TextOffsetX");
    panel->iconOffset = Scaled(scheme, "ConfirmationDialog.IconOffsetY");
    panel->dirty = true;
    UpdateText_140940290(panel);
    UpdateLayout_140940160(panel);
}
