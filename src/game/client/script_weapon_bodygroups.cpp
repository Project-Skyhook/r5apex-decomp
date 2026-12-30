#include <intrin.h>
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" void SetBodygroups_1408B3B60(void*, const char*, const Value*);

// @decomp va=0x1408f59b0 symbol=ScriptWeaponBodygroups_1408F59B0 status=cleaned name=ScriptWeaponBodygroups subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptWeaponBodygroups_1408F59B0(VM* vm)
{
    Value arg;
    const Value* args = vm->args;
    const Value* modsInput = args[3].type == 0x01000001 ? nullptr : &arg;
    u64 modsBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(modsInput)));
    const Value* mods = reinterpret_cast<const Value*>(modsBits);
    const char* weapon = args[2].stringObject;
    arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    SetBodygroups_1408B3B60(entity, weapon + 0x40, mods);
    return Finish(vm, 0);
}
