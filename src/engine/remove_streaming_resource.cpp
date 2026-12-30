#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct StreamResource
{
    u8 state;
    u8 flags;
    u16 reserved;
    u16 request;
    u8 group;
    byte padding[9];
};

struct StreamData
{
    byte reserved[8];
    u32 bytes;
    byte padding[44];
};

struct StreamGroup
{
    u16 resource;
    byte reserved[6];
};

struct StreamingState
{
    u64 reserved;
    u64 bytes;
    byte padding[0x30];
    StreamResource resources[0x6000];
    StreamData data[0x6000];
    byte reservedData[0x210080 - 0x60040 - sizeof(StreamData) * 0x6000];
    u16 requests[0x6000];
    size_t requestCount;
    StreamGroup groups[256];
};

extern "C" StreamingState g_StreamingState_1660AD140;
extern "C" void ChangeStreamState_1401EAF80(u16, int);
}

// @decomp va=0x1401eb2f0 symbol=RemoveStreamingResource_1401EB2F0 status=cleaned name=RemoveStreamingResource subsys=engine_core
extern "C" DECOMP_NOINLINE void RemoveStreamingResource_1401EB2F0(u16 handle)
{
    auto& state = g_StreamingState_1660AD140;
    state.bytes -= state.data[_mm_cvtsi128_si64(_mm_cvtsi64_si128(handle))].bytes;
    const auto index = state.resources[handle].request;
    if (index < state.requestCount && state.requests[index] == handle)
        state.requests[index] = 0;
    const u8 group = state.resources[handle].group;
    if (group != 0x80)
    {
        const auto resource = state.groups[group].resource;
        if (resource)
            state.resources[resource].group = 0x80;
    }
    ChangeStreamState_1401EAF80(handle, 0);
}
