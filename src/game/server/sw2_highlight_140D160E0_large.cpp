// Server script get highlight.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_HighlightError_141433EF0[];

// @decomp va=0x140d160e0 symbol=Script_GetHighlight_140D160E0 status=cleaned name=Script_GetHighlight subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_GetHighlight_140D160E0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    float value;
    if (unsigned(index) <= 7)
        value = static_cast<float>(static_cast<int>(((reinterpret_cast<volatile unsigned*>(static_cast<u8*>(entity) + 0x1e0)[index] >> 16) & 255))) * 8.0f / 255.0f;
    else
    {
        ScriptError_1408DDB70(g_HighlightError_141433EF0, 8, index);
        value = 0;
    }
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000004;
    result.number = value;
    return Push(vm, result);
}
