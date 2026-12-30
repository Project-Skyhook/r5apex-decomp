#include <intrin.h>
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
struct DatacenterStats
{
    int averageLatency;
    byte reserved[0xb0];
};
extern "C" int g_RecordHead_16069273C;
extern "C" DatacenterStats g_DatacenterStats_16068CD68[];
}

// @decomp va=0x1407ab510 symbol=GetCurrentDatacenterLatency_1407AB510 status=cleaned name=GetCurrentDatacenterLatency subsys=client_entities
extern "C" DECOMP_NOINLINE int GetCurrentDatacenterLatency_1407AB510(VM* vm)
{
    vm = reinterpret_cast<VM*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(vm))));

    int value = g_RecordHead_16069273C;
    if (value != -1)
        value = g_DatacenterStats_16068CD68[value].averageLatency;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = value;
    return Push(vm, result);
}
