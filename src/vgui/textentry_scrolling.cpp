// @decomp-flags /Od
// vgui::TextEntry scrollbar layout helper
#include "tier0/platform.h"

namespace TextScrolling
{
template<class Base, int N> struct Slots : Slots<Base, N - 1>
{
    virtual void Reserved(Slots<Base, N>*) = 0;
};
template<class Base> struct Slots<Base, 0> : Base {};
struct Root {};
struct Panel : Slots<Root, 5> { virtual void Repaint() = 0; };
struct Control : Slots<Panel, 56> { virtual void SetEnabled(bool) = 0; };
struct Layout : Slots<Control, 9> { virtual void InvalidateLayout(bool, bool) = 0; };
struct Range : Slots<Layout, 166>
{
    virtual void SetValue(int) = 0;
    virtual int GetValue() = 0;
    virtual void SetRange(int, int) = 0;
    virtual void GetRange(int&, int&) = 0;
    virtual void SetRangeWindow(int) = 0;
};
struct ScrollBar : Slots<Range, 7> { virtual void SetButtonPressedScrollValue(int) = 0; };
struct TextEntry;
struct Methods
{
    void* pad[8];
    void (*insets)(TextEntry*, int*, int*, int*, int*);
};
struct TextEntry
{
    Methods* methods;
    u8 gap[0x460];
    u8 breaks[32];
    u8 gap2[48];
    int font;
    u8 gap3[28];
    ScrollBar* bar;
};
struct Surface;
struct SurfaceMethods
{
    void* pad[88];
    int (*height)(Surface*, int);
};
struct Surface { SurfaceMethods* methods; };
}
using namespace TextScrolling;

extern "C" void GetSize_1404C38E0(TextEntry*, int*, int*);
extern "C" int Width_1404C8C90(ScrollBar*);
extern "C" void SetPos_1404C37E0(ScrollBar*, int, int);
extern "C" void SetSize_1404C3890(ScrollBar*, int, int);
extern "C" Surface* Surface_1401FD8E0();
extern "C" int Count_1401E9530(void*);
extern "C" int Line_1404F7F80(TextEntry*);

// @decomp va=0x1404f4b20 symbol=TextEntry_LayoutScrollBar status=cleaned name=shared_vfunc_4f4b20 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_LayoutScrollBar(TextEntry* self)
{
    if (self->bar)
    {
        int end, start, count, visible, width, height, right, bottom, top;
        int fontHeight, left;
        Surface* surface;
        GetSize_1404C38E0(self, &width, &height);
        self->methods->insets(self, &left, &right, &top, &bottom);
        width -= right;
        SetPos_1404C37E0(self->bar, width - Width_1404C8C90(self->bar), 0);
        SetSize_1404C3890(self->bar, Width_1404C8C90(self->bar), height - bottom - top);
        surface = Surface_1401FD8E0();
        fontHeight = surface->methods->height(surface, self->font);
        visible = height / (fontHeight + 1);
        count = Count_1401E9530(self->breaks);
        if (count <= visible)
        {
            self->bar->SetEnabled(false);
            self->bar->SetRange(0, count);
            self->bar->SetRangeWindow(count);
            self->bar->SetValue(0);
        }
        else
        {
            self->bar->SetRange(0, count);
            self->bar->SetRangeWindow(visible);
            self->bar->SetEnabled(true);
            self->bar->SetButtonPressedScrollValue(1);
            start = self->bar->GetValue();
            end = self->bar->GetValue() + visible;
            if (Line_1404F7F80(self) < start)
            {
                while (Line_1404F7F80(self) < start)
                    --start;
            }
            else if (Line_1404F7F80(self) >= end)
            {
                while (Line_1404F7F80(self) >= end)
                    ++end;
                end -= visible;
                start = end;
            }
            self->bar->SetValue(start);
            self->bar->InvalidateLayout(false, false);
            self->bar->Repaint();
        }
    }
}
