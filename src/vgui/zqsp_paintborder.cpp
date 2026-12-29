#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
extern "C" Object* Surface_14D410958;
struct Line
{
    byte r, g, b, a;
    int start, end;
};
struct Side
{
    int count;
    Line* lines;
};
struct Border
{
    byte pad[0x20];
    Side left, top, right, bottom;
};

static FORCEINLINE void Color(Line& line)
{
    Call<0x70, void>(Surface_14D410958, int(line.r), int(line.g), int(line.b), int(line.a));
}

static FORCEINLINE void Rect(int x0, int y0, int x1, int y1)
{
    Call<0x80, void>(Surface_14D410958, x0, y0, x1, y1);
}
}

// @decomp va=0x14051a3d0 symbol=PaintBorder_14051A3D0 status=cleaned name=Border::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintBorder_14051A3D0(Border* border, int x, int y, int right, int bottom, int side, int gapStart, int gapEnd)
{
    for (int i = 0; i < border->left.count; ++i)
    {
        Line& line = border->left.lines[i];
        Color(line);
        if (side == 0)
        {
            if (gapStart > 0)
                Rect(x + i, y + line.start, x + i + 1, y + gapStart);
            if (gapEnd < bottom - line.end)
                Rect(x + i, y + gapEnd + 1, x + i + 1, bottom - line.end);
        }
        else
            Rect(x + i, y + line.start, x + i + 1, bottom - line.end);
    }
    for (int i = 0; i < border->top.count; ++i)
    {
        Line& line = border->top.lines[i];
        Color(line);
        if (side == 1)
        {
            if (gapStart > 0)
                Rect(x + line.start, y + i, x + gapStart, y + i + 1);
            if (gapEnd < right - line.end)
                Rect(x + gapEnd + 1, y + i, right - line.end, y + i + 1);
        }
        else
            Rect(x + line.start, y + i, right - line.end, y + i + 1);
    }
    for (int i = 0; i < border->right.count; ++i)
    {
        Line& line = border->right.lines[i];
        Color(line);
        Rect(right - i - 1, y + line.start, right - i, bottom - line.end);
    }
    for (int i = 0; i < border->bottom.count; ++i)
    {
        Line& line = border->bottom.lines[i];
        Color(line);
        Rect(x + line.start, bottom - i - 1, right - line.end, bottom - i);
    }
}
