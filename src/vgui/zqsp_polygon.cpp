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
struct Vertex { float x, y, u, v; };
struct Point { int x, y; };
struct Window { void* hwnd; void* dc; };
struct Surface { void** methods; byte pad[0x50]; Object* window; };
extern "C"
{
extern Object* Allocator_14D40B538;
Object* InitMemory_140462930();
extern u32 (*GetTextColor_1412961B0)(void*);
extern u32 (*GetBkColor_141296168)(void*);
extern void* (*CreateSolidBrush_141296268)(u32);
extern void* (*SelectObject_141296230)(void*, void*);
extern int (*Polygon_1412961A8)(void*, Point*, int);
extern int (*DeleteObject_141296260)(void*);
}

static FORCEINLINE Object* Memory()
{
    Object* allocator = Allocator_14D40B538;
    if (!allocator)
        Allocator_14D40B538 = allocator = InitMemory_140462930();
    return allocator;
}
static FORCEINLINE void SetColor(Surface* self, u32 color)
{
    Call<0xc8, void>(self, int(byte(color)), int(u16(color) >> 8), int(byte(color >> 16)), 255);
}
}

// @decomp va=0x140514390 symbol=Polygon_140514390 status=cleaned name=Surface::DrawTexturedPolygon subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Polygon_140514390(Surface* self, int count, const Vertex* vertices)
{
    void* dc = Call<0x10, Window*>(self->window)->dc;
    Point* points = Call<8, Point*>(Memory(), sizeof(Point) * count);
    if (points)
    {
        for (int i = 0; i < count; ++i)
        {
            points[i].x = int(vertices[i].x);
            points[i].y = int(vertices[i].y);
        }
        u32 text = GetTextColor_1412961B0(dc);
        u32 background = GetBkColor_141296168(dc);
        SetColor(self, background);
        void* brush = CreateSolidBrush_141296268(background);
        void* previous = SelectObject_141296230(dc, brush);
        Polygon_1412961A8(dc, points, count);
        SelectObject_141296230(dc, previous);
        DeleteObject_141296260(brush);
        Call<0x28, void>(Memory(), points);
        SetColor(self, text);
    }
}
