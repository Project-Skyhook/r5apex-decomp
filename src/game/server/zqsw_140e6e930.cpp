// Server: script scalar conversion/query helper.
#include "tier0/platform.h"
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
extern "C" int Convert_140C61770(int);

// @decomp va=0x140e6e930 symbol=ScriptScalar_140E6E930 status=cleaned name=ScriptScalar subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptScalar_140E6E930(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    byte* entity = static_cast<byte*>(receiver);
    int input = *reinterpret_cast<int*>(entity + 0x634c);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = Convert_140C61770(input);
    return Push(vm, result);
}
