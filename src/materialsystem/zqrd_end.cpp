#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct MappedResource
{
    byte* data;
    u32 pitch, depthPitch;
};
struct Context
{
    struct Methods
    {
        void* pad[14];
        int (*Map)(Context*, void*, u32, u32, u32, MappedResource*);
        void (*Unmap)(Context*, void*, u32);
    }* methods;
};
using Callback = void (*)(u32*, u32, void*);
struct Request
{
    Callback callback;
    void* user;
    u32 offset, size;
};
struct Readback
{
    u32 pixels[2][1024];
    Request requests[2][16];
    u32 sizes[2], counts[2], current;
    byte pad[28];
    void* textures[2];
};
struct Setting { byte pad[108]; int enabled; };
struct CommandBuffer { void* reserved; byte* data; u32 writeOffset; };
struct Command
{
    Callback execute;
    u32* data;
    u32 count;
    void* user;
};
extern "C" Setting* g_Disabled_141F036D8;
extern "C" Readback g_Readback_167206650;
extern "C" Context* g_Context_14D3F7F10;
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Play_14026AAC0(CommandBuffer*);
extern "C" u32 g_CommitHead_1635A7310;
extern "C" s64 g_CommitTail_1635A7318;
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

static FORCEINLINE u32 CounterAt(const u32* values, u64 indexBytes)
{
    return *reinterpret_cast<const u32*>(reinterpret_cast<const byte*>(values) + indexBytes);
}

static FORCEINLINE void Queue(Callback callback, u32* data, u32 count, void* user)
{
    auto* buffer = Reserve_1403DE660(Play_14026AAC0, sizeof(Command), alignof(Command) - 1);
    auto* cmd = reinterpret_cast<Command*>(buffer->data + buffer->writeOffset);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = callback;
    cmd->data = data;
    cmd->count = count;
    cmd->user = user;
    u32 head = g_CommitHead_1635A7310 + sizeof(Command);
    u32 tail = u32(g_CommitTail_1635A7318);
    s64 delta = s64(head) - s64(tail);
    g_CommitHead_1635A7310 = head;
    _InterlockedExchangeAdd64(&g_CommitTail_1635A7318, delta);
}
}

// @decomp va=0x140415d70 symbol=EndFrame_140415D70 status=cleaned name=EndFrameReadback subsys=rendering
extern "C" DECOMP_NOINLINE void EndFrame_140415D70()
{
    auto& state = g_Readback_167206650;
    state.current = 1 - state.current;
    if (!g_Disabled_141F036D8->enabled)
    {
        if (state.sizes[state.current])
        {
            MappedResource mapped;
            auto* ctx = g_Context_14D3F7F10;
            if (ctx->methods->Map(ctx, state.textures[state.current], 0, 1, 0, &mapped) >= 0)
            {
                u32 offset = 0;
                byte* source = mapped.data;
                u32 pitch = mapped.pitch;
                u32 rows = state.sizes[state.current] / 32;
                for (u32 row = 0; row < rows; ++row)
                {
                    memcpy(state.pixels[state.current] + offset, source, 32 * sizeof(u32));
                    source += pitch;
                    offset += 32;
                }
                u32 remaining = state.sizes[state.current] - offset;
                if (remaining)
                    MoveBytes_14119E100(state.pixels[state.current] + offset, source, remaining * sizeof(u32));
                ctx = g_Context_14D3F7F10;
                ctx->methods->Unmap(ctx, state.textures[state.current], 0);
            }
        }

        u64 indexBytes = u64(state.current) * sizeof(u32);
        for (u32 i = 0; i < CounterAt(state.counts, indexBytes); ++i)
        {
            Request& item = state.requests[state.current][i];
            u64 address = reinterpret_cast<u64>(state.pixels[state.current]) + sizeof(u32) * item.offset;
            u32* data = reinterpret_cast<u32*>(address);
            if (item.offset == ~0u)
            {
                // Missing results are delivered as zeroes after the valid readback data.
                data = state.pixels[state.current] + CounterAt(state.sizes, indexBytes);
                memset(data, 0, item.size * sizeof(u32));
            }
            Queue(item.callback, data, item.size, item.user);
            indexBytes = u64(state.current) * sizeof(u32);
        }
    }
    state.counts[state.current] = 0;
    state.sizes[state.current] = 0;
}
