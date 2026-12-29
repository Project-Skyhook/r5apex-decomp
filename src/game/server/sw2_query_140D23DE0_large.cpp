// Server server query.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" int Query_140B4F7B0(void*, int, const char*);

// @decomp va=0x140d23de0 symbol=Server_Query_140D23DE0 status=cleaned name=Server_Query subsys=server_and_world
extern "C" DECOMP_NOINLINE int Server_Query_140D23DE0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const char* key = vm->args[2].stringObject + 0x40;
    Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = Query_140B4F7B0(receiver, index, key);
    return Push(vm, result);
}
