#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include "game/client/entity_handle_lookup.h"
#include "vscript/script_diagnostics.h"
#include "deferred_trace.h"
// Client script binding: checks whether a deferred trace request has completed.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
using namespace DeferredTrace;
using ClientHandles::g_ClientEntList_141F33F58;

struct Context
{
    byte pad[0x58];
    u64 tag;
    u32 id;
};

extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseError(VM*, const char*, ...);

static FORCEINLINE bool GetContext(VM* vm, Context*& out)
{
    Value* arg = vm->args + 1;
    if (arg->type != 0x0a000080)
    {
        Value type;
        type.tag = 0x01000001;
        type.object = nullptr;
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQVM_RaiseError(vm, "wrong argument type, expected '%s' got '%.50s'", "userdata", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = reinterpret_cast<Context*>(arg->object);
    return out->tag == 0xfff7fff700000008ull;
}

static FORCEINLINE int PollNoLock(u32 id)
{
    u64 idx = _mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(id & 0x1fff)));
    Request& req = g_Pool_1647D8C00.requests[idx];
    if (req.state == 2)
    {
        const u32 h = req.result.handle;
        const u16 keyIndex = u16(h);
        const u32 serial = IndexOps::ThroughSimd(h) >> 16;
        void* ent;
        if (h != ~0u && g_ClientEntList_141F33F58[keyIndex].serial == serial)
            ent = PointerOps::ThroughCarry(g_ClientEntList_141F33F58)[keyIndex].entity;
        else
            ent = nullptr;
        req.result.entity = ent;
        return 1;
    }
    return req.state == 3 ? 2 : 0;
}
}

// @decomp va=0x1408b7e20 symbol=Global_VMCall_1408B7E20 status=cleaned name=IsDeferredTraceFinished subsys=client_entities
extern "C" DECOMP_NOINLINE int Global_VMCall_1408B7E20(VM* vm)
{
    Value* arg = vm->args + 1;
    if (arg->type == 0x01000001)
    {
        Value result;
        result.object = nullptr;
        result.tag = 0x01000008;
        result.integer = 0;
        vm = PointerOps::ThroughSimd(vm);
        PushValue(vm, result);
        return 1;
    }

    Context* ctx;
    if (!GetContext(vm, ctx))
    {
        DevWarning_8ddb70("IsDeferredTraceFinished: Argument wasn't a deferred trace context or null.\n");
        return -1;
    }

    int status;
    if (ctx->id == ~0u || (status = IndexOps::ThroughSimd(PollNoLock(ctx->id))) == 2)
    {
        DevWarning_8ddb70("IsDeferredTraceFinished: Deferred trace was cancelled.\n");
        return -1;
    }

    SQ_PushBool_141061CD0(vm, status == 1);
    return 1;
}
