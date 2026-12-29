// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cmath>
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: TraceGround.
// ---------------------------------------------------------------------------

namespace GroundTest
{
struct Vector { float x,y,z; };
struct Trace
{
    byte start[16];
    Vector end;
    float w;
    Vector normal;
    float distance;
    float fraction;
    byte pad[5];
    bool startSolid;
    byte reserved[0x146];
};
struct Query
{
    void* player;
    Vector up;
    byte data[0x44];
};
extern "C" void TracePlayerHull_14082A7C0(Query*, Vector*, Vector*, Trace*);

static FORCEINLINE float Dot(const Vector& a, const Vector& b)
{
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

// @decomp va=0x140828b50 symbol=TraceGround_140828B50 status=cleaned name=TraceGround subsys=client_entities
extern "C" DECOMP_NOINLINE bool TraceGround_140828B50(Query* query, Trace* tr, const Vector& origin, float length)
{
    Vector start = origin;
    Vector end = {
        origin.x - length * query->up.x,
        origin.y - length * query->up.y,
        origin.z - length * query->up.z
    };
    TracePlayerHull_14082A7C0(query, &start, &end, tr);
    if (tr->startSolid)
    {
        start.x += query->up.x;
        start.y += query->up.y;
        start.z += query->up.z;
        TracePlayerHull_14082A7C0(query, &start, &end, tr);
        if (tr->startSolid)
            return false;
    }
    if (!(tr->fraction <= 0.f))
    {
        if (tr->fraction >= 1.f || Dot(query->up, tr->normal) < .7f)
            return false;

        _ReadBarrier();
        float x = origin.x, y = origin.y, z = origin.z;
        Vector delta = {tr->end.x - x, tr->end.y - y, tr->end.z - z};
        if (float(fabs(double(Dot(delta, query->up)))) <= .015625f)
        {
            tr->end.x = x;
            tr->end.y = y;
            tr->end.z = z;
            tr->w = 0.f;
        }
    }
    return true;
}
}
