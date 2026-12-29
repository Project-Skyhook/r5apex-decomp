// Source Engine networksystem: UserMessageBegin implementation.
#include "tier0/platform.h"
#include <string.h>

struct Filter
{
    bool (**vtable)(Filter*);
};

struct BitWriter
{
    byte pad[16];
    int position;
    bool overflow;
    byte reserved[11];
    byte debugName[16];
};

struct UserMessage
{
    void* vtable;
    int flags;
    byte reserved[20];
    int type;
    byte pad[0x44];
    BitWriter writer;
};

struct MessageState
{
    Filter* filter;
    bool reliable;
    UserMessage* current;
    int count;
    bool active;
    int index;
    void* data;
    UserMessage message;
};

extern "C" MessageState g_State_141843660;
extern "C" void Warning_140295820(const char*, ...);

extern "C" void SetName_14047FA30(void*, const char*, size_t);

// @decomp va=0x140314660 symbol=UserMessageBegin_140314660 status=cleaned name=UserMessageBegin subsys=network
extern "C" DECOMP_NOINLINE BitWriter* UserMessageBegin_140314660(void*, Filter* filter, int type, const char* name, int flags)
{
    auto& state = g_State_141843660;
    if (state.active)
    {
        Warning_140295820("UserMessageBegin:  New message started before matching call to EndMessage.\n ");
        return nullptr;
    }

    state.reliable = false;
    state.index = -1;
    state.filter = filter;
    state.count = 0;
    state.active = false;
    state.data = nullptr;
    state.current = nullptr;
    state.reliable = filter->vtable[1](filter);
    state.active = true;
    state.current = &state.message;
    state.message.flags = flags;
    state.message.type = type;
    BitWriter& writer = state.message.writer;
    SetName_14047FA30(writer.debugName, name, name ? strlen(name) + 1 : 0);
    writer.position = 0;
    writer.overflow = false;
    return &writer;
}
