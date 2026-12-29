#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetProgressPercent.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

extern "C" int g_Current_16069273C;
extern "C" float GetProgress_1402461E0(int);

// @decomp va=0x1407ab3a0 symbol=GetProgressPercent_1407AB3A0 status=cleaned name=GetProgressPercent subsys=client_entities
extern "C" DECOMP_NOINLINE int GetProgressPercent_1407AB3A0(VM* vm)
{
    int value = g_Current_16069273C == -1 ? 0 : _mm_cvtss_si32(_mm_set_ss(GetProgress_1402461E0(g_Current_16069273C) * 100.0f));
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}
