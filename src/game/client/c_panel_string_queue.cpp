#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Panel
{
    byte reserved[6];
    u8 group;
    byte gap[17];
    bool deferred;
};

struct Block { byte reserved[12]; u32 used; };

struct Queue { byte reserved[24]; Block* block; };

struct Payload
{
    void (*apply)(const char**, const char*);
    const char** destination;
    const char* text;
};

extern "C" Queue g_MainQueue_164713340;
extern "C" Queue g_DrawQueue_164713320;
extern "C" void* Arena_Alloc_140437FB0(Queue*, u32);
extern "C" byte* T1_7B4F70(byte*);
extern "C" void ReleaseStr_71C430(const char**, const char*);
extern "C" void StringPool_Replace_14071C3C0(const char**, const char*);
extern "C" byte g_StringPool_1647148A8[];
extern "C" const char* InternString_1407A1BF0(void*, const char*);
}

// @decomp va=0x140721fd0 symbol=SetString_140721FD0 status=cleaned name=QueueString subsys=client_entities
extern "C" DECOMP_NOINLINE void SetString_140721FD0(Panel* panel, const char** destination, const char* text)
{
    if (!panel->deferred)
    {
        StringPool_Replace_14071C3C0(destination, text);
        return;
    }

    const char* pooled;
    if (!*text)
        pooled = "";
    else
    {
        const char* result = InternString_1407A1BF0(g_StringPool_1647148A8, text);
        pooled = result ? result : "!!! OUT OF STRING MEM !!!";
    }

    Queue* queue = panel->group < 2 ? &g_MainQueue_164713340 : &g_DrawQueue_164713320;
    byte* command = static_cast<byte*>(Arena_Alloc_140437FB0(queue, sizeof(Payload)));
    *reinterpret_cast<decltype(&T1_7B4F70)*>(command) = T1_7B4F70;
    u32 address;
    _addcarry_u32(0, u32(reinterpret_cast<u64>(command)), 8, &address);
    const u32 offset = -address & 7;
    auto* payload = reinterpret_cast<Payload*>(command + offset + 8);
    payload->apply = ReleaseStr_71C430;
    payload->destination = destination;
    *reinterpret_cast<const char**>(reinterpret_cast<u64>(command) + offset + 8 + offsetof(Payload, text)) = pooled;
    queue->block->used += offset + 32;
}
