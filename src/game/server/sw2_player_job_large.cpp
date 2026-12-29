// Server schedule player job.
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

struct Player
{
    struct Methods
    {
        void* pad[0x2e8 / 8];
        bool (*IsPlayer)(Player*);
    }* methods;
    byte pad[0xcfc - 8];
    bool active;
    byte gap[0x6300 - 0xcfd];
    int state;
};
struct Slots { byte pad[0x3c040]; Player* items[1]; };
struct Globals { byte pad[0x34]; int maxClients; byte gap[0x78 - 0x38]; Slots* slots; };
struct Server
{
    struct Methods
    {
        void* pad[0x3d0 / 8];
        bool (*Busy)(Server*);
    }* methods;
};
extern "C" Server* server_14D4EC388;
extern "C" Globals* globals_14D4EC368;
extern "C" ConVar* enabled_1423A42F8;
extern "C" ConVar* async_1423A3A18;
extern "C" bool pending_14D4EBF18;
extern "C" u32 handle_14D4EBF10;
struct Job
{
    void* context;
    void (*callback)(void*);
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void* next;
    byte pad[16];
};
extern "C" Job g_Jobs_167EE3E00[];
extern "C" byte g_Queue_14D40B3FC;
extern "C" unsigned AllocateJob_14045CDF0();
extern "C" void QueueJob_14045A9D0(byte, unsigned);
extern "C" void SignalQueue_14045A700(byte, int);
extern "C" void RunJob_140D08F60(void*);
}

// @decomp va=0x140d08f70 symbol=SchedulePlayerJob_140D08F70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SchedulePlayerJob_140D08F70()
{
    if (!enabled_1423A42F8->value || !async_1423A3A18->value)
        return;
    static ConVarRef singleCore("sv_single_core_dedi");
    if (!singleCore.variable->value && !server_14D4EC388->methods->Busy(server_14D4EC388))
    {
        for (int i = 1; i <= globals_14D4EC368->maxClients; ++i)
        {
            if (i <= 0 || i > globals_14D4EC368->maxClients || short(i) == -1)
                continue;
            Player* __restrict player = globals_14D4EC368->slots->items[short(i)];
            if (player && player->state != 2 && player->methods->IsPlayer(player))
                player->active = false;
        }
        pending_14D4EBF18 = true;
        byte queue = g_Queue_14D40B3FC;
        unsigned index = AllocateJob_14045CDF0();
        Job& job = g_Jobs_167EE3E00[index];
        job.context = nullptr;
        job.callback = RunJob_140D08F60;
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
        handle_14D4EBF10 = (serial & 0xfffff000) | index | 0x3000;
    }
}
