// @decomp-flags /fp:precise
#include "mathlib/vmatrix.h"

namespace
{
struct Render;
struct Methods
{
    void* pad[2];
    const Vector* (*Origin)(Render*);
    const QAngle* (*Angles)(Render*);
    void* pad2[15];
    void (*GetBounds)(Render*, Vector*, Vector*);
    void* pad3[4];
    const matrix3x4_t* (*Transform)(Render*);
};
struct Render { Methods* methods; };
extern "C" QAngle g_ZeroAngles_167215070;
extern "C" void TransformAABB_14042F4C0(const matrix3x4_t*, const Vector&, const Vector&, Vector*, Vector*);
}

// @decomp va=0x1405c66f0 symbol=GetWorldRenderBounds_1405C66F0 status=cleaned name=GetWorldRenderBounds subsys=client_entities
extern "C" DECOMP_NOINLINE void GetWorldRenderBounds_1405C66F0(Render* render, Vector* mins, Vector* maxs)
{
    Vector low, high;
    render->methods->GetBounds(render, &low, &high);
    const QAngle& angles = *render->methods->Angles(render);
    const QAngle& zero = g_ZeroAngles_167215070;
    bool identity = zero.x == angles.x && zero.y == angles.y && zero.z == angles.z;
    if (identity)
    {
        const Vector& origin = *render->methods->Origin(render);
        mins->x = low.x + origin.x;
        mins->y = low.y + origin.y;
        mins->z = low.z + origin.z;
        maxs->x = high.x + origin.x;
        maxs->y = high.y + origin.y;
        maxs->z = high.z + origin.z;
    }
    else
        TransformAABB_14042F4C0(render->methods->Transform(render), low, high, mins, maxs);
}
