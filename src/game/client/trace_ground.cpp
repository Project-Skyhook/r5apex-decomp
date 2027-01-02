#include <cstring>
#include <intrin.h>
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/server/weapon_trace.h"
#include <math.h>

namespace
{
struct Movement
{
    void* methods;
    byte* player;
    byte pad[0x478 - 0x10];
    void* context;
    byte pad2[0x490 - 0x480];
    Vector destination;
    byte pad3[0x628 - 0x49c];
    void* filter;
};

struct Query
{
    void* trace;
    byte* player;
    Vector mins;
    Vector maxs;
    void* filter;
    void* context;
    int flags;
};

extern "C" Vector g_Zero_167215060;
extern "C" void TracePlayerHull_140829AD0(Query*, Vector*, Vector*, Trace*);

static DECOMP_NOINLINE void GetHullBounds_140826F30(const byte* player, Vector* mins, Vector* maxs)
{
    bool ducked = (*reinterpret_cast<const u32*>(player + 0x98) >> 1) & 1;
    if (ducked)
    {
        const Vector& low = *reinterpret_cast<const Vector*>(player + 0x2650);
        const Vector& high = *reinterpret_cast<const Vector*>(player + 0x265c);
        mins->x = low.x;
        mins->y = low.y;
        mins->z = low.z;
        maxs->x = high.x;
        maxs->y = high.y;
        maxs->z = high.z;
    }
    else
    {
        const Vector& low = *reinterpret_cast<const Vector*>(player + 0x2638);
        const Vector& high = *reinterpret_cast<const Vector*>(player + 0x2644);
        mins->x = low.x;
        mins->y = low.y;
        mins->z = low.z;
        maxs->x = high.x;
        maxs->y = high.y;
        maxs->z = high.z;
    }
}

static FORCEINLINE float Dot(const Vector& a, const Vector& b)
{
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

}

// @decomp va=0x140806cf0 symbol=TraceClientGround_140806CF0 status=cleaned name=TraceGround subsys=client_entities
extern "C" DECOMP_NOINLINE bool TraceClientGround_140806CF0(Movement* move, Trace* tr, const Vector& origin, float length, const Vector& up)
{
    Query query;
    query.trace = nullptr;
    query.player = move->player;
    query.mins = g_Zero_167215060;
    query.maxs = g_Zero_167215060;
    GetHullBounds_140826F30(query.player, &query.mins, &query.maxs);
    void* filter = move->filter;
    query.filter = filter;
    Vector start;
    _mm_store_sd(reinterpret_cast<double*>(&start), _mm_load_sd(reinterpret_cast<const double*>(&origin)));
    void* context = move->context;
    const auto* player = move->player;
    query.context = context;
    const int flags = *reinterpret_cast<const int*>(player + 0x18c4);
    Vector end = {origin.x - length * up.x, origin.y - length * up.y, origin.z - length * up.z};
    query.flags = flags;
    std::memcpy(&start.z, &origin.z, sizeof(float));
    Vector* destination = &move->destination;
    if (destination)
    {
        destination->x = end.x;
        destination->y = end.y;
        destination->z = end.z;
    }
    TracePlayerHull_140829AD0(&query, &start, &end, tr);
    if (tr->startSolid)
    {
        start.x += up.x;
        start.y += up.y;
        start.z += up.z;
        TracePlayerHull_140829AD0(&query, &start, &end, tr);
        if (tr->startSolid)
            return false;
    }
    if (!(tr->fraction <= 0.f))
    {
        if (tr->fraction >= 1.f || Dot(up, tr->normal) < .7f)
            return false;

        float x = origin.x, y = origin.y, z = origin.z;
        Vector delta = {tr->end.x - x, tr->end.y - y, tr->end.z - z};
        if (float(fabs(double(Dot(delta, up)))) <= .015625f)
        {
            tr->end.x = x;
            tr->end.y = y;
            tr->end.z = z;
            tr->endW = 0.f;
        }
    }
    return true;
}
