// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/shared/line_ray.h"
#include "game/server/weapon_trace.h"

namespace
{
struct TraceInterface
{
    virtual void Reserved() = 0;
    virtual void TraceAtPoint(LineTrace::Ray*, unsigned, void*, Trace*) = 0;
};

extern "C" TraceInterface* g_ClientTrace_14D413E80;

static DECOMP_NOINLINE void InitLineRay_1401D1EB0(LineTrace::Ray* ray, const Vector* start, const Vector* end)
{
    LineTrace::Initialize(ray, start, end);
}
}

// @decomp va=0x14083d8d0 symbol=IsParticlePointSolid_14083D8D0 status=matched name=C_ParticleSystemQuery::vfunc_17 subsys=client_entities
extern "C" DECOMP_NOINLINE byte IsParticlePointSolid_14083D8D0(void*, void*, void* filter, const Vector* point)
{
    if (!filter)
        return 1;

    alignas(16) LineTrace::Ray ray;
    Trace trace;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, point, point);
    g_ClientTrace_14D413E80->TraceAtPoint(&ray, 0xffffffffu, filter, &trace);
    return trace.startSolid;
}
