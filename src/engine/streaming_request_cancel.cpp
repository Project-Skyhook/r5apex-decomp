#include "tier0/platform.h"
#include <stddef.h>

namespace
{
struct StreamResource
{
    u8 state;
    u8 flags;
    byte reserved[14];
};

struct StreamData
{
    byte reserved[44];
    u8 request;
    byte padding[11];
};

struct StreamRequest
{
    byte reserved[63];
    u8 state;
};

extern "C" StreamResource g_Resources_1660AD180[];
extern "C" StreamData g_Data_16610D180[];
extern "C" StreamRequest g_Requests_167219200[];
extern "C" byte g_StreamRequestLock_16721D280[];
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" void ChangeStreamState_1401EAF80(u16, int);

struct StreamingHandle { u16 index; };
}

// @decomp va=0x1401eb5a0 symbol=CancelStreamingRequest_1401EB5A0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void CancelStreamingRequest_1401EB5A0(StreamingHandle resource)
{
    u16 handle = resource.index;
    auto* resources = g_Resources_1660AD180;
    if (!(resources[handle].flags & 4))
    {
        auto* data = g_Data_16610D180;
        auto* requests = g_Requests_167219200;
        const size_t offset = size_t(data[handle].request) * sizeof(StreamRequest);
        AcquireSRWLockExclusive(g_StreamRequestLock_16721D280);
        if (*(reinterpret_cast<u8*>(requests) + offset + offsetof(StreamRequest, state)) == 1)
            *(reinterpret_cast<u8*>(requests) + offset + offsetof(StreamRequest, state)) = 3;
        ReleaseSRWLockExclusive(g_StreamRequestLock_16721D280);
    }
    ChangeStreamState_1401EAF80(handle, 3);
}
