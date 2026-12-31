#include "tier0/pointer_bits.h"
#include "vscript/stack_info.h"

namespace ScriptStack
{
static DECOMP_NOINLINE int StackInfos_1410832C0(VM* vm, int level, StackInfos* info, int depth)
{
    return GetStackInfos(vm, level, info, depth);
}

struct DebugContext;

extern "C" void ReportScriptError_140B28A60(DebugContext*, VM*, int, const char*, const char*, const char*);
extern "C" void FinalizeScriptError_140B279C0(DebugContext*);

// @decomp va=0x141053ca0 symbol=SQ_ReportTopError status=cleaned name=SQ_ReportTopError subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQ_ReportTopError(DebugContext* ctx, VM* vm, const char* message)
{
    const char* liveMessage = PointerOps::ThroughCarry(message);
    auto* liveContext = PointerOps::ThroughCarry(ctx);
    const s32 depth = vm->depth;
    const char* fallback = PointerOps::ThroughCarry("unknown");
    if (depth <= 0)
        return;
    StackInfos info;
    if (StackInfos_1410832C0(vm, 0, &info, depth) < 0)
        return;
    const char* source = info.source != nullptr ? info.source : fallback;
    if (liveMessage)
        ReportScriptError_140B28A60(liveContext, vm, info.line, source, "error", liveMessage);
    else
        ReportScriptError_140B28A60(liveContext, vm, info.line, source, "error", fallback);
    FinalizeScriptError_140B279C0(liveContext);
}

} // namespace ScriptStack
