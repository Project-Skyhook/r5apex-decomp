#include "vscript/script_query_entity.h"

using namespace ScriptBinding;
extern "C" s32 QueryEnt_1408B42D0(const Value*, s32);

// @decomp va=0x1408f5740 size=192 symbol=Script_QueryEntity_1408F5740 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_QueryEntity_1408F5740(VM* vm)
{
    return QueryEntity(vm, QueryEnt_1408B42D0);
}
