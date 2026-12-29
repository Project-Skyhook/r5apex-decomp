// Source Engine game/shared: GetScriptConfigFloat implementation.
#include "vscript/script_numeric.h"

namespace
{
using ScriptNumeric::VM;
using ScriptNumeric::Value;
}

extern "C" void* g_ConfigData_142346BC8;
extern "C" f32 ReadConfigFloat_140474A20(void* values, const char* key, f32 fallback);
extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" const char g_InvalidKeyName_1414BD800[];

// @decomp va=0x140a6ec00 symbol=GetScriptConfigFloat_140A6EC00 status=cleaned name=GetScriptConfigFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 GetScriptConfigFloat_140A6EC00(VM* vm)
{
    const auto* key = reinterpret_cast<const char*>(reinterpret_cast<u64>(vm->args[1].stringObject) + 0x40);
    f32 value;
    if (key && *key)
        value = ReadConfigFloat_140474A20(g_ConfigData_142346BC8, key, 0.0f);
    else
    {
        LogWarning_1408ddb70(g_InvalidKeyName_1414BD800);
        value = 0.0f;
    }

    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = value;
    return ScriptNumeric::Push(vm, result);
}
