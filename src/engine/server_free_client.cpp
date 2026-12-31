#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct BaseClientSlot
{
    u8 pad00[0x10]; s32 nSlot; u16 nEntityIndex; u8 pad16[0x35a];
    void* pServer; u8 pad378[0x11]; u8 bActive389; u8 pad38a[0x02];
    s32 nState38c; u8 pad390[0x20]; s32 nSignonState; u8 pad3b4[0x1ec];
    u8 bFlag5a0; u8 pad5a1[0x481af]; s32 nNetSpike; u8 pad48754[0xec];
    BaseClientSlot* pSelf; u8 pad48848[0x1c78];
};
static_assert(sizeof(BaseClientSlot) == 0x4a4c0, "Client slot stride");

struct BaseServer
{
    u8 pad00[0x10]; s32 nServerState; u8 pad14[0x3a8];
    s32 nMaxSlots; s32 nMaxClients; u8 pad3c4[0x3c]; BaseClientSlot clients[];
};
struct CommandLineVtbl { u8 pad00[0x20]; const char* (*CheckParm)(void*, const char*, const char**); };
struct CommandLine { CommandLineVtbl* vtbl; };
extern "C" u8 g_CmdLineReady_167208b0d;
extern "C" CommandLine g_CmdLine_141f07600;
extern "C" {
    void Client_Clear_140302fd0(BaseClientSlot* c);
    s64 Net_Atoi_14047c560(const char* s);
}
}

// @decomp va=0x140310b20 symbol=CBaseServer_GetFreeClient status=cleaned name=sub_140310b20 subsys=network

extern "C" DECOMP_NOINLINE BaseClientSlot* CBaseServer_GetFreeClient(BaseServer* self, bool isBot)
{
    const s32 start = isBot ? self->nMaxClients : 0;
    _ReadBarrier();
    const s32 end = isBot ? self->nMaxSlots : self->nMaxClients;
    const s32 state = self->nServerState;
    s32 i = start;
    for (; i < end; ++i)
    {
        BaseClientSlot* slot = &self->clients[i];
        if (!slot->bFlag5a0 && slot->nState38c != state && slot->nSignonState < 2)
            goto found;
    }
    return nullptr;

found:
    if (i >= end)
        return nullptr;
    BaseClientSlot* c = &self->clients[i];
    c->nSlot = i;
    c->nEntityIndex = static_cast<u16>(i + 1);
    c->pServer = self;
    c->bActive389 = 1;
    c->pSelf = c;
    Client_Clear_140302fd0(c);
    {
        CommandLine* cl = &g_CmdLine_141f07600;
        if (!g_CmdLineReady_167208b0d)
            cl = nullptr;
        const char* value = nullptr;
        if (cl->vtbl->CheckParm(cl, "-netspike", &value) && value)
            c->nNetSpike = static_cast<s32>(Net_Atoi_14047c560(value));
    }
    return c;
}
