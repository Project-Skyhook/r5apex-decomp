#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Beam_t::vfunc_24 (Beam_GetTransform), Beam_t::vfunc_19 (Beam_GetBounds).
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};

struct RenderableBeam
{
    byte reserved[0x10];
    Vector mins;
    Vector maxs;
};

union Matrix
{
    float rows[3][4];
    u64 pairs[6];
    u32 bits[12];
};

extern "C" Matrix g_BeamTransform_16A2CDB60;
extern "C" const Vector* Beam_GetOrigin_140769900(RenderableBeam*);
}

// @decomp va=0x140769970 symbol=Beam_GetTransform_140769970 status=cleaned name=Beam_t::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE const Matrix* Beam_GetTransform_140769970(RenderableBeam* beam)
{
    Matrix& transform = g_BeamTransform_16A2CDB60;
    volatile Matrix& initialization = transform;
    initialization.pairs[0] = 0;
    initialization.pairs[2] = 0;
    initialization.pairs[5] = 0;
    initialization.bits[0] = 0x3f800000;
    initialization.bits[5] = 0x3f800000;
    initialization.bits[10] = 0x3f800000;
    initialization.pairs[1] = 0;
    initialization.pairs[3] = 0;
    initialization.pairs[4] = 0;
    const Vector* origin = Beam_GetOrigin_140769900(beam);
    transform.rows[0][3] = origin->x;
    transform.rows[1][3] = origin->y;
    transform.rows[2][3] = origin->z;
    return &transform;
}

// @decomp va=0x140769a00 symbol=Beam_GetBounds_140769A00 status=cleaned name=Beam_t::vfunc_19 subsys=client_entities
extern "C" DECOMP_NOINLINE void Beam_GetBounds_140769A00(const RenderableBeam* beam, Vector& mins, Vector& maxs)
{
    mins.x = beam->mins.x;
    mins.y = beam->mins.y;
    mins.z = beam->mins.z;
    maxs.x = beam->maxs.x;
    maxs.y = beam->maxs.y;
    maxs.z = beam->maxs.z;
}
