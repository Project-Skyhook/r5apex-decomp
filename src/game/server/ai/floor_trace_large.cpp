// Server AI floor trace projection and lookup helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace AIFloor
{
struct Vector
{
    float x, y, z;
    void Copy(const Vector& source) { x = source.x; y = source.y; z = source.z; }
};
struct Trace
{
    byte base[16];
    Vector end;
    byte pad[20];
    float fraction;
    byte pad2[5];
    bool startSolid;
    byte extra[0x180 - 0x3a];
};
struct NPC
{
    byte base[0x15f4];
    int hull;
    byte pad[0x5c38 - 0x15f8];
    byte* path;
    byte pad2[0x65c4 - 0x5c40];
    unsigned mask;
};
extern void Trace_140EF9880(int, u32, const Vector&, float, const Vector&, Trace*);
extern u32 Query_140F483F0(void*, const Vector&, const Vector&, void*, int*, Vector*);
}
using namespace AIFloor;

// @decomp va=0x140ef9ac0 symbol=AI_ProjectToFloor_140EF9AC0 status=cleaned name=AI_ProjectToFloor subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_ProjectToFloor_140EF9AC0(int hull, u32 mask, const Vector& point,
    const Vector& normal, Vector* out)
{
    Trace trace;
    Trace_140EF9880(hull, mask, point, -1.5f, normal, &trace);
    if (trace.startSolid)
    {
        out->Copy(point);
        return 1;
    }
    if (trace.fraction == 1)
    {
        out->Copy(point);
        return 2;
    }
    out->Copy(trace.end);
    return 0;
}

// @decomp va=0x140ef96a0 symbol=AI_FindFloorPoint_140EF96A0 status=cleaned name=AI_FindFloorPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_FindFloorPoint_140EF96A0(NPC* self, const Vector& point,
    const Vector& extents, bool project, Vector* out)
{
    int count = 0;
    auto path = self->path;
    if ((Query_140F483F0(path + 0x30, point, extents, path + 0x90, &count, out) & 0x80ffffff) || !count)
        return false;
    if (project)
    {
        Vector normal{0, 0, 1};
        AI_ProjectToFloor_140EF9AC0(self->hull, self->mask & ~(1u << 25), *out, normal, out);
    }
    return true;
}
