// @decomp-flags /d2SSAOptimizerCFG-
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/pointer_bits.h"
#include "mathlib/matrix_multiply.h"
#include "mathlib/vector.h"

static DECOMP_NOINLINE void MatrixMultiply_1404329B0(const Mat4x4* src1, const Mat4x4* src2, Mat4x4* dst)
{
    MatrixMultiplyImpl(src1, src2, dst);
}

struct RenderView
{
    byte pad[0xf2158];
    float nearPlane;
    byte reserved[0x1a9350 - 0xf215c];
    Mat4x4 projection;
    byte reserved2[0x40];
    Mat4x4* activeProjection;
    u64 projectionFlags;
};
static_assert(offsetof(RenderView, activeProjection) == 0x1a93d0, "Projection field");
extern "C" void ViewMatrix_1404323E0(Mat4x4*, const Vector*, const QAngle*);
extern "C" float tanf_1412042B0(float);

// @decomp va=0x14075d9d0 symbol=Projection_14075D9D0 status=cleaned name=CViewRender::vfunc_18 subsys=client_entities
extern "C" DECOMP_NOINLINE void Projection_14075D9D0(RenderView* self, const Vector* origin, const QAngle* angles, float fovX, float aspect)
{
    Mat4x4 view;
    ViewMatrix_1404323E0(&view, origin, angles);
    const float halfRadians = fovX * 0.01745329238474369f * 0.5f;
    const float tangent = tanf_1412042B0(halfRadians);
    alignas(16) Mat4x4 projection;
    projection.m[0] = static_cast<float>(1.0 / static_cast<double>(tangent));
    projection.m[1] = 0.0f; projection.m[2] = 0.0f; projection.m[3] = 0.0f;
    projection.m[4] = 0.0f;
    projection.m[5] = static_cast<float>(1.0 / static_cast<double>(tangent * aspect));
    projection.m[6] = 0.0f; projection.m[7] = 0.0f;
    projection.m[8] = 0.0f; projection.m[9] = 0.0f; projection.m[10] = 0.0f;
    projection.m[11] = self->nearPlane;
    _mm_store_ps(&projection.m[12], _mm_set_ps(0.0f, -1.0f, 0.0f, 0.0f));
    Mat4x4* output = &PointerOps::ThroughCarry(self)->projection;
    MatrixMultiply_1404329B0(&projection, &view, output);
    self->activeProjection = output;
    self->projectionFlags = 0;
}
