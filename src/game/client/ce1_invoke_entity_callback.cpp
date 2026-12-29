#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: InvokeEntityCallback.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity;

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

extern "C" void* g_ClientVM_14D4D9700;
extern "C" void* g_Callback_1417222E8;
extern "C" void* GetScriptInstance_1407D9330(ClientEntity*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);
}

// @decomp va=0x1405f4c30 symbol=InvokeEntityCallback_1405F4C30 status=cleaned name=InvokeEntityCallback subsys=client_entities
extern "C" DECOMP_NOINLINE void InvokeEntityCallback_1405F4C30(ClientEntity* entity, const char* reason)
{
    void* callback = g_Callback_1417222E8;
    if (!callback)
        return;

    ScriptArgument reasonArgument;
    reasonArgument.flags = 0;
    reasonArgument.type = 0x22;
    reasonArgument.string = reason;

    ScriptArgument parameters[2];
    void* instance = entity ? GetScriptInstance_1407D9330(entity) : nullptr;
    parameters[0].flags = 0;
    parameters[0].type = 0x23;
    parameters[1] = reasonArgument;
    parameters[0].instance = instance;
    CallScript_141055BF0(g_ClientVM_14D4D9700, callback, parameters, 2, nullptr, nullptr);
}
