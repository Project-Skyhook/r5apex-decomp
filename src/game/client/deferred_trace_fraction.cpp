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

}

// @decomp va=0x1406094b0 symbol=DeferredTraceFraction_1406094B0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE float DeferredTraceFraction_1406094B0(const TraceOwner* self)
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
            result = PointerOps::ThroughCarry(&req.result);
            return 1;
        }
        return req.state == 3 ? 2 : 0;
    };

    Trace* result = nullptr;
    if (self->requestId != ~0u && IndexOps::ThroughSimd(poll(self->requestId, result)) == 1)
        return result->fraction;
    return 0.0f;
}
