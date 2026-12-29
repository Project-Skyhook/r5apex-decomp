// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct ConVar
{
    struct Methods
    {
        void* slots[16];
        void (*SetInt)(ConVar*, int);
    }* methods;
};
struct Search
{
    bool active, cancelled;
    float started, lastPing;
    bool ping;
    u64 token;
    bool retry;
    int attempts, type;
    byte pad[4];
    char name[32];
    byte pad2[24];
    int count;
    byte pad3[0xecb0 - 0x64];
    bool submit;
    int status;
    byte payload[0x58];
    u32 handle;
    byte pad4[0xf514 - 0xed14];
    byte buffer[0x320];
    byte pad5[4];
    bool connecting;
};
static_assert(sizeof(Search) == 0xf840, "Search stride");
struct Server { u64 pad; int state; byte pad2[0x25264e8-12]; Search searches[130]; };
struct Slot { u32 handle; byte pad[0x574]; };
struct Request { int state; u32 token; byte pad[0x490]; int flags; };
struct Entry { Request* object; int* state; };
extern "C" {
extern int g_Mode_14180A128;
extern ConVar *g_Clear_141872B18, *g_Reset_14173E758;
extern byte g_Search_14B37C530[452];
extern Server g_Server_16073AE00;
extern Slot g_Slots_14C064494[];
extern Entry g_Entries_14C113490[];
extern volatile long g_Sequence_14C05F53C;
void UpdatePartySearchStatus_140332360(void*);
double Time_140466C00();
char* CopyText_1411BD6D0(char*, const char*, size_t);
static DECOMP_NOINLINE void AbortSearch_14032A670(u32 handle)
{
    u32 index = handle & 0xffff;
    if (index <= 512 && g_Slots_14C064494[index].handle == handle)
    {
        Entry* entry = &g_Entries_14C113490[index];
        if (entry)
        {
            Request* request = entry->object;
            if (request->state != 3 && request->state != 0)
            {
                u16 low = u16(request->token);
                u32 seq = _InterlockedIncrement(&g_Sequence_14C05F53C);
                entry->object->token = (seq << 16) | low;
                entry->object->flags = 0;
                entry->object->state = 3;
            }
        }
    }
}
}
}

// @decomp va=0x1402495c0 symbol=RestartSearch_1402495C0 status=matched name=sub_1402495c0 subsys=engine_core
extern "C" DECOMP_NOINLINE void RestartSearch_1402495C0()
{
    if (g_Mode_14180A128 >= 2)
        return;
    g_Clear_141872B18->methods->SetInt(g_Clear_141872B18, 0);
    g_Reset_14173E758->methods->SetInt(g_Reset_14173E758, 0);
    memset(g_Search_14B37C530, 0, sizeof(g_Search_14B37C530));
    UpdatePartySearchStatus_140332360(g_Search_14B37C530);
    for (s64 i = 0, left = 130; left; --left, ++i)
    {
        Search& old = g_Server_16073AE00.searches[i];
        if (old.active)
        {
            old.cancelled = true;
            AbortSearch_14032A670(old.handle);
            old.active = false;
        }
    }
    if (g_Server_16073AE00.state >= 2)
        return;
    Search* search;
    char* name;
    int *attempts, *count;
    bool* retry;
    for (unsigned i = 0; i < 130; ++i)
    {
        if (!g_Server_16073AE00.searches[i].active)
        {
            search = &g_Server_16073AE00.searches[i];
            name = g_Server_16073AE00.searches[i].name;
            attempts = &g_Server_16073AE00.searches[i].attempts;
            count = &g_Server_16073AE00.searches[i].count;
            retry = &g_Server_16073AE00.searches[i].retry;
            goto start;
        }
    }
    // Cancelling all active requests above leaves a free slot.
    search = nullptr;
    name = (char*)offsetof(Search, name);
    attempts = (int*)offsetof(Search, attempts);
    count = (int*)offsetof(Search, count);
    retry = (bool*)offsetof(Search, retry);
start:
    search->active = true;
    search->cancelled = false;
    search->started = float(Time_140466C00());
    search->lastPing = -1.f;
    search->ping = false;
    search->token = 0;
    search->type = 2;
    search->count = 0;
    search->submit = false;
    search->status = 0;
    search->connecting = false;
    search->name[0] = 0;
    memset(search->buffer, 0, sizeof(search->buffer));
    CopyText_1411BD6D0(name, "", sizeof(search->name));
    name[31] = 0;
    *attempts = 0;
    *count = 0;
    *retry = true;
}
