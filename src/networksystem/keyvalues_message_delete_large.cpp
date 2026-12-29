// Source Engine networksystem: KeyValuesMessage_Delete implementation.
#include "tier0/platform.h"

namespace NetworkKeyValues
{
struct Message
{
    void* vtable;
    byte pad[24];
    void* data;
    u64 reserved;
};

struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" void* g_KeyValuesVTable_1413445E0[];
extern "C" void* g_MessageVTable_141329E00[];
extern "C" Allocator g_KeyValuesAllocator_141F105C0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void ReleaseSized_1401B3280(void*, size_t);
extern "C" void Destroy_140473210(void*);
}
using namespace NetworkKeyValues;

// @decomp va=0x1402d1340 symbol=KeyValuesMessage_Delete_1402D1340 status=cleaned name=KeyValuesMessage_Delete subsys=network
extern "C" DECOMP_NOINLINE Message* KeyValuesMessage_Delete_1402D1340(Message* message, unsigned flags)
{
    message->vtable = g_KeyValuesVTable_1413445E0;
    void* data = message->data;
    if (data)
    {
        Destroy_140473210(data);
        g_KeyValuesAllocator_141F105C0.vtable[2](&g_KeyValuesAllocator_141F105C0, data);
    }
    message->vtable = g_MessageVTable_141329E00;
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = GetAllocator_140462930();
            g_Allocator_14D40B538->vtable[5](g_Allocator_14D40B538, message);
        }
        else
            ReleaseSized_1401B3280(message, sizeof(Message));
    }
    return message;
}
