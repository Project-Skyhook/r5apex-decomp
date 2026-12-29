// @decomp-ltcg
#include "tier0/platform.h"

namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[23];
        const char* (*Name)(Panel*);
        void* slots25[216];
        void (*Content)(Panel*, int&, int&);
        void* slot242;
        void (*Invalidate)(Panel*, bool, bool);
        void* slots244[7];
        void (*SetFont)(Panel*, u16);
        void (*SetColor)(Panel*, unsigned);
        void* slot253;
        void (*SetText)(Panel*, int);
        int (*Font)(Panel*);
    }* methods;
};
struct Dialog : Panel {
    byte pad008[0x450];
    int style;
    byte pad45c[4];
    wchar_t title[256];
    byte pad660[0x18];
    int unitW, unitH;
    byte pad680[8];
    int width, height;
    byte pad690[0x90];
    Panel* label;
    const char* name;
    byte pad730[0x5d];
    bool ready;
    byte pad78e[2];
    int text;
    u16 font;
    unsigned color;
    int offsetX, offsetY;
};
struct Localize;
struct Engine;
struct LocalizeMethods {
    void* pad00[0x58 / 8];
    const wchar_t* (*Find)(Localize*, const char*);
    void* pad60;
    void (*Convert)(Localize*, const char*, wchar_t*, int);
};
struct EngineMethods {
    void* pad00[0x820 / 8];
    void (*GetLanguage)(Engine*, char*, int);
};
struct Localize { LocalizeMethods* methods; };
struct Engine { EngineMethods* methods; };

extern "C" Localize* g_Localize_14D40B388;
extern "C" Engine* g_Engine_14D415040;
extern "C" void CopyWide_1411BC214(wchar_t*, const wchar_t*, size_t);
extern "C" int IsSpace_1411BBE04(wint_t);
extern "C" int IsAlpha_1411BBDD0(wint_t);
extern "C" wint_t ToUpper_1411C33E8(wint_t);
extern "C" wint_t ToLower_1411C31E8(wint_t);

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareLanguage(const unsigned char* lhs, const unsigned char* rhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs += 2;
        rhs += 2;
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

static __declspec(noinline) void Dialog_SetTitle_140929760(Dialog* panel, const char* name, void*, void*, int width, int height, bool) {
    if (name) {
        const wchar_t* translated = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, name);
        wchar_t* title = panel->title;
        if (translated) {
            CopyWide_1411BC214(title, translated, 256);
            title[255] = 0;
        } else {
            g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, name, title, sizeof(panel->title));
        }
        uint64 length = -1;
        do { ++length; } while (title[length]);
        char language[64];
        g_Engine_14D415040->methods->GetLanguage(g_Engine_14D415040, language, sizeof(language));
        if (!language[0] || CompareLanguage(reinterpret_cast<const unsigned char*>(language), reinterpret_cast<const unsigned char*>("english")) == 0) {
            if (panel->style == 2) {
                bool capitalize = true;
                for (int64 remaining = static_cast<int>(length); remaining > 0; --remaining, ++title) {
                    if (IsSpace_1411BBE04(*title)) {
                        capitalize = true;
                    } else if (IsAlpha_1411BBDD0(*title)) {
                        if (capitalize) {
                            *title = ToUpper_1411C33E8(*title);
                            capitalize = false;
                        } else {
                            *title = ToLower_1411C31E8(*title);
                        }
                    }
                }
            } else {
                for (int64 remaining = static_cast<int>(length); remaining > 0; --remaining, ++title) {
                    *title = ToUpper_1411C33E8(*title);
                }
            }
        }
    }
    if (width)
        panel->width = width;
    if (height)
        panel->height = height;
}

