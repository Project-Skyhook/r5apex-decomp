// Source Engine filesystem: QueueInput implementation.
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
}

// @decomp va=0x14039f470 symbol=QueueInput_14039F470 status=cleaned name=QueueInput subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueInput_14039F470(Input* self, int type, int tick, int data, int data2, int data3)
{
    if (self->overflow)
        return;
    long index = _InterlockedExchangeAdd(&self->tail, 1);
    if (u32(index - self->head) >= 128)
        self->overflow = 1;
    else
    {
        Event& event = self->events[index & 127];
        event.type = type;
        event.tick = tick;
        event.data = data;
        event.data2 = data2;
        event.data3 = data3;
    }
    while (_InterlockedCompareExchange(&self->ready, index + 1, index) != index)
        _mm_pause();
}
