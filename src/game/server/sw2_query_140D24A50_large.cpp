// Server server query.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
struct Methods { void* pad[54]; int (*query)(void*, const char*); };

// @decomp va=0x140d24a50 symbol=Server_Query_140D24A50 status=cleaned name=Server_Query subsys=server_and_world
extern "C" DECOMP_NOINLINE int Server_Query_140D24A50(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto arg = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = (*static_cast<Methods**>(receiver))->query(receiver, arg);
    return Push(vm, result);
}