namespace {
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void (*GetPos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*GetSize)(PanelSystem*, void*, int&, int&);
        void* slots13[20];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[43];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" const char module_167F4FAF0[];

extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);
static FORCEINLINE int Count(Panel* owner)
{
    auto panels = panels_14D40B358;
    return panels ? panels->methods->Count(panels, owner->methods->Handle(owner)) : 0;
}
static FORCEINLINE Panel* Child(Panel* owner, int i)
{
    auto panels = panels_14D40B358;
    return panels->methods->Lookup(panels, panels->methods->Child(panels, owner->methods->Handle(owner), i), module_167F4FAF0);
}
static FORCEINLINE void GetSize(Panel* panel, int& wide, int& tall)
{
    auto panels = panels_14D40B358;
    panels->methods->GetSize(panels, panel->methods->Handle(panel), wide, tall);
}
static FORCEINLINE void GetPos(Panel* panel, int& x, int& y)
{
    auto panels = panels_14D40B358;
    panels->methods->GetPos(panels, panel->methods->Handle(panel), x, y);
}
}


namespace {
struct Surface {
    struct Methods {
        void* slots[88];
        int (*FontTall)(Surface*, int);
    }* methods;
};
extern "C" Surface* surface_14D40B3B0;
extern "C" Panel* root_14D4DCFE8;
extern "C" void Wrap_1404AE1E0(Panel*, bool);
extern "C" void SetWidth_1404C8CD0(Panel*, int);
extern "C" void Arrange_140929960(Dialog*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" Panel* Cast_14119FA5C(Panel*, int, void*, void*, int);
extern "C" byte type_1428825B0;
extern "C" byte type_142886C50;
}

static FORCEINLINE void SetPos(Panel* panel, int x, int y)
{
    auto panels = panels_14D40B358;
    panels->methods->SetPos(panels, panel->methods->Handle(panel), x, y);
}

static FORCEINLINE Panel* FindIcon(Dialog* self)
{
    for (int i = 0; i < Count(self); ++i)
    {
        Panel* child = Child(self, i);
        if (child && !Compare_140466D30(child->methods->Name(child), "InfoIcon"))
            return child;
    }
    return nullptr;
}

// @decomp va=0x140940290 symbol=Dialog_Layout_140940290 status=cleaned name=InfoDialog::PerformLayout subsys=hud_and_rui
extern "C" void Dialog_Layout_140940290(Dialog* self)
{
    if (!self->ready)
        return;
    if (self->label)
    {
        self->label->methods->SetText(self->label, self->text);
        self->label->methods->SetFont(self->label, self->font);
        self->label->methods->SetColor(self->label, self->color);
    }
    int screenW, screenH;
    GetSize(root_14D4DCFE8, screenW, screenH);
    int unitW = self->unitW, unitH = self->unitH;
    int baseW = unitW * 7, baseH = unitH * 2;
    int w = 0, h = 0;
    if (self->label)
    {
        self->label->methods->Content(self->label, w, h);
        if (w > baseW)
        {
            Wrap_1404AE1E0(self->label, true);
            SetWidth_1404C8CD0(self->label, baseW);
            self->label->methods->Invalidate(self->label, false, false);
            self->label->methods->Content(self->label, w, h);
        }
    }
    int desiredW = w + unitW / 2 + unitW;
    int desiredH = h + unitH / 2;
    if (baseW < desiredW) baseW = desiredW;
    if (baseH < desiredH) baseH = desiredH;
    Dialog_SetTitle_140929760(self, self->name, nullptr, nullptr, (unitW - 1 + baseW) / unitW, (unitH - 1 + baseH) / unitH, false);
    Arrange_140929960(self);
    int x, y, width, height;
    GetPos(self, x, y);
    GetSize(self, width, height);
    if (self->label)
    {
        int cw, ch;
        self->label->methods->Content(self->label, cw, ch);
        y = (self->name && *self->name ? height - ch - unitH : height - ch) / 2;
        SetBounds_1404C3930(self->label, self->offsetX + unitW, y, cw, ch);
        Panel* icon = FindIcon(self);
        icon = Cast_14119FA5C(icon, 0, &type_1428825B0, &type_142886C50, 0);
        if (icon)
        {
            int font = self->label->methods->Font(self->label);
            int tall = 0;
            if (font)
                tall = surface_14D40B3B0->methods->FontTall(surface_14D40B3B0, font);
            int ix, iy, iw, ih;
            GetPos(icon, ix, iy);
            GetSize(icon, iw, ih);
            SetPos(icon, ix, y + self->offsetY + (tall - ih) / 2);
        }
    }
}
