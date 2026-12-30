// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
#include "game/shared/controller_bounds.h"

namespace
{
using ControllerBounds::Matrix;
struct Controller
{
    byte pad[0x230];
    unsigned flags;
    byte pad234[0x338 - 0x234];
    Vector mins, maxs;
    byte pad350[0xb0];
    Matrix matrix;
    byte pad430[0x2c];
    Vector angles;
    byte pad468[0x626 - 0x468];
    byte reduced;
};
extern "C" void UpdateAbsPosition_140D00790(Controller*);
extern "C" void AngleMatrix_14042CFC0(const Vector*, Matrix*);

static FORCEINLINE void Update(Controller* self)
{
    if (static_cast<byte>(self->flags >> 11) & 1)
        UpdateAbsPosition_140D00790(self);
}
}

// @decomp va=0x140be47e0 symbol=ContainsControllerPoint_140BE47E0 status=cleaned name=ContainsControllerPoint subsys=particles
extern "C" DECOMP_NOINLINE byte ContainsControllerPoint_140BE47E0(const Vector* point, Controller* self)
{
    Update(self);
    Matrix scratch;
    AngleMatrix_14042CFC0(&self->angles, &scratch);
    const float factor = (self->reduced & 1) ? 0.65f : 1.0f;
    const float minX = factor * self->mins.x;
    const float minY = factor * self->mins.y;
    const float minZ = factor * self->mins.z;
    const float maxX = factor * self->maxs.x;
    const float maxY = factor * self->maxs.y;
    const float maxZ = factor * self->maxs.z;
    Update(self);
    return ControllerBounds::Contains(point, self->matrix, minX, minY, minZ, maxX, maxY, maxZ);
}
