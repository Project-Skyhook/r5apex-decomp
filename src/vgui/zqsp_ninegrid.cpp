// @decomp-flags /fp:precise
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
struct Vertex
{
    float x, y, u, v;
};
struct Color { byte r, g, b, a; };
struct Border
{
    byte pad[0x2c];
    int edgeHeight, edgeWidth;
    int texture;
    float u, v;
    const char* name;
    bool reserved;
    Color color;
};
extern "C" Object* Surface_14D410958;
}

// @decomp va=0x1405224c0 symbol=DrawNineGrid_1405224C0 status=cleaned name=DrawNineGrid subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawNineGrid_1405224C0(Border* self, int, int y, int width, int height)
{
    if (!self->name || !self->name[0])
        return;
    Call<0x68, void>(Surface_14D410958, self->color);
    Call<0x158, void>(Surface_14D410958, self->texture);
    float v = 0.f;
    for (int row = 0; row < 3; ++row)
    {
        int x = 0;
        float u = 0.f;
        int h = self->edgeHeight;
        float dv;
        if (row == 0 || row == 2)
            dv = self->v;
        else
        {
            h = height - 2 * h;
            h = h >= 0 ? h : 0;
            double middle = 1.0 - 2.f * self->v;
            dv = float(middle > 0 ? middle : 0);
        }
        int col = 0;
        float bottom = float(y) + float(h);
        float v1 = v + dv;
        do
        {
            int w = self->edgeWidth;
            float du;
            if (col == 0 || col == 2)
                du = self->u;
            else
            {
                w = width - 2 * w;
                w = w >= 0 ? w : 0;
                double middle = 1.0 - 2.f * self->u;
                du = float(middle > 0 ? middle : 0);
            }
            float right = float(x) + float(w);
            float u1 = u + du;
            Vertex rect[4] = {
                {float(x), float(y), u, v},
                {right, float(y), u1, v},
                {right, bottom, u1, v1},
                {float(x), bottom, u, v1}
            };
            Call<0x408, void>(Surface_14D410958, 4, rect);
            x = int(right);
            u = u1;
        } while (++col < 3);
        y = int(bottom);
        v = v1;
    }
    Call<0x158, void>(Surface_14D410958, 0);
}
