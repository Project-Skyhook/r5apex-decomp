// @decomp-flags /fp:precise
#include "entity_trace.h"

using namespace ServerTrace;
extern "C" void GroundTrace_140C427D0(Vector* pos, float startZ, float endZ, void* trace);

// @decomp va=0x140d474d0 size=174 symbol=Entity_SnapToGround_140D474D0 status=cleaned name=SnapToGround subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SnapToGround_140D474D0(Vector* pos)
{
    Trace tr;
    Clear_14119FFD0(&tr, 0, sizeof(tr));
    tr.value = 0.0f;
    tr.surface = g_DefaultSurface_14131BA60;
    tr.fraction = 1.0f;
    GroundTrace_140C427D0(pos, pos->z, pos->z + 100.0f, &tr);
    if (tr.fraction < 1.0f || tr.allSolid || tr.startSolid)
    {
        float x = tr.end.x;
        float y = tr.end.y;
        float z = tr.end.z;
        pos->x = x;
        pos->y = y;
        pos->z = z;
    }
}
