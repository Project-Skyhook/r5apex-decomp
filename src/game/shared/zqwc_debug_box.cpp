// Weapons and combat: renders a debug box range overlay.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Context
{
    unsigned char pad[0x50];
    float time;
};
struct Color { unsigned char r, g, b, a; };
struct BoxRange
{
    unsigned char pad[0x78];
    Vector mins, maxs;
    int index;
};
struct Matrix { float m[3][4]; };
extern "C" void GetTransform_140B18150(Context*, int, float, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" void AngleMatrix_14042CFC0(const Vector*, Matrix*);
extern "C" void DrawBox_1403371E0(const Matrix*, const Vector*, const Vector*, Color, bool);
}

// @decomp va=0x140ab34c0 symbol=DrawBoxRange_140AB34C0 status=cleaned name=DrawBoxRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DrawBoxRange_140AB34C0(const BoxRange* range, Context* context)
{
    Matrix transform;
    Vector angles;
    GetTransform_140B18150(context, range->index, context->time, &transform);
    MatrixAngles_14042AAA0(&transform, &angles);
    Color color = { 192, 192, 0, 255 };
    Matrix oriented;
    AngleMatrix_14042CFC0((Vector*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)&angles)), &oriented);
    oriented.m[0][3] = transform.m[0][3];
    oriented.m[1][3] = transform.m[1][3];
    oriented.m[2][3] = transform.m[2][3];
    DrawBox_1403371E0(&oriented, &range->mins, &range->maxs, color, false);
}


