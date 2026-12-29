// Server script bindings querying elapsed time and evaluating entity ranges.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" u8* g_globals_14D4EC368;
extern "C" float Evaluate_140B5A160(float, float, float);

// @decomp va=0x140d14d20 symbol=SQ_GetElapsedTime_140D14D20 status=cleaned name=SQ_GetElapsedTime_140D14D20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetElapsedTime_140D14D20(VM* vm)
{
    return GetFloat(vm, [](void* receiver)
    {
        u8* entity = static_cast<u8*>(receiver);
        return *reinterpret_cast<float*>(g_globals_14D4EC368 + 0x10) - *reinterpret_cast<float*>(entity + 0xb8);
    });
}

// @decomp va=0x140d16430 symbol=SQ_EvaluateEntityRange_140D16430 status=cleaned name=SQ_EvaluateEntityRange_140D16430 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_EvaluateEntityRange_140D16430(VM* vm)
{
    return GetFloat(vm, [](void* receiver)
    {
        u8* entity = static_cast<u8*>(receiver);
        const float* values = reinterpret_cast<float*>(entity + 0x204);
        return Evaluate_140B5A160(values[0], values[2], values[4]);
    });
}

// @decomp va=0x140d164f0 symbol=SQ_EvaluateEntityRange_140D164F0 status=cleaned name=SQ_EvaluateEntityRange_140D164F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_EvaluateEntityRange_140D164F0(VM* vm)
{
    return GetFloat(vm, [](void* receiver)
    {
        u8* entity = static_cast<u8*>(receiver);
        const float* values = reinterpret_cast<float*>(entity + 0x200);
        return Evaluate_140B5A160(values[0], values[2], values[4]);
    });
}

// @decomp va=0x140e6e270 symbol=SQ_GetElapsedTime_140E6E270 status=cleaned name=SQ_GetElapsedTime_140E6E270 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetElapsedTime_140E6E270(VM* vm)
{
    return GetFloat(vm, [](void* receiver)
    {
        u8* entity = static_cast<u8*>(receiver);
        return *reinterpret_cast<float*>(g_globals_14D4EC368 + 0x10) - *reinterpret_cast<float*>(entity + 0x6c2c);
    });
}
