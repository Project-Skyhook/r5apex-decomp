// Source Engine: Notifies the server trigger system of a moved trigger volume's bounds.
#include "tier0/platform.h"

namespace
{
using Handle = u16;
struct TriggerQuery
{
    byte reserved[0x1c70];
    byte bounds[0x1a4c];
    Handle trigger;
    byte pad[14];
    unsigned count;
    Handle hits[8192];
};

struct TriggerSystem
{
    struct Methods
    {
        void* reserved[4];
        void (*touch)(TriggerSystem*, Handle, Handle);
    }* methods;
};

extern "C" TriggerSystem* g_Triggers_14B37DE78;
extern "C" byte g_Partition_14C01BB10[];
extern "C" void InitQuery_140259220(TriggerQuery*, Handle);
extern "C" void Enumerate_1402F1900(void*, unsigned short, void*, int, TriggerQuery*);
}

// @decomp va=0x14025a600 symbol=NotifyTriggerMove_14025A600 status=cleaned name=NotifyTriggerMove subsys=engine_core
extern "C" DECOMP_NOINLINE void NotifyTriggerMove_14025A600(Handle trigger, void* bounds)
{
    TriggerQuery query;
    InitQuery_140259220(&query, trigger);
    bounds = query.bounds;
    Enumerate_1402F1900(g_Partition_14C01BB10, 2, &bounds, 0, &query);
    for (unsigned i = 0; i < query.count; ++i)
        g_Triggers_14B37DE78->methods->touch(g_Triggers_14B37DE78, query.hits[i], query.trigger);
}
