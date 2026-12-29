// Server VScript binding for get network index.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_NoIndex_14150A650[];
// @decomp va=0x140d19730 symbol=SQ_GetNetworkIndex status=cleaned name=SQ_GetNetworkIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetNetworkIndex(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    short& index = *reinterpret_cast<short*>(static_cast<u8*>(receiver) + 0x58);
    if (index == -1)
        ScriptError_1408DDB70(g_NoIndex_14150A650);
    int value = 0;
    if (index != -1)
        value = index;
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}
