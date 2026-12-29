// Server VScript binding for get index.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
// @decomp va=0x140d19680 symbol=SQ_GetIndex status=cleaned name=SQ_GetIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetIndex(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    short& index = *reinterpret_cast<short*>(static_cast<u8*>(receiver) + 0x58);
    Value result;
    result.object = nullptr;
    result.tag = 0x05000002;
    int value = 0;
    if (index != -1)
        value = index;
    result.integer = value;
    return Push(vm, result);
}
