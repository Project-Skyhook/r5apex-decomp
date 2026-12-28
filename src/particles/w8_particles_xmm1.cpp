// Wave 8 zero-call math, quaternion, matrix, and geometry leaf functions (batch 1).
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <math.h>

extern "C" f32 FastAtan2XM1(f32 y, f32 x);

struct Vec3XM1 { f32 x, y, z; };
struct QuatXM1 { f32 w, x, y, z; }; // note: w at +0x00, x +0x04, y +0x08, z +0x0c

struct Mat3x3XM1
{
    f32 m[3][4];
};

extern f32 g_flMinNormXM1;
extern f32 g_flEpsXM1;
extern f32 g_flNegEpsXM1;

extern "C" {

// ---------------------------------------------------------------------------
// 0x140f797a0 (305B) Quaternion (w,x,y,z) to 3x3 matrix (row stride 16)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f79ad0 (259B) Quat derivative (0.5 * omega * q)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f78650 (305B) Combine weighted state block (0x50 bytes)
// ---------------------------------------------------------------------------
struct MassStateXM1
{
    f32 mass;           // +0x00
    f32 pad04[3];
    Vec3XM1 com;        // +0x10
    f32 pad1c;
    f32 vals[12];       // +0x20..0x4c
};


// ---------------------------------------------------------------------------
// 0x140f75280 (327B) Transform two constraint vectors
// ---------------------------------------------------------------------------
struct BodyXformXM1
{
    u8 _pad00[0x60];
    f32 m[3][4];        // +0x60
};

struct JointObjXM1
{
    u8 _pad00[0x40];
    BodyXformXM1* pA;   // +0x40
    u8 _pad48[0x10];
    BodyXformXM1* pB;   // +0x58
    u8 _pad60[0x60];
    Vec3XM1 vA;         // +0xc0
    u8 _padCC[0x04];
    Vec3XM1 vB;         // +0xd0
};


// ---------------------------------------------------------------------------
// 0x140f74a90 (380B)
// ---------------------------------------------------------------------------
struct JointAngleObjXM1
{
    u8 _pad00[0x40];
    BodyXformXM1* pA;   // +0x40
    u8 _pad48[0x10];
    BodyXformXM1* pB;   // +0x58
    u8 _pad60[0x70];
    Vec3XM1 vB;         // +0xd0
    u8 _padDC[0x14];
    Vec3XM1 axis1;      // +0xf0
    u8 _padFC[0x04];
    Vec3XM1 axis2;      // +0x100
};


// ---------------------------------------------------------------------------
// 0x140f703e0 (323B) Sphere-sphere overlap & contact info
// ---------------------------------------------------------------------------
struct SphereContactXM1
{
    Vec3XM1 point;      // +0x00
    f32 pad0c;
    Vec3XM1 normal;     // +0x10
    f32 pad1c;
    f32 depth;          // +0x20
};


// ---------------------------------------------------------------------------
// 0x140f70530 (338B) Closest points params between two lines
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f4d8f0 (291B) Weighted normalized half-vector (2D->3D)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f434c0 (297B) Point-in-triangle-2D barycentric Z interpolation
// ---------------------------------------------------------------------------
// @decomp va=0x140f434c0 symbol=Tri2D_SampleHeightXM1 status=cleaned name=Tri2D_SampleHeightXM1 subsys=particles
bool Tri2D_SampleHeightXM1(
    const Vec3XM1* p,
    const Vec3XM1* a, const Vec3XM1* b, const Vec3XM1* c,
    f32* outZ)
{
    f32 abx = b->x - a->x;
    f32 aby = b->y - a->y;
    f32 acx = c->x - a->x;
    f32 acy = c->y - a->y;
    f32 area = acy * abx - acx * aby;
    if (area < 1e-3f)
        return false;

    f32 invArea = 1.0f / area;
    f32 v = ((p->y - a->y) * abx - (p->x - a->x) * aby) * invArea;
    f32 u = ((p->y - b->y) * (c->x - b->x) - (p->x - b->x) * (c->y - b->y)) * invArea;
    f32 w = 1.0f - (u + v);
    if (v > g_flNegEpsXM1 && u > g_flNegEpsXM1 && w > g_flNegEpsXM1)
    {
        *outZ = w * b->z + u * a->z + v * c->z;
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// 0x140f43c80 (268B) Polyline lerp with sqrt blend
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f59d80 (305B) OBB vs 3 slabs classify
// ---------------------------------------------------------------------------
struct OBBXM1
{
    Vec3XM1 axes[3];    // +0x00, +0x10, +0x20
    f32 half[3];        // +0x0c, +0x1c, +0x2c
    Vec3XM1 center;     // +0x30
};

struct RawPlaneXM1
{
    Vec3XM1 n;
    f32 d;
};

struct BoxPlaneSetXM1
{
    RawPlaneXM1 planes[3]; // +0x00..0x2f
    Vec3XM1 extents;       // +0x30
};


// ---------------------------------------------------------------------------
// 0x140f4f7d0 (374B) Build orthonormal tangent perpendicular to normal
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f74c10 (337B) Init joint limits & matrices
// ---------------------------------------------------------------------------
struct JointDefXM1
{
    u8 _pad00[0x30];
    s32 a30;            // +0x30
    s32 a34;            // +0x34
};

struct JointLimitInitXM1
{
    JointDefXM1* def;   // +0x00
    u8 _pad08[0x28];
    u32 flags30;        // +0x30
    u8 _pad34[0x6c];
    u64 qA0[20];        // +0xa0..0x13f
    u8 raw[0x30];       // +0x140..0x16f
};

extern f32 g_flLimitScaleXM1;


// ---------------------------------------------------------------------------
// 0x140f749e0 (174B)
// ---------------------------------------------------------------------------
struct ConstraintStateXM1
{
    u8 _pad00[0x98];
    s32 m_nMode;        // +0x98
    u8 _pad9c[0x64];
    u32 m_fFlags;       // +0x100
    f32 m_flA;          // +0x104
    f32 m_flB;          // +0x108
};


} // extern "C"
