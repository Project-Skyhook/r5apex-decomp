#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" float NativeQuery_1408AF9E0(float);
extern "C" byte* g_State_168160A78;
extern "C" byte* g_entityData_14171F448;

// @decomp va=0x1408f8f00 size=229 symbol=ScriptDistanceToRing_1408F8F00 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptDistanceToRing_1408F8F00(VM* vm)
{
    Value result;
    result.tag = 0x05000004;
    Value* args = static_cast<volatile VM*>(vm)->args;
    const float* position = reinterpret_cast<const float*>(&args[1]) + 1;
    const float* center = reinterpret_cast<const float*>(g_State_168160A78 + 0xa44);
    float dx = position[0] - center[0];
    float dy = position[1] - center[1];
    std::memset(&result.object, 0, sizeof(result.object));
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dx * dx + dy * dy)));
    result.number = NativeQuery_1408AF9E0(*reinterpret_cast<float*>(g_entityData_14171F448 + 0x28)) - distance;
    return Push(vm, result);
}
