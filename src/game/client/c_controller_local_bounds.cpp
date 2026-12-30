// @decomp-flags /d2SSAOptimizer- /fp:precise
#include "game/shared/controller_bounds.h"

namespace
{
using ControllerBounds::Matrix;
struct Controller
{
    void** methods;
    byte pad[0x468 - 8];
    Vector mins, maxs;
    byte gap[0x870 - 0x480];
    Matrix matrix;
    byte reserved[0x8c6 - 0x8a0];
    byte reduced;
};
extern "C" void UpdateAbsPosition_14061F810(Controller*);
extern "C" void AngleMatrix_14042CFC0(const Vector*, Matrix*);
}

// @decomp va=0x14085b650 symbol=ContainsControllerPoint_14085B650 status=cleaned name=ContainsControllerPoint subsys=client_entities
extern "C" DECOMP_NOINLINE byte ContainsControllerPoint_14085B650(const Vector* point, Controller* self)
{
    using Angles = const Vector* (*)(Controller*);
    Matrix scratch;
    AngleMatrix_14042CFC0(reinterpret_cast<Angles>(self->methods[9])(self), &scratch);
    const float factor = (self->reduced & 1) ? 0.65f : 1.0f;
    const float unscaledMinX = self->mins.x;
    const float minY = factor * self->mins.y;
    const float minZ = factor * self->mins.z;
    const float maxX = factor * self->maxs.x;
    const float maxY = factor * self->maxs.y;
    const float maxZ = factor * self->maxs.z;
    UpdateAbsPosition_14061F810(self);
    const float minX = unscaledMinX * factor;
    return ControllerBounds::Contains(point, self->matrix, minX, minY, minZ, maxX, maxY, maxZ);
}
