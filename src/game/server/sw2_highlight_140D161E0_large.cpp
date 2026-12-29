// Server script get highlight.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_HighlightError_141433EF0[];

// @decomp va=0x140d161e0 symbol=Script_GetHighlight_140D161E0 status=cleaned name=Script_GetHighlight subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_GetHighlight_140D161E0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (unsigned(index) <= 7)
        value = ((reinterpret_cast<volatile unsigned*>(static_cast<u8*>(entity) + 0x1e0)[index] >> 8) & 255);
    else
    {
        ScriptError_1408DDB70(g_HighlightError_141433EF0, 8, index);
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}
