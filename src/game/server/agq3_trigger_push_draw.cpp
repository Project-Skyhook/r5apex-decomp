// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace TriggerDirection
{
struct Vector
{
    float x, y, z;
    Vector operator+(const Vector& v) const { return {x + v.x, y + v.y, z + v.z}; }
    Vector operator-(const Vector& v) const { return {x - v.x, y - v.y, z - v.z}; }
    Vector operator*(float f) const { return {x * f, y * f, z * f}; }
};

struct Matrix
{
    float m[3][4];
    float Dot(int i, const Vector& v) const
    {
        return m[i][0] * v.x + m[i][1] * v.y + m[i][2] * v.z;
    }
};

struct Overlay
{
    struct Methods
    {
        void* pad[4];
        void (*Triangle)(Overlay*, const Vector&, const Vector&, const Vector&, int, int, int, int, bool, float);
        void (*Line)(Overlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};

extern Overlay* overlay_14D4ECC50;
extern float epsilon_163FEA524;
extern void VectorVectors_14042BA20(const Vector&, Vector&, Vector&);
extern void CalcAbsPosition_140D00790(byte*);

static DECOMP_NOINLINE void VertArrow_140B77620(const Vector& start, const Vector& end, float width,
                                                int r, int g, int b, int a, bool noDepthTest, float duration)
{
    Vector d = end - start;
    float length = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    d = d * (1.f / (length > epsilon_163FEA524 ? length : epsilon_163FEA524));
    Vector right, up;
    VectorVectors_14042BA20(d, right, up);
    Vector base = end - d * width;
    Vector narrow = up * (width * 0.5f);
    Vector wide = up * width;
    Vector p[] = {start - narrow, base - narrow, base - wide, end, base + wide, base + narrow, start + narrow};
    for (int i = 0; i < 6; ++i)
        if (Overlay* o = overlay_14D4ECC50)
            o->methods->Line(o, p[i], p[i + 1], r, g, b, noDepthTest, duration);
    if (a > 0)
    {
        const int faces[][3] = {{4, 3, 2}, {0, 6, 5}, {5, 1, 0}, {2, 3, 4}, {5, 6, 0}, {0, 1, 5}};
        for (const auto& face : faces)
            if (Overlay* o = overlay_14D4ECC50)
                o->methods->Triangle(o, p[face[0]], p[face[1]], p[face[2]], r, g, b, a, noDepthTest, duration);
    }
}

__declspec(dllexport) void DrawTriggerArrow(const Vector& start, const Vector& end, float width,
                                           int r, int g, int b, int a, float duration)
{
    VertArrow_140B77620(start, end, width, r, g, b, a, true, duration);
}
}
using namespace TriggerDirection;

// @decomp va=0x140e2a8b0 symbol=DrawPushDirection_140E2A8B0 status=cleaned name=CTriggerPush::vfunc_34 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DrawPushDirection_140E2A8B0(byte* self)
{
    if (self[0x5e0] & 4)
    {
        if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
            CalcAbsPosition_140D00790(self);
        const Vector& local = *reinterpret_cast<Vector*>(self + 0xce0);
        const Matrix& matrix = *reinterpret_cast<Matrix*>(self + 0x400);
        Vector direction = {matrix.Dot(0, local), matrix.Dot(1, local), matrix.Dot(2, local)};
        using Center = Vector* (*)(byte*, Vector*);
        struct { Vector end, origin, start; } points;
        const Vector& __restrict center = *(*reinterpret_cast<Center**>(self))[168](self, &points.origin);
        points.end.x = center.x + direction.x * 100.f;
        points.end.y = center.y + direction.y * 100.f;
        points.end.z = center.z + direction.z * 100.f;
        VertArrow_140B77620(*(*reinterpret_cast<Center**>(self))[168](self, &points.start), points.end,
                             10.f, 255, 0, 255, 0, true, 0.1f);
    }
}
