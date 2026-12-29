#include "tier0/platform.h"


namespace
{
struct ServerEntity;

struct ScriptArgument
{
    union
    {
        void* instance;
        const char* string;
    };
    unsigned data;
    u16 flags;
    u16 type;
};

extern "C" void* g_ServerVM_14D4EA680;
extern "C" void* g_Callback_141729268;
extern "C" void* GetScriptInstance_140B5EB70(ServerEntity*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);
}

// @decomp va=0x140cc6670 symbol=InvokeEntityCallback_140CC6670 status=cleaned name=InvokeEntityCallback subsys=server_and_world
extern "C" DECOMP_NOINLINE void InvokeEntityCallback_140CC6670(ServerEntity* entity, const char* reason)
{
    void* callback = g_Callback_141729268;
    if (!callback)
        return;

    ScriptArgument reasonArgument;
    reasonArgument.flags = 0;
    reasonArgument.type = 0x22;
    reasonArgument.string = reason;

    ScriptArgument parameters[2];
    void* instance = entity ? GetScriptInstance_140B5EB70(entity) : nullptr;
    parameters[0].flags = 0;
    parameters[0].type = 0x23;
    parameters[1] = reasonArgument;
    parameters[0].instance = instance;
    CallScript_141055BF0(g_ServerVM_14D4EA680, callback, parameters, 2, nullptr, nullptr);
}
