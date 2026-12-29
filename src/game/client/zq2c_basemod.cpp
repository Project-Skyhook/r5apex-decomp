// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Color
{
    byte r, g, b, a;
    Color() : r(0), g(0), b(0), a(0) {}
};
struct Scheme
{
    virtual void Reserved() = 0;
    virtual const char* Read(const char*) = 0;
    virtual void GetBorder() = 0;
    virtual int GetFont(const char*, bool) = 0;
    virtual void GetFontName() = 0;
    virtual Color GetColor(const char*, Color) = 0;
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

struct BasePanel
{
    struct Methods
    {
        void* reserved[66];
        void (*SetBackground)(BasePanel*, Color);
        void* pad[12];
        void (*SetPaintBackground)(BasePanel*, bool);
    }* methods;
    byte pad[0x2cd];
    bool dirty;
    byte pad2[0x12];
    int logoWidthActual, logoHeightActual;
    byte pad3[0x14];
    int font;
    byte pad4[0x5c];
    int texture;
    byte pad5[0x40];
    int logoX, logoY, logoWidth, logoHeight;
};
struct Engine
{
    struct Methods
    {
        void* reserved[312];
        void (*BackgroundName)(Engine*, char*, int);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" void ApplyBase_1404C98C0(BasePanel*, Scheme*);
extern "C" void UpdateLogo_14092B8C0(BasePanel*);
}

// @decomp va=0x14092c640 symbol=BaseModApplyScheme_14092C640 status=cleaned name=BaseModUI::CBaseModPanel::ApplySchemeSettings subsys=client_entities
extern "C" void BaseModApplyScheme_14092C640(BasePanel* panel, Scheme* scheme)
{
    ApplyBase_1404C98C0(panel, scheme);
    panel->methods->SetPaintBackground(panel, true);
    panel->font = scheme->GetFont("DefaultSystemUI", true);
    auto* methods = panel->methods;
    methods->SetBackground(panel, scheme->GetColor("Blank", Color()));
    char path[260];
    g_Engine_14D415040->methods->BackgroundName(g_Engine_14D415040, path, sizeof(path));
    int texture = g_Surface_14D40B3B0->methods->CreateTexture(g_Surface_14D40B3B0, false);
    panel->texture = texture;
    g_Surface_14D40B3B0->methods->SetTextureFile(g_Surface_14D40B3B0, texture, path, 1, false);
    panel->logoX = Scaled(scheme, "Logo.X");
    panel->logoY = Scaled(scheme, "Logo.Y");
    panel->logoWidth = Scaled(scheme, "Logo.Width");
    panel->logoHeight = Scaled(scheme, "Logo.Height");
    panel->dirty = true;
    panel->logoWidthActual = panel->logoHeightActual = 0;
    UpdateLogo_14092B8C0(panel);
}

