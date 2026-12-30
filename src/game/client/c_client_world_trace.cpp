// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/shared/line_ray.h"

namespace
{
using LineTrace::Ray;

static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    LineTrace::Initialize(ray, start, end);
}

struct Trace;
struct ClientTrace
{
    struct Methods
    {
        void* reserved[4];
        void (*TraceWorld)(ClientTrace*, Ray*, int, Trace*);
    }* methods;
};
extern "C" ClientTrace* g_ClientTrace_14D413E80;
extern "C" u8* g_Debug_14232E468;
extern "C" void DrawTrace_1405A9CA0(Trace*, const Vector*);
}

// @decomp va=0x1408aebb0 symbol=TraceClientWorld_1408AEBB0 status=cleaned name=TraceClientWorld subsys=client_entities
extern "C" DECOMP_NOINLINE void TraceClientWorld_1408AEBB0(const Vector* start, const Vector* end, int mask, void*, Trace* trace)
{
    Ray ray;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, start, end);
    ray.mode = 0;
    g_ClientTrace_14D413E80->methods->TraceWorld(g_ClientTrace_14D413E80, &ray, mask, trace);
    if (*reinterpret_cast<int*>(g_Debug_14232E468 + 0x6c))
        DrawTrace_1405A9CA0(trace, end);
}
