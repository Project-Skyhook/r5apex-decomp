// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Angles { float x, y, z; };
struct Quaternion { float x, y, z, w; };
struct Matrix { float rows[3][4]; };
struct Entity
{
    struct Methods
    {
        void* reserved[0x648 / 8];
        Angles* (*GetAngles)(Entity*, Angles*);
    }* methods;
};
extern "C" void AngleQuaternion_14042EB10(const Angles*, Quaternion*);
extern "C" void QuaternionAlign_14042D7F0(const Quaternion*, const Quaternion*, Quaternion*);
extern "C" void QuaternionMatrix_14042E410(const Quaternion*, Matrix*);
extern "C" void MatrixAngles_14042AAA0(const Matrix*, Angles*);
}

// @decomp va=0x1407d1b70 symbol=ComposeAngles_1407D1B70 status=cleaned name=ComposeAngles subsys=animation
extern "C" DECOMP_NOINLINE Angles* ComposeAngles_1407D1B70(Entity* self, Angles* out, const Angles* delta)
{
    struct Scratch
    {
        union { Angles angles; Quaternion t; };
        Quaternion p, r;
        Angles base;
        float padding;
        Quaternion q;
        Matrix matrix;
    } scratch;
    auto& angles = scratch.angles;
    auto& t = scratch.t;
    auto& p = scratch.p;
    auto& r = scratch.r;
    auto& base = scratch.base;
    auto& q = scratch.q;
    auto& matrix = scratch.matrix;

    self->methods->GetAngles(self, &base);
    AngleQuaternion_14042EB10(&base, &p);
    angles.x = delta->x;
    angles.y = delta->y;
    angles.z = delta->z;
    AngleQuaternion_14042EB10(&angles, &q);

    QuaternionAlign_14042D7F0(&p, &q, &t);
    float tw = t.w;
    float pxTx = p.x * t.x;
    float pyTz = p.y * t.z;
    r.x = pyTz + p.x * tw - p.z * t.y + p.w * t.x;
    r.y = p.y * tw - p.x * t.z + p.z * t.x + p.w * t.y;
    r.z = p.x * t.y - p.y * t.x + p.z * tw + p.w * t.z;
    r.w = p.w * tw - (pxTx + p.y * t.y + p.z * t.z);

    QuaternionMatrix_14042E410(&r, &matrix);
    MatrixAngles_14042AAA0(&matrix, &angles);
    out->x = angles.x;
    out->y = angles.y;
    out->z = angles.z;
    return out;
}
