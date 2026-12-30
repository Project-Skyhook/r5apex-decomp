#include "tier0/platform.h"

namespace
{
struct Arguments
{
    int source;
    int count;
    byte storage[0x410];
    const char* first;
};

struct SessionRecord
{
    u32 handle;
    byte pad[0x574];
};

struct Session
{
    int state;
};

struct SessionSlot
{
    void* owner;
    Session* session;
};

struct StringValue
{
    byte pad[0x58];
    const char* text;
};

extern "C"
{
    extern bool g_Busy_1418512E7;
    extern u32 g_Session_167106044;
    extern SessionRecord g_Records_14C064494[];
    extern SessionSlot g_Slots_14C113490[];
    extern bool g_Connecting_141845E62;
    extern u32 g_ConnectFlags_14173E108;
    extern StringValue* g_ConnectValue_14173E118;
    void Net_StartConnect(const char*);
    bool InitSessionState_140333150(const char*, int, const char*);
}
}

// @decomp va=0x1402c27a0 symbol=ConnectCommand_1402C27A0 status=cleaned name=ConnectCommand subsys=network
extern "C" DECOMP_NOINLINE void ConnectCommand_1402C27A0(const Arguments* args)
{
    if (args->count == 2)
        Net_StartConnect(args->first);
    else
        Net_StartConnect("");
}

// @decomp va=0x1402c27c0 symbol=StartSessionCommand_1402C27C0 status=cleaned name=StartSessionCommand subsys=network
extern "C" DECOMP_NOINLINE void StartSessionCommand_1402C27C0(const Arguments* args)
{
    const char* local = args->count == 2 ? args->first : "";
    if (g_Busy_1418512E7)
        return;
    const u32 index = g_Session_167106044 & 0xffffu;
    SessionSlot* slot = index <= 512 && g_Records_14C064494[index].handle == g_Session_167106044 ? &g_Slots_14C113490[index] : nullptr;
    if (slot && slot->session->state != 2)
        return;
    if (g_Connecting_141845E62)
        return;
    const char* name = (g_ConnectFlags_14173E108 & 0x1000) ? "FCVAR_NEVER_AS_STRING" :
        (g_ConnectValue_14173E118->text ? g_ConnectValue_14173E118->text : "");
    InitSessionState_140333150(name, 0, local);
}
