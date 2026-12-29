// Server script get highlight.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_HighlightError_141433EF0[];

// @decomp va=0x140d15fb0 symbol=Script_GetHighlight_140D15FB0 status=cleaned name=Script_GetHighlight subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_GetHighlight_140D15FB0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& param = vm->args[2];
    int slot = param.type == 0x05000002 ? param.integer : int(param.number);
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    struct Vector { float x, y, z; };
    Vector value;
    if (unsigned(index) <= 7)
        value = reinterpret_cast<Vector*>(static_cast<u8*>(entity) + 0x120)[index * 2 + slot];
    else
    {
        ScriptError_1408DDB70(g_HighlightError_141433EF0, 8, index);
        value.y = value.x = value.z = 0.0f;
    }
    Value result;
    result.type = 0x40000;
    float* data = reinterpret_cast<float*>(&result);
    data[1] = value.x;
    data[2] = value.y;
    data[3] = value.z;
    return Push(vm, result);
}
