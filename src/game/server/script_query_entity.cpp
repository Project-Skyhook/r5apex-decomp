#include "vscript/script_query_entity.h"

using namespace ScriptBinding;
extern "C" s32 QueryEnt_140C483F0(const Value*, s32);

// @decomp va=0x140c82b90 size=192 symbol=Script_QueryEntity_140C82B90 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_QueryEntity_140C82B90(VM* vm)
{
    return QueryEntity(vm, QueryEnt_140C483F0);
}
