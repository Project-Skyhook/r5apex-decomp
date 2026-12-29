#include "tier0/platform.h"

#include <string.h>
#include <intrin.h>

namespace
{

struct Color { byte r,g,b,a; };
struct KeyValues
{
    byte pad[24];
    union
    {
        int value;
        Color color;
    };
    byte gap[12];
    byte type;
};
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void SetBool(KeyValues* keys, const char* name, bool number)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        key->value = number ? 1 : 0;
        key->type = 2;
    }
}
static FORCEINLINE void Set(KeyValues* keys, const char* name, int number)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
    {
        key->value = number;
        key->type = 2;
    }
}
static FORCEINLINE void Set(KeyValues* keys, const char* name, const char* text)
{
    if (auto key = FindKey_1404744E0(keys, name, true))
        SetString_140474FD0(key, text);
}
struct Manager
{
    struct Table
    {
        void* pad[15];
        void* slot;
        int (*Scale)(Manager*, int, int);
    }* methods;
};
extern "C" Manager* manager_14D40B3A8;
struct Panel
{
    struct Table
    {
        void* pad[24];
        const char* (*Name)(Panel*);
        void* gap;
        int (*Scheme)(Panel*);
    }* methods;
};
struct Panels
{
    struct Table
    {
        void* pad[2];
        void (*SetPos)(Panels*, void*, int, int);
        void* gap[75];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
struct VGui
{
    struct Table
    {
        void* pad[19];
        void* (*Handle)(VGui*, s64);
        void* gap[3];
        void (*Post)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" VGui* vgui_14D40B3C0;
extern "C" Panels* panels_14D40B358;
extern "C" const char module_167F4FAF0[];
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = vgui_14D40B3C0->methods->Handle(vgui_14D40B3C0, id);
        if (handle)
            return panels_14D40B358->methods->Resolve(panels_14D40B358, handle, module_167F4FAF0);
    }
    return nullptr;
}

struct Image
{
    struct Table
    {
        void* pad[36];
        void (*Get)(Image*, char*, int);
    }* methods;
};
struct Label : Panel
{
    byte pad[0x278];
    int alignment;
    Image* image;
    byte gap[0x20];
    int x, y;
    byte gap2[0x10];
    int style;
    s64 associate;
    byte gap3[8];
    const char* font;
    const char* xboxFont;
    byte gap4[6];
    bool wrap, center, unused, wide, unused2, tall, unused3, noShortcut, proportional;
};
extern "C" void Panel_GetSettings_1404CBD80(Panel*, KeyValues*);
static FORCEINLINE int Compare(const char* a, const char* b, size_t length)
{
    size_t i = 0;
    while (length--)
    {
        int x = a[i];
        int y = b[i];
        ++i;
        if (x != y)
        {
            if (x >= 'a' && x <= 'z')
                x -= 32;
            if (y >= 'a' && y <= 'z')
                y -= 32;
            if (x != y)
                return x < y ? -1 : 1;
        }
        if (!x)
            break;
    }
    return 0;
}
}

// @decomp va=0x1404ACF90 symbol=Label_Settings_1404ACF90 status=cleaned name=vgui::Label::GetSettings subsys=vgui_and_input
extern "C" void Label_Settings_1404ACF90(Label* self, KeyValues* keys)
{
    Panel_GetSettings_1404CBD80(self, keys);
    char text[256];
    self->image->methods->Get(self->image, text, 255);
    if (Compare(text, "#var_", 5) == 0)
        Set(keys, "labelText", text + 5);
    else
        Set(keys, "labelText", text);
    const char* alignment;
    switch (self->alignment)
    {
    case 0: alignment = "north-west"; break;
    case 1: alignment = "north"; break;
    case 2: alignment = "north-east"; break;
    case 4: alignment = "center"; break;
    case 5: alignment = "east"; break;
    case 6: alignment = "south-west"; break;
    case 7: alignment = "south"; break;
    case 8: alignment = "south-east"; break;
    default: alignment = "west"; break;
    }
    Set(keys, "textAlignment", alignment);
    if (Resolve(self->associate))
    {
        auto associate = Resolve(self->associate);
        Set(keys, "associate", associate->methods->Name(associate));
    }
    Set(keys, "dulltext", self->style == 1);
    Set(keys, "brighttext", self->style == 2);
    if (self->font)
        Set(keys, "font", self->font);
    if (self->xboxFont)
        Set(keys, "xboxfont", self->xboxFont);
    SetBool(keys, "wrap", self->wrap);
    SetBool(keys, "centerwrap", self->center);
    int x;
    if (self->proportional)
    {
        auto manager = manager_14D40B3A8;
        x = manager->methods->Scale(manager, self->methods->Scheme(self), self->x);
    }
    else
        x = self->x;
    Set(keys, "textinsetx", x);
    int y = self->y;
    if (auto key = FindKey_1404744E0(keys, "textinsety", true))
    {
        key->type = 2;
        key->value = y;
    }
    SetBool(keys, "noshortcutsyntax", self->noShortcut);
    SetBool(keys, "auto_tall_tocontents", self->tall);
    SetBool(keys, "auto_wide_tocontents", self->wide);
    SetBool(keys, "use_proportional_insets", self->proportional);
}
