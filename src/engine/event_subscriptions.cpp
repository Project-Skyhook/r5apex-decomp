#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EventCommand
{
    ptrdiff_t length;
    char payload[0x4000];
};
}

extern "C" EventCommand g_EventQueue_15FA45D00[8];
extern "C" volatile long g_EventWriteIndex_15FA65D40;
extern "C" volatile long g_EventPendingCount_15FA65D48;
extern "C" int g_EventNonce_141716E18;
extern "C" ptrdiff_t WriteEventSubscription_1401F50B0(char*, size_t, int, const char*);
extern "C" ptrdiff_t WriteEventUnsubscription_1401F53A0(char*, size_t, int, const char*);

template<ptrdiff_t (*Write)(char*, size_t, int, const char*)>
static FORCEINLINE bool QueueCommand(const char* event, size_t capacity)
{
    _ReadBarrier();
    if (unsigned(g_EventPendingCount_15FA65D48) < 8)
    {
        unsigned index = _InterlockedExchangeAdd(&g_EventWriteIndex_15FA65D40, 1) & 7;
        auto* slot = &g_EventQueue_15FA45D00[index];
        if (slot)
        {
            int nonce = g_EventNonce_141716E18++;
            slot->length = Write(slot->payload, capacity, nonce, event);
            _InterlockedExchangeAdd(&g_EventPendingCount_15FA65D48, 1);
            return true;
        }
    }
    return false;
}

// @decomp va=0x1401f0520 size=124 status=cleaned symbol=QueueEventSubscription
extern "C" DECOMP_NOINLINE bool QueueEventSubscription(const char* event, size_t capacity)
{
    return QueueCommand<WriteEventSubscription_1401F50B0>(event, capacity);
}

// @decomp va=0x1401f05a0 size=124 status=cleaned symbol=QueueEventUnsubscription
extern "C" DECOMP_NOINLINE bool QueueEventUnsubscription(const char* event, size_t capacity)
{
    return QueueCommand<WriteEventUnsubscription_1401F53A0>(event, capacity);
}
