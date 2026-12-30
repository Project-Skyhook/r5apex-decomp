#include "tier0/platform.h"

namespace
{
struct Listener
{
    struct Methods
    {
        void (*notify)(Listener*, void*);
        void (*update)(Listener*, int, int);
    }* methods;
};

struct Subscription
{
    int enabled;
    Listener* listener;
};

struct Event
{
    byte pad[8];
    short first, second;
    int value;
    union
    {
        Subscription* subscription;
        int* result;
        void* data;
    };
    Listener* listener;
};
}

// @decomp va=0x140595ad0 size=14 symbol=Event_Notify status=cleaned
extern "C" DECOMP_NOINLINE void Event_Notify(Event* event)
{
    event->listener->methods->notify(event->listener, event->data);
}

// @decomp va=0x140595ae0 size=15 symbol=Event_WriteResult status=cleaned
extern "C" DECOMP_NOINLINE void Event_WriteResult(Event* event)
{
    if (event->result)
        *event->result = event->value;
}

// @decomp va=0x140595af0 size=38 symbol=Event_Update status=cleaned
extern "C" DECOMP_NOINLINE void Event_Update(Event* event)
{
    auto* subscription = event->subscription;
    if (subscription && subscription->enabled)
    {
        auto* listener = subscription->listener;
        listener->methods->update(listener, event->first, event->second);
    }
}
