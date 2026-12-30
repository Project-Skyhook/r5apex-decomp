// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <cstring>

extern "C" u8 g_DefaultTraceSurface_14131BA60[];
extern "C" void GroundTrace_140C427D0(Vector* pos, float startZ, float endZ, void* trace);
extern "C" void* Clear_14119FFD0(void*, int, size_t);

// @decomp va=0x140d474d0 size=174 symbol=Entity_SnapToGround_140D474D0 status=cleaned name=SnapToGround subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SnapToGround_140D474D0(Vector* pos)
{
    struct alignas(16) Trace
    {
        u8 pad00[0x10];
        Vector end;
        u8 pad1c[0x14];
        float fraction;
        u8 pad34[4];
        bool allSolid, startSolid;
        u8 pad3a[6];
        u8 surface[16];
        float value;
        u8 pad54[0x12c];
    } tr;
    static_assert(sizeof(Trace) == 0x180, "Trace size");
    Clear_14119FFD0(&tr, 0, sizeof(tr));
    tr.value = 0.0f;
    memcpy(tr.surface, g_DefaultTraceSurface_14131BA60, 16);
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
