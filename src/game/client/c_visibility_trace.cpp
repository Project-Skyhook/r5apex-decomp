// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct TraceEntity
{
    struct Methods
    {
        void* pad00[2];
        void* (*GetTraceSource)(TraceEntity*);
        void* pad18[(0x488 - 0x18) / 8];
        s32 (*GetTraceMask)(TraceEntity*);
    }* methods;
};
struct Trace
{
    u8 pad00[0x10];
    float position[3];
    u8 pad1c[0x14];
    float fraction;
    u8 pad34[4];
    u8 allSolid;
    u8 startSolid;
    u8 pad3a[0x146];
};
struct EngineTrace
{
    struct Methods
    {
        void* pad00[8];
        void (*TraceRay)(EngineTrace*, void*, float*, float*, s32, void*, Trace*);
    }* methods;
};
extern "C" EngineTrace* g_Trace_14D413E80;
extern "C" bool TraceSpecial_1408AEC30(TraceEntity*, float*, float*, s32, void*, Trace*);
}

// @decomp va=0x14084f670 symbol=CheckPointVisible_14084F670 status=cleaned name=CheckPointVisible subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckPointVisible_14084F670(TraceEntity* self, Trace* trace, void* filter)
{
    if (!trace->startSolid && trace->fraction > 0.0f)
        return true;
    if (trace->allSolid)
        return false;
    s32 mask = self->methods->GetTraceMask(self);
    Trace standard, special;
    u8 hit;
    if (!TraceSpecial_1408AEC30(self, trace->position, trace->position, mask, filter, &special))
    {
        _ReadWriteBarrier();
        self->methods->GetTraceSource(self);
        void* source = self->methods->GetTraceSource(self);
        g_Trace_14D413E80->methods->TraceRay(g_Trace_14D413E80, source, trace->position, trace->position, mask, filter, &standard);
        hit = standard.startSolid;
    }
    else
        hit = special.startSolid;
    return !hit;
}
