// Server AI schedule NPC job.
// @decomp-remove-flags /GT
// @decomp-flags /GA

#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x24];
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

struct NPC
{
    byte pad[0x5970];
    unsigned job;
    bool pending;
    byte pad2[0x5bf8 - 0x5975];
    unsigned capabilities;
};
struct Job
{
    NPC* context;
    void (*callback)(NPC*);
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void* next;
    byte pad[16];
};
extern "C" Job g_Jobs_167EE3E00[];
extern "C" byte g_Queue_14D40B3FC;
extern "C" ConVar* g_Async_1427C00C8;
extern "C" unsigned AllocateJob_14045CDF0();
extern "C" void QueueJob_14045A9D0(byte, unsigned);
extern "C" void SignalQueue_14045A700(byte, int);
extern "C" void Prepare_140CCB7C0(NPC*);
extern "C" void RunJob_140E8AEF0(NPC*);
}

// @decomp va=0x140e8af60 symbol=ScheduleNPCJob_140E8AF60 status=cleaned name=ScheduleNPCJob subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ScheduleNPCJob_140E8AF60(NPC* npc)
{
    npc->pending = true;
    if (!(npc->capabilities & 0x200400))
        return;

    static ConVarRef singleCore("sv_single_core_dedi");
    if (!singleCore.variable->value && g_Async_1427C00C8->value)
    {
        Prepare_140CCB7C0(npc);
        byte queue = g_Queue_14D40B3FC;
        unsigned index = AllocateJob_14045CDF0();
        Job& job = g_Jobs_167EE3E00[index];
        job.context = npc;
        job.callback = RunJob_140E8AEF0;
        job.queue = queue;
        job.flags = 0;
        job.reserved = 0;
        job.count = 1;
        job.start = 0;
        job.end = 0;
        job.next = nullptr;
        unsigned serial = unsigned(job.state >> 32);
        _ReadWriteBarrier();
        QueueJob_14045A9D0(queue, index);
        SignalQueue_14045A700(queue, 1);
        npc->job = (serial & 0xfffff000) | index | 0x3000;
    }
}
