// Client entity 0-call pure leaf functions batch A (Wave 8)
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <math.h>

// ---------------------------------------------------------------------------
// Source Engine client view offset, kinematics, box, plane & weapon spread
// ---------------------------------------------------------------------------

struct C0A_Vec3 { float x, y, z; };
struct C0A_VecBase { float x, y, z; };

extern u32 g_nC0A_OffViewBase;
extern u32 g_nC0A_OffDuckView;
extern u32 g_nC0A_OffStandView;
extern C0A_Vec3 g_C0A_DefaultOffset;

extern u32 g_nC0A_808_A, g_nC0A_808_B, g_nC0A_808_C, g_nC0A_808_D;
extern u32 g_nC0A_808_E, g_nC0A_808_F, g_nC0A_808_G, g_nC0A_808_H;



struct C0A_OffEntry { float x, y, z, lo, hi; float pad[3]; };


// @decomp va=0x1408b6dc0 symbol=C0A_8B6DC0 status=cleaned name=sub_1408b6dc0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C0A_8B6DC0(
    const float* o1, const float* mn1, const float* mx1,
    const float* o2, const float* mn2, const float* mx2,
    float tol)
{
    float aMinX = o1[0] + mn1[0];
    float aMinY = o1[1] + mn1[1];
    float aMinZ = o1[2] + mn1[2];
    float aMaxX = o1[0] + mx1[0];
    float aMaxY = o1[1] + mx1[1];
    float aMaxZ = o1[2] + mx1[2];

    float bMinX = o2[0] + mn2[0];
    float bMinY = o2[1] + mn2[1];
    float bMinZ = o2[2] + mn2[2];
    float bMaxX = o2[0] + mx2[0];
    float bMaxY = o2[1] + mx2[1];
    float bMaxZ = o2[2] + mx2[2];

    if (tol > 0.0f)
    {
        aMinX -= tol; aMinY -= tol; aMinZ -= tol;
        aMaxX += tol; aMaxY += tol; aMaxZ += tol;
    }

    if (aMinX > bMaxX || bMinX > aMaxX) return false;
    if (aMinY > bMaxY || bMinY > aMaxY) return false;
    if (aMinZ > bMaxZ || bMinZ > aMaxZ) return false;
    return true;
}


