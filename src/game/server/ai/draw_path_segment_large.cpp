// Server AI navigation path segment debug draw helper.
namespace AIDraw
{
struct Vector { float x, y, z; };
struct Point { int index; Vector pos; };
struct Color { unsigned char r, g, b; };
extern Color colors_142854750[];
extern void DrawLine_140F326F0(void*, const Vector&, const Vector&, int, int, int);

static __forceinline void DrawMarker(void* self, const Point& pt, const Color& color, bool reverse)
{
    if (pt.index < 0)
    {
        float left = pt.pos.x - 10.0f;
        float right = pt.pos.x + 10.0f;
        struct alignas(16) Position : Vector {};
        Position points[3];
        Vector& a = points[reverse ? 1 : 2];
        Vector& b = points[reverse ? 2 : 1];
        a.z = b.z = pt.pos.z;
        a.x = left;
        b.x = right;
        a.y = pt.pos.y - 10.0f;
        b.y = pt.pos.y + 10.0f;
        DrawLine_140F326F0(self, a, b, color.r, color.g, color.b);
        a.x = left + 20.0f;
        b.x = right - 20.0f;
        DrawLine_140F326F0(self, a, b, color.r, color.g, color.b);
    }
}
}
using namespace AIDraw;

// @decomp va=0x140f31e90 symbol=AI_DrawPathSegment_140F31E90 status=cleaned name=AI_DrawPathSegment subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_DrawPathSegment_140F31E90(void* self, const Vector& start, const Vector& middle, const Vector& end, const Point& from, const Point& to, unsigned char index)
{
    const Color& color = colors_142854750[index];
    DrawLine_140F326F0(self, start, middle, color.r, color.g, color.b);
    DrawLine_140F326F0(self, middle, end, color.r, color.g, color.b);
    DrawMarker(self, from, color, false);
    DrawMarker(self, to, color, true);
}
