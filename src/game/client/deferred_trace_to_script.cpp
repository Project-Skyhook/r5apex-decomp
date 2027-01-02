#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include "game/client/entity_handle_lookup.h"
#include "game/client/deferred_trace.h"

namespace
{
using namespace DeferredTrace;
using ClientHandles::g_ClientEntList_141F33F58;

struct TraceOwner
{
    byte pad[0x1768];
    u32 requestId;
};

struct VM;
extern "C" int g_TraceType_142394D18;
extern "C" void SQ_NewStruct_141063280(VM*, int);
extern "C" void WriteTraceResult_1408B47C0(VM*, const Trace*);
}

// @decomp va=0x1406093e0 symbol=DeferredTraceToScript status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE int DeferredTraceToScript(const TraceOwner* self, VM* vm)
{
    auto poll = [](u32 id, Trace*& result) -> int {
        Request& req = g_Pool_1647D8C00.requests[id & 0x1fff];
        if (req.state == 2)
        {
            const u32 h = req.result.handle;
            void* ent = nullptr;
            if (h != ~0u)
            {
                const auto& slot = g_ClientEntList_141F33F58[u16(h)];
                if (slot.serial == h >> 16)
                    ent = PointerOps::ThroughCarry(g_ClientEntList_141F33F58)[u16(h)].entity;
            }
            req.result.entity = ent;
            result = &req.result;
            return 1;
        }
        return req.state == 3 ? 2 : 0;
    };

    Trace* result = nullptr;
    if (self->requestId != ~0u && IndexOps::ThroughSimd(poll(self->requestId, result)) == 1)
    {
        SQ_NewStruct_141063280(vm, g_TraceType_142394D18);
        WriteTraceResult_1408B47C0(vm, result);
        return 1;
    }
    return 0;
}
