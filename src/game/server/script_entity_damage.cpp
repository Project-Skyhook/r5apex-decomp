#include "vscript/script_variant.h"

namespace
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;
extern "C" void* ScriptInstance_140B5EB70(void*);

struct DamageArgument
{
    void* owner;
    void* damageInfo;
};
extern "C" void* g_DamageCallback_141729188;
extern "C" byte g_DamageType_142348D70[];
extern "C" void* RegisterInstance_141056680(void*, void*, DamageArgument*, u32);
extern "C" void ReleaseInstance_1410567B0(void*, void*);
}

// @decomp va=0x140bb4bc0 symbol=DispatchEntityDamage_140BB4BC0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEntityDamage_140BB4BC0(void*, void* entity, void* info)
{
    if (!g_DamageCallback_141729188)
        return;
    DamageArgument damage = {nullptr, info};
    void* handle = RegisterInstance_141056680(g_ServerVM_14D4EA680, g_DamageType_142348D70, &damage, 0xA008000);
    void* instance = entity ? ScriptInstance_140B5EB70(entity) : nullptr;
    Variant args[2];
    args[0].flags = 0;
    args[1].flags = 0;
    args[0].kind = 35;
    args[1].kind = 35;
    args[0].object = instance;
    args[1].object = handle;
    ScriptCall_141055BF0(g_ServerVM_14D4EA680, g_DamageCallback_141729188, args, 2, nullptr, nullptr);
    ReleaseInstance_1410567B0(g_ServerVM_14D4EA680, handle);
}
