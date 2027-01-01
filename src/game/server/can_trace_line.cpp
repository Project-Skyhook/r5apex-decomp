// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/shared/line_ray.h"

namespace
{
using LineTrace::Ray;

struct Trace
{
    byte reserved[0x30];
    float fraction;
    byte reserved34[5];
    bool startSolid;
    byte reserved3a[0x146];
};
struct Filter
{
    void** methods;
    int group;
    void* ignore;
    void* second;
    int flags;
};
struct TraceState
{
    void* ignore;
    byte reserved[8];
    Vector end;
    byte reserved1c[4];
    unsigned traceCount;
};
struct TraceEngine
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, unsigned, Filter*, Trace*) = 0;
};
struct DisplaySetting { byte reserved[0x6c]; int value; };

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" DisplaySetting* g_Debug_142394A18;
extern "C" void DrawTrace_140B37D60(Trace*, const Vector*);
extern "C" void* g_FilterTable_1414F5BE0;

static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    LineTrace::Initialize(ray, start, end);
}
}

// @decomp va=0x140e08530 size=214 symbol=CanTraceLine_140E08530 status=cleaned name=CanTraceLine subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CanTraceLine_140E08530(const Vector* start, TraceState* state)
{
    ++state->traceCount;
    Filter filter;
    alignas(16) Ray ray;
    filter.methods = &g_FilterTable_1414F5BE0;
    filter.group = 0;
    filter.ignore = state->ignore;
    filter.flags = 0;
    filter.second = nullptr;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, start, &state->end);
    ray.mode = 0;
    filter.group = 0;

    Trace trace;
    g_EngineTrace_14D4EC380->TraceRay(&ray, 0x423b, &filter, &trace);
    if (g_Debug_142394A18->value)
        DrawTrace_140B37D60(&trace, &state->end);
    return trace.fraction == 1.0f && !trace.startSolid;
}
