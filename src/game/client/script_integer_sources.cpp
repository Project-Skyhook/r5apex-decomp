#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client script bindings: integer source readers.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

extern int g_value_1666ED244;

// @decomp va=0x1407ab260 symbol=ClientScript_ReadInt_1407AB260 status=cleaned name=ClientScript_ReadInt_1407AB260 subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientScript_ReadInt_1407AB260(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = g_value_1666ED244;
    return Push(vm, result);
}

// @decomp va=0x1407ad5d0 symbol=ClientScript_ReadInt_1407AD5D0 status=cleaned name=ClientScript_ReadInt_1407AD5D0 subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientScript_ReadInt_1407AD5D0(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = -1;
    return Push(vm, result);
}

extern int g_value_14D41510C;

// @decomp va=0x1407b0e00 symbol=ClientScript_ReadInt_1407B0E00 status=cleaned name=ClientScript_ReadInt_1407B0E00 subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientScript_ReadInt_1407B0E00(VM* vm)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = g_value_14D41510C;
    return Push(vm, result);
}
