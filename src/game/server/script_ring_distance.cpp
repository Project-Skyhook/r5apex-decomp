#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" float GetCurveFloat_140C42E60(float);
extern "C" byte* g_State_14D4ECEF8;
extern "C" byte* g_Globals_14D4EC368;

// @decomp va=0x140c85b00 size=229 symbol=ScriptDistanceToRing_140C85B00 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptDistanceToRing_140C85B00(VM* vm)
{
    Value result;
    result.tag = 0x05000004;
    Value* args = static_cast<volatile VM*>(vm)->args;
    const float* position = reinterpret_cast<const float*>(&args[1]) + 1;
    const float* center = reinterpret_cast<const float*>(g_State_14D4ECEF8 + 0xb40);
    float dx = position[0] - center[0];
    float dy = position[1] - center[1];
    std::memset(&result.object, 0, sizeof(result.object));
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dx * dx + dy * dy)));
    result.number = GetCurveFloat_140C42E60(*reinterpret_cast<float*>(g_Globals_14D4EC368 + 0x28)) - distance;
    return Push(vm, result);
}
