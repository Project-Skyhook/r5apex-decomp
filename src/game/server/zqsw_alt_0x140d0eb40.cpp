// Server: services queued entity events from the pool.
// @decomp-ltcg
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Entity
{
    u8 pad[8];
    int handle;
};

struct Variant
{
    union { int number; u64 value[2]; };
    int handle;
    int type;
};

struct Event
{
    int kind;
    float time;
    const char* target;
    const char* action;
    int activator;
    int caller;
    int output;
    int entity;
    int flags;
    u8 reserved[0xc];
    Variant parameters[2];
    Event* next;
    Event* prev;
};
static_assert(sizeof(Event) == 0x78, "Event size");

struct Block
{
    Block* next;
};

struct Pool
{
    int blockSize;
    int capacity;
    int grow;
    int used;
    int peak;
    u16 alignment;
    u16 blobs;
    u8 reserved[8];
    Block* free;
};

struct Globals
{
    u8 pad[0x10];
    float time;
};

extern "C" Pool g_Pool_1423A32F0;
extern "C" Event g_Queue_1423A55F0;
extern "C" Globals* g_entityList_14D4EC368;
extern "C" void AddBlob_1404795B0(Pool*);

extern "C" bool g_StepMode_14D4EBF19;
extern "C" int g_Steps_1417255D8;
extern "C" void DispatchEvent_140D0E600(float, Event*);
extern "C" void DestroyEvent_140CCF4C0(Event*);
}

// @decomp va=0x140d0eb40 symbol=ServiceEvents_140D0EB40 status=cleaned name=ServiceEvents subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServiceEvents_140D0EB40()
{
    if (g_StepMode_14D4EBF19 && g_Steps_1417255D8 <= 0)
        return;
    for (Event* event = g_Queue_1423A55F0.next; event; event = g_Queue_1423A55F0.next)
    {
        float now = g_entityList_14D4EC368->time;
        if (!(now >= event->time))
            break;
        DispatchEvent_140D0E600(now, event);
        event->prev->next = event->next;
        if (event->next)
            event->next->prev = event->prev;
        DestroyEvent_140CCF4C0(event);
        Block* block = reinterpret_cast<Block*>(event);
        --g_Pool_1423A32F0.used;
        bool stepping = g_StepMode_14D4EBF19;
        block->next = g_Pool_1423A32F0.free;
        g_Pool_1423A32F0.free = block;

        if (stepping && (g_Steps_1417255D8 <= 0 || --g_Steps_1417255D8 <= 0))
            break;
    }
}
