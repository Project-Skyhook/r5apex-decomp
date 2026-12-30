#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct StatusQueue
{
    byte reserved[0x180038];
    u8* entries[0x8000];
};
extern "C" StatusQueue g_StatusQueue_167F60940;
extern "C" volatile long g_SharedBucketCount_1680E0970;
extern "C" void BaseInit_14061E8E0(u8*);
extern "C" void StatusPost_14089E300(u8*, int, int);
}

// @decomp va=0x1405dd7c0 symbol=QueueStatusUpdate_1405DD7C0 status=cleaned name=QueueStatusUpdate subsys=client_entities
extern "C" DECOMP_NOINLINE void QueueStatusUpdate_1405DD7C0(u8* self)
{
    BaseInit_14061E8E0(self);
    u8* base = self - 0x18;
    self[0x12d4] = 1;
    if (*reinterpret_cast<u16*>(base + 0x8e4) == 0xffffu)
    {
        long idx = _InterlockedExchangeAdd(&g_SharedBucketCount_1680E0970, 1);
        u64 slot;
        _addcarry_u64(0, s64(idx), 0, &slot);
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(&g_StatusQueue_167F60940), 0, &address);
        reinterpret_cast<StatusQueue*>(address)->entries[slot] = base;
        *reinterpret_cast<u16*>(base + 0x8e4) = static_cast<u16>(idx);
    }
    StatusPost_14089E300(base, 0, 0);
}
