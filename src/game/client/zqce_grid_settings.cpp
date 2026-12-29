// Client UI: applies KeyValues settings to a GridButtonListPanel.
// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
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

struct Layout
{
    struct Methods { void* slots[6]; void (*Apply)(Layout*, KeyValues*); }* methods;
};
struct Scheme
{
    struct Methods { void* slots[11]; int (*Scale)(Scheme*, int); }* methods;
};
struct KeySystem
{
    struct Methods { void* slots[2]; void (*Free)(KeySystem*, KeyValues*); }* methods;
};
struct Panel
{
    byte pad[0xec];
    short left, top, right, bottom;
    byte pad2[6];
    byte pin;
    byte pad3[5];
    byte resize;
};
struct Grid
{
    byte pad[0x280];
    Layout* layout;
    byte pad2[0x70];
    Panel* viewport;
    Panel* scrollbar;
    KeyValues* buttons;
    int rows, columns, spacing, scrollSpacing, scrollWidth, width, height;
    byte pad3[0x24];
    bool selectOnNav;
};
extern "C" Scheme* g_Scheme_14D40B3A8;
extern "C" KeySystem g_Keys_141F105C0;
extern "C" void ApplyBase_1404CA510(Grid*, KeyValues*);
extern "C" void Delete_140473210(KeyValues*);
extern "C" KeyValues* Copy_140475760(KeyValues*);
extern "C" void SetWidth_1404C8CD0(Grid*, int);
extern "C" void SetHeight_1404C8D80(Grid*, int);

static FORCEINLINE int ReadScaled(KeyValues* settings, const char* name)
{
    auto* scheme = g_Scheme_14D40B3A8;
    auto* value = FindKey_1404744E0(settings, name, false);
    return scheme->methods->Scale(scheme, value ? ReadInt(value) : 0);
}
}

// @decomp va=0x14092f7e0 symbol=GridListApplySettings_14092F7E0 status=cleaned name=GridButtonListPanel::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void GridListApplySettings_14092F7E0(Grid* self, KeyValues* settings)
{
    ApplyBase_1404CA510(self, settings);
    self->layout->methods->Apply(self->layout, settings);
    auto* value = FindKey_1404744E0(settings, "rows", false);
    self->rows = value ? ReadInt(value) : 1;
    value = FindKey_1404744E0(settings, "columns", false);
    self->columns = value ? ReadInt(value) : 1;
    self->spacing = ReadScaled(settings, "buttonSpacing");
    self->scrollSpacing = ReadScaled(settings, "scrollbarSpacing");
    if (auto* old = self->buttons)
    {
        Delete_140473210(old);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, old);
        self->buttons = nullptr;
    }
    if (auto* button = FindKey_1404744E0(settings, "ButtonSettings", false))
    {
        self->buttons = Copy_140475760(button);
        self->width = ReadScaled(self->buttons, "wide");
        self->height = ReadScaled(self->buttons, "tall");
    }
    int columns = self->columns;
    int contentWidth = columns * self->width + (columns - 1) * self->spacing + self->scrollWidth;
    SetWidth_1404C8CD0(self, _mm_cvtsi128_si32(_mm_cvtsi32_si128(contentWidth)) + self->scrollSpacing);
    int rows = self->rows;
    SetHeight_1404C8D80(self, rows * self->height + (rows - 1) * self->spacing);
    value = FindKey_1404744E0(settings, "scrollbarOnLeft", false);
    int onLeft = value ? ReadInt(value) : 0;
    if (onLeft)
    {
        int offset = self->scrollWidth;
        auto* bar = self->scrollbar;
        bar->resize = (bar->resize & 0xf2) | 2;
        bar->left = 0;
        bar->top = 0;
        bar->bottom = 0;
        bar->right = -offset;
        bar->pin &= 0xf0;
        int space = self->scrollWidth;
        auto* panel = self->viewport;
        panel->pin &= 0xf0;
        panel->resize = (panel->resize & 0xf3) | 3;
        panel->left = space;
        panel->top = 0;
        panel->right = 0;
        panel->bottom = 0;
    }
    else
    {
        int offset = self->scrollWidth;
        auto* bar = self->scrollbar;
        bar->resize = (bar->resize & 0xf2) | 2;
        bar->left = 0;
        bar->top = 0;
        bar->bottom = 0;
        bar->right = -offset;
        bar->pin = (bar->pin & 0xf1) | 1;
        int space = -self->scrollWidth;
        auto* panel = self->viewport;
        panel->pin &= 0xf0;
        panel->resize = (panel->resize & 0xf3) | 3;
        panel->left = 0;
        panel->top = 0;
        panel->right = space;
        panel->bottom = 0;
    }
    value = FindKey_1404744E0(settings, "selectOnDpadNav", false);
    self->selectOnNav = (value ? ReadInt(value) : 0) != 0;
}
