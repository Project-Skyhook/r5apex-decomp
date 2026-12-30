// @decomp-ltcg
// @decomp-flags /fp:precise
#include <cstring>
#include "game/shared/line_ray.h"
#include "game/server/weapon_trace.h"

namespace
{
struct EngineState
{
    struct Methods
    {
        void* reserved[0x618 / 8];
        bool (*IsInGame)(EngineState*);
    }* methods;
};
struct TraceSettings
{
    byte reserved[0x6c];
    int debug;
};
extern "C" EngineState* g_Engine_14D415040;
struct TraceScene
{
    struct Methods
    {
        void* reserved[3];
        void (*TraceRay)(TraceScene*, LineTrace::Ray*, int, TraceFilterSimple*, Trace*);
    }* methods;
};
extern "C" TraceScene* g_ClientTrace_14D413E80;
extern "C" void* g_TraceFilterMethods_141478F30;
extern "C" TraceSettings* g_Debug_14232E468;
extern "C" void DrawParticleTrace_1405A9CA0(Trace*, const Vector*);

static DECOMP_NOINLINE void InitLineRay_1401D1EB0(LineTrace::Ray* ray, const Vector* start, const Vector* end)
{
    LineTrace::Initialize(ray, start, end);
}

struct ParticleTraceResult
{
    byte reserved[0x30];
    float fraction;
    byte reserved34[5];
    byte startSolid;
    byte reserved3a[6];
};
}

// @decomp va=0x14083d440 symbol=TraceParticleLine_14083D440 status=matched name=C_ParticleSystemQuery::vfunc_11 subsys=client_entities
extern "C" DECOMP_NOINLINE void TraceParticleLine_14083D440(void*, const Vector* start, const Vector* end, int mask, u8* ignore, unsigned group, ParticleTraceResult* result)
{
    if (g_Engine_14D415040->methods->IsInGame(g_Engine_14D415040))
    {
        TraceFilterSimple filter;
        filter.pad08 = 1;
        filter.vtable = &g_TraceFilterMethods_141478F30;
        filter.pEntity = ignore;
        filter.pad20 = group;
        filter.pad18 = 0;
        alignas(16) LineTrace::Ray ray;
        Trace trace;
        ray.transform = nullptr;
        InitLineRay_1401D1EB0(&ray, start, end);
        ray.mode = 0;
        ray.extentScale = 0.0f;
        auto* scene = g_ClientTrace_14D413E80;
        scene->methods->TraceRay(scene, &ray, mask, &filter, &trace);
        if (g_Debug_14232E468->debug)
            DrawParticleTrace_1405A9CA0(&trace, end);
        memcpy(result, &trace, sizeof(*result));
    }
    else
    {
        result->startSolid = 0;
        result->fraction = 1.0f;
    }
}
