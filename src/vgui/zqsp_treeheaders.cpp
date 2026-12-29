#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;

struct Surface
{
    struct Methods
    {
        byte pad[0x70];
        void (*Color)(Surface*, int, int, int, int);
        void* slot;
        void (*Fill)(Surface*, int, int, int, int);
        byte gap[0xb0 - 0x88];
        void (*SetFont)(Surface*, int);
        byte gap2[0x10];
        void (*TextColor)(Surface*, int, int, int, int);
        void (*TextPos)(Surface*, int, int);
        byte gap3[0xf0 - 0xd8];
        void (*Print)(Surface*, const wchar_t*, s64);
        byte gap4[0x2e8 - 0xf8];
        void (*Measure)(Surface*, int, const wchar_t*, int&, int&);
    }* methods;
};
struct Localize
{
    struct Methods
    {
        byte pad[0x68];
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
struct Column
{
    u16 name;
    byte pad[14];
    int flags;
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x7b8 - 0x8];
        void (*CellBounds)(Panel*, int, int, int&, int&, int&, int&);
    }* methods;
    byte pad[0x288 - 8];
    Column* columns;
    s64 capacity, growth;
    int count;
    int spacing;
    int font;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
};
extern "C" Localize* Localize_14D40B388;
extern "C" Surface* Surface_14D40B3B0;
extern "C" void InitSymbols_14047FDC0();
extern "C" void* Symbols_14D40E7D0;
extern "C" const char* Lookup_14033D690(void*, const u16*);
}

// @decomp va=0x14050b230 symbol=PaintTreeHeaders_14050B230 status=cleaned name=TreeList::PaintHeaders subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintTreeHeaders_14050B230(Panel* self)
{
    int width;
    {
        int w, h;
        self->GetSize(w, h);
        width = w;
    }
    for (int i = 0; i < self->count; ++i)
    {
        int left, top, right, bottom;
        self->methods->CellBounds(self, i, -1, left, top, right, bottom);
        if (left >= width)
            continue;

        Surface_14D40B3B0->methods->Color(Surface_14D40B3B0, 0, 0, 0, 255);
        Surface_14D40B3B0->methods->Fill(Surface_14D40B3B0, left, top, right, bottom);
        Surface_14D40B3B0->methods->TextColor(Surface_14D40B3B0, 255, 255, 255, 255);
        u16 id = self->columns[i].name;
        InitSymbols_14047FDC0();
        const char* name = Lookup_14033D690(Symbols_14D40E7D0, &id);
        wchar_t text[1024];
        Localize_14D40B388->methods->Convert(Localize_14D40B388, name, text, sizeof(text));
        int textWidth, textHeight;
        Surface_14D40B3B0->methods->Measure(Surface_14D40B3B0, self->font, text, textWidth, textHeight);
        Surface_14D40B3B0->methods->SetFont(Surface_14D40B3B0, self->font);
        if (self->columns[i].flags & 1)
            Surface_14D40B3B0->methods->TextPos(Surface_14D40B3B0, left, (top + bottom) / 2);
        else
        {
            int clipped = right < width ? right : width;
            Surface_14D40B3B0->methods->TextPos(Surface_14D40B3B0,
                (left + clipped) / 2 - textWidth / 2, (top + bottom) / 2 - textHeight / 2);
        }
        Surface_14D40B3B0->methods->Print(Surface_14D40B3B0, text, int(strlen(name)));
    }
}
