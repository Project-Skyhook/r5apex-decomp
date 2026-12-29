#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD script bindings: entity float and integer readers.
// ---------------------------------------------------------------------------

extern "C" float EntityQuery_1409830E0(void* entity);

// @decomp va=0x1409bf220 symbol=SQ_EntityFloat_1409BF220 status=cleaned name=SQ_EntityFloat subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_EntityFloat_1409BF220(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::GetFloat(vm, EntityQuery_1409830E0);
}

extern "C" int EntityQuery_140984880(void* entity);

// @decomp va=0x1409bfca0 symbol=SQ_EntityInt_1409BFCA0 status=cleaned name=SQ_EntityInt subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_EntityInt_1409BFCA0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::GetInt(vm, EntityQuery_140984880);
}
