// Server: validates stat index and returns the queried stat value.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140e7a9b0 symbol=GetStat_140E7A9B0 status=cleaned name=GetStat subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetStat_140E7A9B0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (unsigned(index) <= 13)
        value = reinterpret_cast<int*>(static_cast<u8*>(entity) + 0x6308)[index];
    else
    {
        ScriptError_1408DDB70("Stat index %i is invalid; see console for list of valid values", index);
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}
