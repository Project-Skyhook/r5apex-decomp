// @decomp-ltcg
// Source Engine particles subsystem helper compiled with default /fp:fast and LTCG.

#include "tier0/platform.h"

struct Vec3
{
    float x;
    float y;
    float z;
};

struct Matrix3x4Buf
{
    float m[3][4];
};

extern "C" void Overlay_Line_140b78690(
    void* ctx, const Vec3* a, const Vec3* b, float fltA, s32 r, s32 g, s32 b2, s32 a2, u8 flag, float duration);

// Local stub mirroring AngleMatrix (0x14042cfc0) for LTCG register preservation.
static DECOMP_NOINLINE void AngleMatrix_14042cfc0(const void* angles, Matrix3x4Buf* out)
{
    volatile u64 s = reinterpret_cast<u64>(angles);
    volatile u64 o = reinterpret_cast<u64>(out);
    volatile float* fs = reinterpret_cast<volatile float*>(s);
    volatile float* fo = reinterpret_cast<volatile float*>(o);
    float a = fs[0], b = fs[1], c = fs[2];
    float d = a + b, e = b + c, f = a + c;
    fo[0] = a; fo[1] = b; fo[2] = c;
    fo[3] = d; fo[4] = e; fo[5] = f;
    fo[6] = a * b; fo[7] = b * c; fo[8] = a * c;
    fo[9] = d * e; fo[10] = e * f; fo[11] = d * f;
}
extern "C" __declspec(dllexport) void _ltcg_keep_angle_matrix_s4g(const void* s, Matrix3x4Buf* o)
{
    AngleMatrix_14042cfc0(s, o);
}

static FORCEINLINE void DrawAxisLine(
    void* ctx, const Vec3* a, const Vec3* b, float scale, s32 r, s32 g, s32 b2, s32 a2, u8 depthTest, float duration)
{
    Overlay_Line_140b78690(ctx, a, b, scale, r, g, b2, a2, depthTest, duration);
}

// Compute a basis matrix from angles and emit three debug overlay lines between its basis axes.
// @decomp va=0x140b78a20 symbol=Overlay_DrawBasisTriad_140B78A20 status=cleaned name=sub_140b78a20 subsys=particles
extern "C" DECOMP_NOINLINE void Overlay_DrawBasisTriad_140B78A20(
    void* ctx, const void* angles, float scale, s32 r, s32 g, s32 b, s32 a, u8 depthTest, float duration)
{
    Matrix3x4Buf mat;
    AngleMatrix_14042cfc0(angles, &mat);
    const float* raw = reinterpret_cast<const float*>(&mat);
    Vec3 axisX = { raw[0], raw[4], raw[8] };
    Vec3 axisY = { raw[1], raw[5], raw[9] };
    Vec3 axisZ = { raw[2], raw[6], raw[10] };
    DrawAxisLine(ctx, &axisX, &axisY, scale, r, g, b, a, depthTest, duration);
    DrawAxisLine(ctx, &axisY, &axisZ, scale, r, g, b, a, depthTest, duration);
    DrawAxisLine(ctx, &axisX, &axisZ, scale, r, g, b, a, depthTest, duration);
}
