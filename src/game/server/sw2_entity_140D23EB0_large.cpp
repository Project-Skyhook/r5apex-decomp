// Server VScript binding for get body group.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_NoBodyGroup_141432DF0[];
extern "C" int GetBodyGroup_140B4F470(void*, const char*);
// @decomp va=0x140d23eb0 symbol=SQ_GetBodyGroup status=cleaned name=SQ_GetBodyGroup subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetBodyGroup(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const char* name = vm->args[1].stringObject + 0x40;
    int value;
    if (name && *name)
        value = GetBodyGroup_140B4F470(receiver, name);
    else
    {
        ScriptError_1408DDB70(g_NoBodyGroup_141432DF0);
        value = -1;
    }
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = value;
    return Push(vm, result);
}
