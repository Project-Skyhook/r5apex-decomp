// Source Engine: Network server visibility and console cleanup helpers.
#include "tier0/platform.h"
#include <windows.h>

// =============================================================================
// 0x14030da40 - Update client entity visibility bit and dirty flag
// =============================================================================
struct ConVarIntN3 { u8 pad00[0x6c]; s32 value; };
struct ClientVisSlot30d
{
    u8  pad00[0x71c];
    u8  flag71c; // +0x71c
    u8  pad71d[0x93];
    s32 state;   // +0x7b0
    u8  pad7b4[0x204];
    s32 team;    // +0x9b8
    u8  pad9bc[0x4a4c0 - 0x9bc];
};
struct ServerVis30d
{
    u8  pad00[0x3bc];
    s32 maxClients; // +0x3bc
    u8  pad3c0[0x252643c - 0x3c0];
    u8  flags[64];  // +0x252643c
};
extern ConVarIntN3* g_pVisConVar30d; // 0x141841cb8
extern u8 g_VisDirty30d;             // 0x14b37ca62

// @decomp va=0x14030da40 symbol=Server_UpdateVisFlag status=cleaned name=sub_14030da40 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall Server_UpdateVisFlag(ServerVis30d* self, s32 team)
{
    u8 prev = self->flags[team];
    u8 next = 1;
    if (g_pVisConVar30d->value != 0)
    {
        s32 maxC = self->maxClients;
        for (s32 i = 0; i < maxC; ++i)
        {
            ClientVisSlot30d* c = (ClientVisSlot30d*)((u8*)self + (s64)i * 0x4a4c0);
            if (c->state >= 2 && c->team == team && c->flag71c == 0)
            {
                next = 0;
                break;
            }
        }
    }
    self->flags[team] = next;
    if (next != prev)
    {
        if (!g_VisDirty30d)
            g_VisDirty30d = 1;
    }
}

// =============================================================================
// 0x1402daaa0 - Clear NetConsole items and close handles
// =============================================================================
struct NetConsoleItem2da { HANDLE handle; u8 data[0x18]; void* ctx; };
struct NetConsoleCb2da { u64 pad00; u64 pad08; void (__fastcall* OnClose)(void* self, HANDLE h, void* data, void* ctx); };
struct NetConsoleList2da { NetConsoleCb2da** cb; NetConsoleItem2da* items; u8 pad10[0x10]; s32 count; };

// @decomp va=0x1402daaa0 symbol=NetConsole_ClearItems status=cleaned name=sub_1402daaa0 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall NetConsole_ClearItems(NetConsoleList2da* self)
{
    s64 n = (s64)self->count;
    for (s64 i = 0; i < n; ++i)
    {
        NetConsoleItem2da* it = &self->items[i];
        if (self->cb)
            (*self->cb)->OnClose(self->cb, it->handle, it->data, it->ctx);
        CloseHandle(it->handle);
    }
    self->count = 0;
}
