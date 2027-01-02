#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Event
{
    int type;
    int tick;
    int data, data2, data3;
};

struct Input
{
    byte pad[0x1a];
    byte active;
    byte pad1b[5];
    u32 state[2][36];
    byte lock[0x30];
    byte analogLock[0x30];
    Event analog[12];
    u32 serial[12];
    Event events[128];
    volatile long head;
    volatile long ready;
    volatile long tail;
    volatile long overflow;
};
extern "C" void (*Enter_1412969C0)(void*);
extern "C" void (*Leave_1412969B0)(void*);

struct AnalogGuard
{
    Input* input;
    FORCEINLINE explicit AnalogGuard(Input* self) : input(PointerOps::ThroughSimd(self))
    {
        Enter_1412969C0(self->analogLock);
    }
    FORCEINLINE ~AnalogGuard() { Leave_1412969B0(input->analogLock); }
};
}

// @decomp va=0x14039f520 symbol=QueueAnalog_14039F520 status=cleaned name=sub_14039f520 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueAnalog_14039F520(Input* self, int slot, int type, int tick, int data, int data2, int data3)
{
    AnalogGuard guard(self);
    int& time = self->analog[slot].tick;

    if (static_cast<s32>(static_cast<u32>(tick) - static_cast<u32>(time)) >= 0)
    {
        self->serial[slot] = _InterlockedExchangeAdd(&self->head, 0);
        time = tick;
        Event& event = self->analog[slot];
        event.type = type;
        event.data = data;
        event.data2 = data2;
        event.data3 = data3;
    }
}
