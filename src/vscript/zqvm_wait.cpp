// Origin SDK: waits on an LSXEvent synchronization primitive with a timeout.
// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0
// @decomp-flags /EHsc /GS /sdl
#include "tier0/platform.h"
#include <chrono>
#include <mutex>
#include <condition_variable>

namespace OriginEvent
{
    using Clock = std::chrono::system_clock;
    struct Event
    {
        virtual void slot0();
        virtual void slot1();
        virtual void slot2();
        virtual void slot3();
        virtual void slot4();
        virtual bool complete();

        byte prefix[0xd8];
        int status;
        std::mutex mutex;
        std::condition_variable signal;
        byte pad[8];
        Clock::time_point deadline;
        bool wait(u32 timeout);
    };
    static_assert(offsetof(Event, mutex) == 0xe8, "mutex offset");
    static_assert(offsetof(Event, deadline) == 0x188, "deadline offset");

    // @decomp va=0x1410b0e30 symbol=?wait@Event@OriginEvent@@QEAA_NI@Z status=cleaned name=LSXEvent::Wait subsys=squirrel_vm
    bool Event::wait(u32 timeout)
    {
        deadline = timeout == 0xffffffffu ? Clock::time_point::max() : Clock::now() + std::chrono::milliseconds(timeout);
        std::unique_lock<std::mutex> lock(mutex);
        if (!signal.wait_for(lock, deadline - Clock::now(), [this]() { return complete(); }))
            status = 0xa1080001;
        return status == 0;
    }
}
