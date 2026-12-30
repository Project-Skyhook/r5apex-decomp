// @decomp-ltcg
#include "tier1/stricmp.h"

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

namespace
{
struct Scheme
{
    struct Methods
    {
        void* pad;
        const char* (*Read)(Scheme*, const char*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* pad[0x500 / 8];
        u16 (*FindFont)(Surface*, const char*);
    }* methods;
};
struct Localization
{
    struct Methods
    {
        void* pad[20];
        const char* (*Language)(Localization*);
    }* methods;
};
struct Caption
{
    byte pad[0x2fc];
    u16 font;
    int height, large, huge;
    byte pad2[0x329 - 0x30c];
    bool dirty;
    byte pad3[0x3e1 - 0x32a];
    bool cjk;
};

extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Localization* g_Localize_14D40B3A8;
extern "C" bool g_Checked_1696DDC61;
extern "C" bool g_IsCJK_1696DDCA8;
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" void BaseApplyScheme_1404C98C0(Caption*, Scheme*);
extern "C" void Refresh_1406F8310(void*);
}

// @decomp va=0x1406f7870 symbol=ApplyCaptionScheme_1406F7870 status=cleaned name=ApplyCaptionScheme subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyCaptionScheme_1406F7870(Caption* self, Scheme* scheme)
{
    BaseApplyScheme_1404C98C0(self, scheme);
    self->dirty = true;
    Surface* surface = g_Surface_14D40B3B0;
    self->font = surface->methods->FindFont(surface, scheme->methods->Read(scheme, "ClosedCaption.RuiFont"));
    self->height = ParseInt_1411ADD80(scheme->methods->Read(scheme, "ClosedCaption.RuiFontHeight"));
    self->large = ParseInt_1411ADD80(scheme->methods->Read(scheme, "ClosedCaption.RuiFontHeightLarge"));
    self->huge = ParseInt_1411ADD80(scheme->methods->Read(scheme, "ClosedCaption.RuiFontHeightHuge"));
    Refresh_1406F8310(reinterpret_cast<byte*>(self) - 0x50);
    if (!g_Checked_1696DDC61)
    {
        g_Checked_1696DDC61 = true;
        const char* lang = g_Localize_14D40B3A8->methods->Language(g_Localize_14D40B3A8);
        if (lang && (!Compare_140466D30(lang, "japanese") ||
                     !Compare_140466D30(lang, "schinese") ||
                     !Compare_140466D30(lang, "tchinese")))
            g_IsCJK_1696DDCA8 = true;
    }
    self->cjk = g_IsCJK_1696DDCA8;
}
