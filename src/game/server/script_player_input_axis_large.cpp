// Server script player right and forward input axis getters.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

static FORCEINLINE float ClampAxis(float value)
{
    float axis = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value), _mm_set_ss(-1.0f)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(axis), _mm_set_ss(1.0f)));
}

// @decomp va=0x140e6c9f0 symbol=SQ_GetInputAxisRight status=cleaned name=SQ_GetInputAxisRight subsys=server_and_world
extern "C" int SQ_GetInputAxisRight(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value result;
    float value = ClampAxis(*reinterpret_cast<float*>(static_cast<u8*>(entity) + 0x60F8));
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = value;
    return Push(vm, result);
}

// @decomp va=0x140e6cac0 symbol=SQ_GetInputAxisForward status=cleaned name=SQ_GetInputAxisForward subsys=server_and_world
extern "C" int SQ_GetInputAxisForward(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value result;
    float value = ClampAxis(*reinterpret_cast<float*>(static_cast<u8*>(entity) + 0x60F4));
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = value;
    return Push(vm, result);
}
