// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: SetMeshMass implementation.
#include "tier0/platform.h"

namespace
{
struct Mass
{
    float mass;
    float reserved[3];
    float center[4];
    float inertia[3][4];
};
extern "C" bool Integrate_140F78790(Mass*, const void*, int, const void*, int);
extern "C" bool CheckMass_140F782F0(const Mass*);
}

// @decomp va=0x140f78eb0 symbol=SetMeshMass_140F78EB0 status=cleaned name=SetMeshMass subsys=particles
extern "C" DECOMP_NOINLINE bool SetMeshMass_140F78EB0(Mass* m, float density, const void* vertices,
    int vertexCount, const void* faces, int faceCount)
{
    if (faceCount <= 0 || density <= 0.0f)
        return false;
    if (!Integrate_140F78790(m, vertices, vertexCount, faces, faceCount))
        return false;
    m->mass *= density;
    m->inertia[0][0] *= density;
    m->inertia[0][1] *= density;
    m->inertia[0][2] *= density;
    m->inertia[1][0] *= density;
    m->inertia[1][1] *= density;
    m->inertia[1][2] *= density;
    m->inertia[2][0] *= density;
    m->inertia[2][1] *= density;
    m->inertia[2][2] *= density;
    CheckMass_140F782F0(m);
    return true;
}
