// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0
// @decomp-flags /EHsc /GS /sdl
#include <chrono>
#include "tier0/platform.h"

namespace OriginEventsW5J
{
struct IRefObj;
struct EventMgr
{
    u64 RegisterEvent(IRefObj* event, u64 key);
};
}

struct OriginLSXEvent
{
    u8 pad00[0xd8];
    u64 eventId;
    u8 padE0[0xa8];
    std::chrono::system_clock::time_point deadline;
    OriginEventsW5J::EventMgr* manager;
};

// @decomp va=0x1410af290 symbol=LSXEvent_vfunc_11 status=cleaned name=LSXEvent::vfunc_11 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void LSXEvent_vfunc_11(OriginLSXEvent* self, u32 timeoutMs)
{
    using Clock = std::chrono::system_clock;
    Clock::time_point end;
    if (timeoutMs == 0xffffffffu)
        end = Clock::time_point::max();
    else
        end = Clock::now() + std::chrono::milliseconds(timeoutMs);

    self->deadline = end;
    self->eventId = self->manager->RegisterEvent(reinterpret_cast<OriginEventsW5J::IRefObj*>(self), 0);
}
