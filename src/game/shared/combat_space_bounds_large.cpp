// @decomp-flags /fp:precise
// Source Engine: Computes the axis-aligned bounding box for a combat collision space.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Geometry
{
    void (**table)(Geometry*);
    byte pad[0x20 - 8];
    Geometry* next;
    byte pad2[0x38 - 0x28];
    int flags;
    float bounds[6];
};

struct Space : Geometry
{
    byte pad3[0x2E98 - sizeof(Geometry)];
    Geometry* first;
};

extern "C" float g_Infinity_14172C0E8;
}

// @decomp va=0x140a81890 symbol=CombatSpace_ComputeAABB_140A81890 status=cleaned name=dxSpace_Client::computeAABB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatSpace_ComputeAABB_140A81890(Space* self)
{
    Geometry* geom = self->first;
    if (geom)
    {
        float bounds[6];
        bounds[0] = g_Infinity_14172C0E8;
        bounds[1] = -g_Infinity_14172C0E8;
        bounds[2] = g_Infinity_14172C0E8;
        bounds[3] = -g_Infinity_14172C0E8;
        bounds[4] = g_Infinity_14172C0E8;
        bounds[5] = -g_Infinity_14172C0E8;
        for (; geom; geom = geom->next)
        {
            if (geom->flags & 2)
            {
                geom->table[1](geom);
                geom->flags &= ~2;
            }

            for (int i = 0; i < 6; i += 2)
                if (bounds[i] > geom->bounds[i])
                    bounds[i] = geom->bounds[i];

            for (int i = 1; i < 6; i += 2)
                if (geom->bounds[i] > bounds[i])
                    bounds[i] = geom->bounds[i];
        }

        memcpy(self->bounds, bounds, sizeof(bounds));
    }
    else
    {
        memset(self->bounds, 0, sizeof(self->bounds));
    }
}
