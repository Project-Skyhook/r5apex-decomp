#include <cstring>
#include "mathlib/vector.h"
#include "tier1/convar_ref.h"

namespace
{
using ConsoleVariable::ConVar;
struct Matrix { float m[3][4]; };

#pragma pack(push,4)
// Copy pitch and yaw together without changing their bit patterns.
struct PackedAngles
{
    double xyBits;
    float z;
};
#pragma pack(pop)
struct Entity
{
    struct Methods
    {
        void* reserved[0x8a0 / 8];
        void (*GetBounds)(Entity*, Vector&, Vector&);
        void* reserved8a8[3];
        int (*GetType)(Entity*);
    }* methods;
    byte base[0x230 - 8];
    u32 flags;
    byte pad234[0x450 - 0x234];
    Vector origin;
    PackedAngles angles;
    byte pad468[0x5e0 - 0x468];
    int overlays;
};
struct Overlay
{
    struct Methods
    {
        void* reserved;
        void (*Box)(Overlay*, const Matrix&, const Vector&, const Vector&, int, int, int, int, bool, float);
    }* methods;
};
extern "C"
{
    void DrawBaseOverlay_140CE57B0(Entity*);
    void CalcAbsPosition_140D00790(Entity*);
    void AngleMatrix_14042CFC0(const Vector&, Matrix& matrix);
    void AngleVectors_14042C150(const Vector&, Vector&);
    void DrawArrow_140B77080(const Vector&, const Vector&, float, int, int, int, int, bool, float);
    void DrawDetails_140E167E0(Entity*, int, bool, float);
    void Circle_140B78690(const Vector&, const Vector&, const Vector&, float, int, int, int, int, bool, float);

    extern const float g_One_1415BB7F4;
    extern Overlay* g_Overlay_14D4ECC50;
    extern ConVar* g_Depth_14234A6C8;
    extern ConVar* g_Details_1427A6228;
    extern ConVar* g_Ranges_1427B95F8;
    extern ConVar* g_RangeMode_1427AC9F8;
    extern int g_DefaultMode_14131BA38[];
    extern ConVar* g_Near_14131B980[];
    extern ConVar* g_Far_14131B870[];
    extern ConVar* g_Minimum_14131B998[];
    extern ConVar* g_Maximum_14131B888[];
}
}

// @decomp va=0x140e16390 size=1087 symbol=DrawRangeOverlays_140E16390 status=cleaned name=DrawRangeOverlays subsys=server_and_world
extern "C" DECOMP_NOINLINE void DrawRangeOverlays_140E16390(Entity* self)
{
    DrawBaseOverlay_140CE57B0(self);
    if (!(self->overlays & 4))
        return;

    struct Bounds
    {
        alignas(16) Vector origin, angles, forward, maxs, mins;
        alignas(16) Matrix transform;
    } b;
    Vector &origin = b.origin, &angles = b.angles, &forward = b.forward;
    Vector &mins = b.mins, &maxs = b.maxs;
    self->methods->GetBounds(self, mins, maxs);
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
    origin = self->origin;
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);

    float z = static_cast<const volatile float&>(origin.z);
    const double xy = static_cast<const volatile double&>(self->angles.xyBits);
    std::memcpy(&angles, &xy, sizeof(xy));
    z += g_One_1415BB7F4;
    std::memcpy(&angles.z, &self->angles.z, sizeof(float));
    origin.z = z;

    Matrix& transform = b.transform;
    AngleMatrix_14042CFC0(angles, transform);
    const float x = origin.x, y = origin.y;
    transform.m[0][3] = origin.x;
    transform.m[1][3] = origin.y;
    transform.m[2][3] = z;
    if (g_Overlay_14D4ECC50)
        g_Overlay_14D4ECC50->methods->Box(g_Overlay_14D4ECC50, transform, mins, maxs,
                                         128, 255, 128, 0, !g_Depth_14234A6C8->value, 0.05f);

    AngleVectors_14042C150(angles, forward);
    Vector& end = angles;
    const float length = maxs.x;
    end.x = forward.x * length + x;
    end.y = forward.y * length + y;
    end.z = forward.z * length + z;
    DrawArrow_140B77080(origin, end, length * 0.2f, 128, 255, 128, 0, false, 0.05f);
    if (g_Details_1427A6228->value)
        DrawDetails_140E167E0(self, -1, true, 0.05f);
    if (!g_Ranges_1427B95F8->value)
        return;
    int mode = g_RangeMode_1427AC9F8->value;
    if (mode < 0)
        mode = g_DefaultMode_14131BA38[self->methods->GetType(self)];
    mode = Clamp(mode, 0, 2);

    // Reuse the angle and forward vectors for the two circle axes.
    Vector& axisX = angles;
    Vector& axisY = forward;
    auto resetAxes = [&]()
    {
        axisY.x = 0;
        axisY.y = 1;
        axisY.z = 0;
        axisX.x = 1;
        axisX.y = 0;
        axisX.z = 0;
    };
    {
        const ConVar* __restrict var = g_Near_14131B980[mode];
        const ConVar* __restrict cv = var->parent;
        resetAxes();
        Circle_140B78690(origin, axisX, axisY, cv->number, 150, 255, 150, 0, false, 0.05f);
    }
    {
        const ConVar* __restrict cv = g_Far_14131B870[mode]->parent;
        resetAxes();
        Circle_140B78690(origin, axisX, axisY, cv->number, 150, 255, 150, 0, false, 0.05f);
    }
    {
        const ConVar* __restrict cv = g_Minimum_14131B998[mode]->parent;
        resetAxes();
        Circle_140B78690(origin, axisX, axisY, cv->number, 255, 150, 150, 0, false, 0.05f);
    }
    {
        const ConVar* __restrict cv = g_Maximum_14131B888[mode]->parent;
        resetAxes();
        Circle_140B78690(origin, axisX, axisY, cv->number, 255, 150, 150, 0, false, 0.05f);
    }
}
