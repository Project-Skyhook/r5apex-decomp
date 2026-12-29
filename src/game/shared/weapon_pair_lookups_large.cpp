// Source Engine: Script bindings for paired client and server weapon entity lookups.
#include "vscript/script_instance.h"

namespace WeaponScriptCalls
{
using namespace ScriptBinding;

extern "C" SQTypeTag g_clientTag_141F30CF0;
extern "C" SQTypeTag g_serverTag_1423A29D0;
extern "C" void PushClient_1405A90B0(VM*, void*);
extern "C" void PushServer_140B38440(VM*, void*);
extern "C" void* Lookup_1409DB3C0(void*, void*, int);
extern "C" void* Lookup_140FA3580(void*, void*, int);

static FORCEINLINE void* Entity(VM* vm, int index, SQTypeTag* type)
{
    Value arg = vm->args[index];
    return CastType(index == 2 ? static_cast<void*>(vm) : static_cast<void*>(vm->args), &arg, type);
}
}
using namespace WeaponScriptCalls;

// @decomp va=0x140a1d3b0 symbol=SQ_WeaponLookup_140A1D3B0 status=cleaned name=SQ_ClientWeaponLookup subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_WeaponLookup_140A1D3B0(VM* vm)
{
    auto& arg = vm->args[3];
    int param = arg.type == 0x5000002 ? arg.integer : int(arg.number);
    void* second = Entity(vm, 2, &g_clientTag_141F30CF0);
    void* first = Entity(vm, 1, &g_clientTag_141F30CF0);
    PushClient_1405A90B0(vm, Lookup_1409DB3C0(first, second, param));
    return Finish(vm, 1);
}

// @decomp va=0x140fe3340 symbol=SQ_WeaponLookup_140FE3340 status=cleaned name=SQ_ServerWeaponLookup subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_WeaponLookup_140FE3340(VM* vm)
{
    auto& arg = vm->args[3];
    int param = arg.type == 0x5000002 ? arg.integer : int(arg.number);
    void* second = Entity(vm, 2, &g_serverTag_1423A29D0);
    void* first = Entity(vm, 1, &g_serverTag_1423A29D0);
    PushServer_140B38440(vm, Lookup_140FA3580(first, second, param));
    return Finish(vm, 1);
}
