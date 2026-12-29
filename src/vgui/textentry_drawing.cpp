// @decomp-flags /Od
// vgui::TextEntry single character rendering helper
#include "tier0/platform.h"

namespace TextDrawing
{
struct Entry;
struct Methods
{
    void* (*handle)(Entry*);
    void* pad[69];
    bool (*focused)(Entry*);
    void* gap[241];
    bool (*range)(Entry*, int*, int*);
};
struct Entry
{
    Methods* methods;
    u8 pad[0x4b8];
    u16 symbol;
    u8 gap[6];
    int height;
    u8 gap2[36];
    u32 selection, selectedText, inactiveSelection;
};
struct Surface;
struct SurfaceMethods
{
    void* pad[13];
    void (*color)(Surface*, u32);
    void* pad1[2];
    void (*fill)(Surface*, int, int, int, int);
    void* pad2[7];
    void (*textColor)(Surface*, u32);
    void* pad3;
    void (*position)(Surface*, int, int);
    void* pad4[8];
    void (*draw)(Surface*, u16);
    void* pad5[52];
    int (*height)(Surface*, int);
};
struct Surface { SurfaceMethods* methods; };
struct Input;
struct InputMethods
{
    void* reserved[4];
    void* (*focus)(Input*);
};
struct Input { InputMethods* methods; };
struct Panels;
struct PanelMethods
{
    void* pad[42];
    bool (*child)(Panels*, void*, void*);
};
struct Panels { PanelMethods* methods; };
struct Drawing
{
    bool focused;
    u8 child;
    u32 color;
    int end, start, active, width, height;
    Surface* font;
    Input* input;
    void* focus;
    Panels* panels;
    Surface *background, *rect, *foreground, *restore, *position, *glyph;
};
}
using namespace TextDrawing;

extern "C" Surface* Surface_1401FD8E0();
extern "C" Input* GetInput_1401FD8C0();
extern "C" Panels* Panels_14027EC40();
extern "C" int Advance_1404F0A40(int, u16, u16, int);
extern "C" int IsControl_1411BBDEC(u16);
extern "C" void ColorInit_1401F8F90(u32*);
extern "C" void Assign_1401E0850(u32*, const u32*);
extern "C" u32* TextColor_1404C91D0(Entry*, u32*);

// @decomp va=0x1404f1d90 symbol=TextEntry_DrawCharacter status=cleaned name=shared_vfunc_4f1d90 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int TextEntry_DrawCharacter(Entry* self, u16 ch, int font, int index, int x, int y)
{
    Drawing d;
    u32 original;
    d.width = Advance_1404F0A40(font, ch, self->symbol, self->height);
    d.font = Surface_1401FD8E0();
    d.height = d.font->methods->height(d.font, font);
    if (!IsControl_1411BBDEC(ch))
    {
        d.start = -1;
        d.end = -1;
        self->methods->range(self, &d.start, &d.end);
        if (index >= d.start && index < d.end)
        {
            d.input = GetInput_1401FD8C0();
            d.focus = d.input->methods->focus(d.input);
            ColorInit_1401F8F90(&d.color);
            d.focused = self->methods->focused(self);
            if (d.focus && (d.panels = Panels_14027EC40(), d.panels->methods->child(d.panels, d.focus, self->methods->handle(self))))
                d.active = 1;
            else
                d.active = 0;
            d.child = (u8)d.active;
            if (d.focused || d.child)
                Assign_1401E0850(&d.color, &self->selection);
            else
                Assign_1401E0850(&d.color, &self->inactiveSelection);
            d.background = Surface_1401FD8E0();
            d.background->methods->color(d.background, d.color);
            d.rect = Surface_1401FD8E0();
            d.rect->methods->fill(d.rect, x, y, x + d.width, y + d.height + 1);
            d.foreground = Surface_1401FD8E0();
            d.foreground->methods->textColor(d.foreground, self->selectedText);
        }
        if (index == d.end)
        {
            d.restore = Surface_1401FD8E0();
            d.restore->methods->textColor(d.restore, *TextColor_1404C91D0(self, &original));
        }
        d.position = Surface_1401FD8E0();
        d.position->methods->position(d.position, x, y);
        d.glyph = Surface_1401FD8E0();
        d.glyph->methods->draw(d.glyph, ch);
        return d.width;
    }
    return 0;
}
