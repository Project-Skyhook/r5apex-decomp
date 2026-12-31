// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/pointer_bits.h"
#include "vscript/script_numeric.h"

namespace
{
struct DatacenterName
{
    char name[64];
    byte reserved[0xb4 - 64];
};

struct ConVar
{
    struct Methods
    {
        void* reserved[14];
        void (*SetValue)(ConVar*, const char*);
    }* methods;
};

extern "C" s32 g_RankedDatacenter_160692740;
extern "C" DatacenterName g_Centers_16068CD04[];
extern "C" ConVar* g_Requested_14173D548;
}

// @decomp va=0x1407ab630 size=118 status=cleaned symbol=SQ_SelectRankedDatacenter_1407AB630 name=SelectRankedDatacenter subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SelectRankedDatacenter_1407AB630(ScriptNumeric::VM* vm)
{
    const auto& arg = vm->args[1];
    const int value = arg.type == 0x5000002 ? arg.integer : static_cast<int>(arg.number);
    const int index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(value));
    g_RankedDatacenter_160692740 = index;
    g_Requested_14173D548->methods->SetValue(g_Requested_14173D548, PointerOps::ThroughCarry(g_Centers_16068CD04 + index)->name);
    auto* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    ScriptNumeric::SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
