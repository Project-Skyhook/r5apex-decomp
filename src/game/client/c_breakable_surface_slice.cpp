// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace
{
struct ClientClock
{
    u8 pad[0x10];
    float time;
};
struct SurfaceSettings
{
    u8 pad[0x68];
    float limit;
};
struct Surface
{
    u8 pad[0xa18];
    Vector axis;
    u8 gap[0xa50 - 0xa24];
    float nextTest;
};
extern "C" ClientClock* g_ClientClock_14171F448;
extern "C" SurfaceSettings* g_pSurfaceCfg_141F25C38;
}

// @decomp va=0x14063a0d0 symbol=ClientSurfaceInSlice_14063A0D0 status=cleaned name=ClientSurfaceInSlice subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientSurfaceInSlice_14063A0D0(Surface* self, const Vector* v)
{
    const float now = g_ClientClock_14171F448->time;
    if (self->nextTest > now)
        return false;
    const float dx = self->axis.x * v->x;
    const float limit = g_pSurfaceCfg_141F25C38->limit;
    const float dy = self->axis.y * v->y;
    const float dz = self->axis.z * v->z;
    const float dot = (dy + dx) + dz;
    if (dot > -limit && dot < limit)
        return true;
    self->nextTest = now + 1000.0f;
    return false;
}
