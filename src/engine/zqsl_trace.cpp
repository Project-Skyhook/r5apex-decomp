// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cstring>
#include <cstddef>

namespace
{
struct Vec3 { float x, y, z; };
struct Hit
{
    byte reserved;
    bool valid;
    byte pad[2];
    float distance;
    Vec3 normal;
    byte data[36];
};
struct Query
{
    byte pad[0x50];
    Vec3 direction;
    byte pad2[8];
    float distance;
    byte pad3[0x38];
    Hit enter, exit;
};
struct Trace
{
    byte pad[0x30];
    float fraction;
    int contents;
    bool allSolid, startSolid;
    byte reserved[6];
    u64 surface[2];
    float leftSolid;
    byte tail[0x12c];
};
struct Context
{
    byte pad[0x2d8];
    Query* cached;
};
struct Model
{
    struct Methods
    {
        void* slots[18];
        int (*Type)(Model*);
    }* methods;
};
struct Filter
{
    struct Methods
    {
        void* slots[3];
        bool (*Reject)(Filter*, Trace*);
    }* methods;
};

extern "C" const u64 g_surface_141300AA8[2];
extern "C" void TraceModel_140220070(Context*, Model*);
extern "C" void ModelBind_Refresh(Hit*);
extern "C" void PopulateTrace_1403180C0(Query*, Trace*);
}

// @decomp va=0x140220830 symbol=TraceModelHits_140220830 status=cleaned name=TraceModelHits subsys=engine_core
extern "C" DECOMP_NOINLINE void TraceModelHits_140220830(Context* ctx, Model* model, Query* result, Query* work, Filter* filter)
{
    if (ctx->cached != work)
    {
        *work = *result;
        ctx->cached = work;
    }
    work->exit.distance = work->distance;
    work->exit.valid = false;
    work->enter.valid = false;
    work->enter.distance = result->enter.distance;
    TraceModel_140220070(ctx, model);
    if (work->exit.valid)
    {
        if (model->methods->Type(model) != 1)
        {
            const Vec3& v = work->direction;
            const Vec3& n = work->exit.normal;
            const float dx = *reinterpret_cast<const float*>(reinterpret_cast<const byte*>(work) + offsetof(Query, direction));
            if (n.x * dx + v.y * n.y + v.z * n.z > 0.0f ||
                work->exit.distance > result->distance * 100.0f)
                work->enter.valid = false;
        }
    }
    else if (!work->enter.valid)
        return;

    if (filter)
    {
        Trace trace;
        memset(&trace, 0, sizeof(trace));
        trace.fraction = 1.0f;
        trace.leftSolid = 0.0f;
        memcpy(trace.surface, g_surface_141300AA8, sizeof(trace.surface));
        if (work->enter.valid)
            ModelBind_Refresh(&work->enter);
        if (work->exit.valid && work->exit.distance > result->exit.distance)
            ModelBind_Refresh(&work->exit);
        PopulateTrace_1403180C0(work, &trace);
        if (filter->methods->Reject(filter, &trace))
            return;
    }

    if (work->enter.valid)
    {
        result->enter = work->enter;
        ModelBind_Refresh(&result->enter);
    }
    if (work->exit.valid && work->exit.distance > result->exit.distance)
    {
        result->exit = work->exit;
        ModelBind_Refresh(&result->exit);
    }
}
