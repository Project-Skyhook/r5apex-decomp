// Source Engine: Replaces cached combat collision geometry and refreshes bounds state.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Geometry
{
    byte pad[0x10];
    int type;
    byte pad2[0x3C - 0x14];
    float bounds[6];
    byte pad3[0x78 - 0x54];
    float* rotation;
    float* position;
    byte pad4[0x2E90 - 0x88];
    float parameters[3];
};

extern "C" void ReleaseMesh_140F59CE0(float*);
extern "C" void ReleaseConvex_140A7EF50(float*);
extern "C" void BuildConvex_140A7E170(float*, Geometry*);
extern "C" void BuildCapsule_140F58710(float*, float*, float*, float, float);
extern "C" void BuildCylinder_140F58B30(float*, float*, float*, float, float);

struct Cache
{
    int id;
    int type;
    float mins[3], maxs[3];
    float shape[0x1438 / 4];

    FORCEINLINE void SetType(int next)
    {
        if ((1u << type) & 0x1421C00)
            ReleaseMesh_140F59CE0(shape);
        if (static_cast<byte>((1u << type) >> 23) & 1)
        {
            if (next != 23)
                ReleaseConvex_140A7EF50(shape);
        }
        else if (next == 23)
            memset(shape, 0, sizeof(shape));
        type = next;
    }

    FORCEINLINE void SetBox(float* p, float* r, float z, float y, float x)
    {
        shape[12] = p[0];
        shape[13] = p[1];
        shape[14] = p[2];
        shape[0] = r[0];
        shape[1] = r[4];
        shape[2] = r[8];
        shape[3] = x * 0.5f;
        shape[4] = r[1];
        shape[5] = r[5];
        shape[6] = r[9];
        shape[7] = y * 0.5f;
        shape[8] = r[2];
        shape[9] = r[6];
        shape[10] = r[10];
        shape[11] = z * 0.5f;
    }

    FORCEINLINE void SetSphere(float* p, float radius)
    {
        shape[0] = p[0];
        shape[1] = p[1];
        shape[2] = p[2];
        shape[3] = radius;
        shape[4] = radius * radius;
    }
};
}

// @decomp va=0x140a7de90 symbol=CombatCache_SetGeometry_140A7DE90 status=cleaned name=CombatCache_SetGeometry subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatCache_SetGeometry_140A7DE90(Cache* self, Geometry* geom)
{
    float* p = geom->position;
    float* r = geom->rotation;
    switch (geom->type)
    {
    case 0:
        self->SetType(14);
        self->SetSphere(p, geom->parameters[0]);
        break;
    case 1:
        self->SetType(13);
        self->SetBox(p, r, geom->parameters[2], geom->parameters[1], geom->parameters[0]);
        break;
    case 2:
        self->SetType(15);
        BuildCapsule_140F58710(self->shape, p, r, geom->parameters[1], geom->parameters[0]);
        break;
    case 3:
        self->SetType(16);
        BuildCylinder_140F58B30(self->shape, p, r, geom->parameters[1], geom->parameters[0]);
        break;
    case 4:
        self->SetType(23);
        BuildConvex_140A7E170(self->shape, geom);
        break;
    }
    self->mins[0] = geom->bounds[0];
    self->mins[1] = geom->bounds[2];
    self->mins[2] = geom->bounds[4];
    self->maxs[0] = geom->bounds[1];
    self->maxs[1] = geom->bounds[3];
    self->maxs[2] = geom->bounds[5];
}
