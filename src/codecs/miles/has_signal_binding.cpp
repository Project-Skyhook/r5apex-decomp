#include "tier0/wide_bits.h"
#include "tier0/pointer_bits.h"
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Scheduler;
using PackedValue = __m128;
static_assert(sizeof(PackedValue) == sizeof(Value), "Script value size");

extern "C" bool Miles_HasSignal_141049030(VM*, Scheduler*, const PackedValue*);
extern "C" Scheduler* g_Schedulers_14131FFD0[];
}

// @decomp va=0x14104d1e0 symbol=Miles_HasSignalBinding_14104D1E0 status=cleaned name=Miles_HasSignalBinding subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_HasSignalBinding_14104D1E0(VM* vm)
{
    constexpr u32 StringType = 0x08000010;
    const auto* shared = PointerOps::ThroughSimd(vm->shared);
    s32 schedulerIndex;
    memcpy(&schedulerIndex, shared->reserved, sizeof(schedulerIndex));
    Scheduler* const* schedulers = PointerOps::ThroughCarry(g_Schedulers_14131FFD0);
    const s64 index = schedulerIndex;
    // Keep a local copy of the string slot while the scheduler uses the VM stack.
    PackedValue lanes;
    memcpy(&lanes, PointerOps::ThroughCarry(&vm->args[1]), sizeof(lanes));
    const u32 type = _mm_cvtsi128_si32(_mm_castps_si128(lanes));
    const PackedValue arg = lanes;
    bool found;
    if (type != StringType)
        found = false;
    else
        found = Miles_HasSignal_141049030(PointerOps::ThroughSimd(vm), schedulers[WideOps::ThroughCarry(index)], &arg);
    SQ_PushBool_141061CD0(vm, found);
    return 1;
}
