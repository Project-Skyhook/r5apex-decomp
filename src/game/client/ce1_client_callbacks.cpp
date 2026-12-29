#include "tier0/platform.h"

namespace
{
struct ScriptArgument
{
    union
    {
        u64 raw;
        int integer;
    };
    unsigned data;
    u16 flags;
    u16 type;
};

extern "C" void* g_UIVM_14D4151F0;
extern "C" void* g_Callback152_1417202A8;
extern "C" void* g_Callback153_1417202E8;
extern "C" void* g_Callback154_141720308;
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);

FORCEINLINE void Invoke(void* callback, int value)
{
    if (callback)
    {
        ScriptArgument argument;
        argument.raw = 0;
        argument.flags = 0;
        argument.type = 5;
        argument.integer = value;
        CallScript_141055BF0(g_UIVM_14D4151F0, callback, &argument, 1, nullptr, nullptr);
    }
}

}

// @decomp va=0x1405c34c0 symbol=ClientCallback152_1405C34C0 status=matched name=CHLClient::vfunc_152 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientCallback152_1405C34C0(void*, int value)
{
    Invoke(g_Callback152_1417202A8, value);
}

// @decomp va=0x1405c3510 symbol=ClientCallback153_1405C3510 status=matched name=CHLClient::vfunc_153 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientCallback153_1405C3510(void*, int value)
{
    Invoke(g_Callback153_1417202E8, value);
}

// @decomp va=0x1405c3560 symbol=ClientCallback154_1405C3560 status=matched name=CHLClient::vfunc_154 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientCallback154_1405C3560(void*, int value)
{
    Invoke(g_Callback154_141720308, value);
}


