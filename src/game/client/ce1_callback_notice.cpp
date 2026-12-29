#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CHLClient::vfunc_155 (ClientCallback155).
// ---------------------------------------------------------------------------

namespace
{
struct ScriptArgument
{
    union
    {
        u64 raw;
        int integer;
        const char* string;
    };
    unsigned data;
    u16 flags;
    u16 type;
};

struct ClientNotification
{
    int code;
    int reserved;
    volatile int kind;
    char text[20];
    s64 identifier;
};

extern "C" void* volatile g_UIVM_14D4151F0;
extern "C" void* g_Callback155_1417203A8;
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);
}

// @decomp va=0x1405c35b0 symbol=ClientCallback155_1405C35B0 status=cleaned name=CHLClient::vfunc_155 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientCallback155_1405C35B0(void*, const ClientNotification* notification)
{
    void* callback = g_Callback155_1417203A8;
    if (!callback)
        return;

    char id[32];
    Format_14047CBE0(id, sizeof(id), "%lld", notification->identifier);
    const int kind = notification->kind;
    void* vm = g_UIVM_14D4151F0;
    ScriptArgument arguments[4];
    arguments[0].raw = 0;
    arguments[0].integer = kind;
    arguments[1].raw = 0;
    arguments[1].integer = notification->code;
    arguments[2].string = id;
    arguments[3].string = notification->text;
    arguments[0].flags = 0;
    arguments[0].type = 5;
    arguments[1].flags = 0;
    arguments[1].type = 5;
    arguments[2].flags = 0;
    arguments[2].type = 0x22;
    arguments[3].flags = 0;
    arguments[3].type = 0x22;
    CallScript_141055BF0(vm, callback, arguments, 4, nullptr, nullptr);
}




