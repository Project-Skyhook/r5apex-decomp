// Server server query.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" int Query_140CDFB00(void*, const void*);

// @decomp va=0x140d1e280 symbol=Server_Query_140D1E280 status=cleaned name=Server_Query subsys=server_and_world
extern "C" DECOMP_NOINLINE int Server_Query_140D1E280(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto arg = reinterpret_cast<u8*>(&vm->args[1]) + 4;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = Query_140CDFB00(receiver, arg);
    return Push(vm, result);
}
