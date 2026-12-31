// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "networksystem/datacenter_directory.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "vscript/script_numeric.h"

namespace
{
struct ConVar
{
    struct Methods
    {
        void* reserved[14];
        void (*SetValue)(ConVar*, const char*);
    }* methods;
};

extern "C" ConVar* g_Requested_14173D548;
}

// @decomp va=0x1407ab630 size=118 status=cleaned symbol=SQ_SelectRankedDatacenter_1407AB630 name=SelectRankedDatacenter subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_SelectRankedDatacenter_1407AB630(ScriptNumeric::VM* vm)
{
    const auto& arg = vm->args[1];
    const int value = arg.type == 0x5000002 ? arg.integer : static_cast<int>(arg.number);
    const int index = IndexOps::ThroughSimd(value);
    auto& dir = Datacenters::g_Centers_16068CCC0;
    dir.preferred = index;
    g_Requested_14173D548->methods->SetValue(g_Requested_14173D548, PointerOps::ThroughCarry(dir.entries[index].name));
    auto* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    ScriptNumeric::SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x140789580 symbol=RequestDataCenter_140789580 status=cleaned name=RequestDataCenter subsys=client_entities
extern "C" DECOMP_NOINLINE void RequestDataCenter_140789580(int index)
{
    Datacenters::Directory& dir = Datacenters::g_Centers_16068CCC0;
    dir.preferred = index;
    g_Requested_14173D548->methods->SetValue(g_Requested_14173D548, PointerOps::ThroughCarry(dir.entries[index].name));
}
