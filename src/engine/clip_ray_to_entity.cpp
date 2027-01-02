#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Model;
struct EngineTraceVtbl
{
    void* pad00[0x50 / 8];
    Model* (__fastcall* GetCollideable)(void* self, void* ent); // +0x50
};
struct EngineTrace { EngineTraceVtbl* vtbl; };

struct Trace
{
    u8 pad00[0x30];
    f32 fraction;    // +0x30
    int contents;
    bool allSolid, startSolid;
    u8 reserved[6];
    u64 surface[2];// +0x40
    float leftSolid;      // +0x50
    u8 pad54[0x180 - 0x54];
};

static_assert(sizeof(Trace) == 0x180, "Trace result layout");
struct Filter;
struct Shape;
struct alignas(16) Query { byte storage[0x110]; };
struct alignas(16) Context { byte storage[0x1a40]; };

extern "C" const u64 g_surface_141300AA8[2];
extern "C" void InitQuery_140221060(const void*, u32, Query*);
extern "C" void InitTraceQuery_1402DC940(Context*, Query*, Shape*);
extern "C" void TraceModelHits_140220830(Context*, Model*, Query*, Query*, Filter*);
extern "C" void PopulateTrace_1403180C0(Query*, Trace*);
}

// @decomp va=0x140220ae0 symbol=CEngineTrace_ClipRayToEntity status=cleaned name=CEngineTrace__ClipRayToEntity subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineTrace_ClipRayToEntity(
    EngineTrace* self, const void* ray, u32 mask, void* ent, Trace* __restrict out)
{
    Query query;
    Query work;
    Context ctx;
    InitQuery_140221060(ray, mask, &query);
    InitTraceQuery_1402DC940(&ctx, PointerOps::ThroughSimd(&query), nullptr);
    Model* col = self->vtbl->GetCollideable(self, ent);
    TraceModelHits_140220830(&ctx, col, &query, &work, nullptr);
    memset(out, 0, sizeof(Trace));
    out->fraction = 1.0f;
    out->leftSolid = 0.0f;
    memcpy(out->surface, g_surface_141300AA8, sizeof(out->surface));
    PopulateTrace_1403180C0(&query, out);
}
