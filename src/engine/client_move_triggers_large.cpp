// Source Engine: Notifies the client trigger system of a moved trigger volume's bounds.
#include "tier0/pointer_bits.h"

namespace
{
using Handle = void*;
struct TriggerQuery
{
    byte reserved[0x1c70];
    byte bounds[0x1a50];
    Handle trigger;
    byte pad[12];
    unsigned count;
    Handle hits[5000];
};

struct TriggerSystem
{
    struct Methods
    {
        void* reserved[81];
        void (*touch)(TriggerSystem*, Handle, Handle);
    }* methods;
};

extern "C" TriggerSystem* g_Triggers_14B37C3C0;
extern "C" byte g_Partition_14C01BAA0[];
extern "C" void InitQuery_140259670(TriggerQuery*, Handle);
extern "C" void Enumerate_1402F1900(void*, unsigned short, void*, int, TriggerQuery*);
}

// @decomp va=0x14025a6b0 symbol=NotifyClientTriggerMove_14025A6B0 status=cleaned name=NotifyClientTriggerMove subsys=engine_core
extern "C" DECOMP_NOINLINE void NotifyClientTriggerMove_14025A6B0(Handle trigger, void* bounds, void* previous)
{
    TriggerQuery query;
    InitQuery_140259670(&query, trigger);
    bounds = query.bounds;
    Enumerate_1402F1900(g_Partition_14C01BAA0, 2, &bounds, 1, &query);
    for (unsigned i = 0; i < query.count; ++i)
        g_Triggers_14B37C3C0->methods->touch(g_Triggers_14B37C3C0, query.hits[i], query.trigger);
}

// @decomp va=0x1402055e0 symbol=EngineClient_NotifyTriggerMove status=cleaned name=CEngineClient::vfunc_301 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineClient_NotifyTriggerMove(void*, void* entity, void*, void* previous)
{
    NotifyClientTriggerMove_14025A6B0(PointerOps::ThroughSimd(entity), entity, PointerOps::ThroughSimd(previous));
}
