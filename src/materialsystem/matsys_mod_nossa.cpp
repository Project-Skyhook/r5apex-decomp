// @decomp-flags /d2SSAOptimizer-
// CMatQueuedRenderContext rectangle command enqueuers
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace QueuedRectangles
{
struct Context
{
    u8 reserved[0x100];
    void* immediate;
};

struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};

using Playback = void (*)(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32 bytes, u32 alignmentMask);
extern "C" void Commit_1403DF1B0(u32 bytes);

template<class Command>
static FORCEINLINE Command* Reserve(Playback playback)
{
    u32 size;
    _addcarry_u32(0, sizeof(Command), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660(playback, size, size - (sizeof(Command) - alignof(Command) + 1));
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}

// Clear all bytes in a command slot, including padding.
static FORCEINLINE void ClearSlot(void* command, size_t offset)
{
    std::memset(static_cast<u8*>(command) + offset, 0, sizeof(u64));
}

struct Data { u64 words[3]; };
struct Rect { int x, y, w, h; };
struct Method { void (*call)(); int offset; };
struct PackedCommand
{
    Method method;
    Context* context;
    Data data;
    Rect* rect;
};
struct ExtendedCommand : PackedCommand
{
    int index;
    u8 enabled;
};
extern "C" Rect* AllocateRect_1403DE730(u32, u32);

static FORCEINLINE Rect* CopyRect(const Rect* rect)
{
    Rect* copy = nullptr;
    if (rect)
    {
        u32 zero;
        _addcarry_u32(0, 0, 0, &zero);
        copy = AllocateRect_1403DE730(zero + sizeof(Rect), zero + alignof(Rect));
        copy->x = rect->x;
        copy->y = rect->y;
        copy->w = rect->w;
        copy->h = rect->h;
    }
    return copy;
}
}

using namespace QueuedRectangles;


static FORCEINLINE void QueueExtended(void (*dispatch)(), Playback play, Context* self, const Data* input, const Rect* rect, int index, u8 enabled)
{
    alignas(16) Data data = *input;
    Method method;
    method.call = dispatch;
    method.offset = 0;
    Rect* copy = CopyRect(rect);
    auto* cmd = Reserve<ExtendedCommand>(play);
    ClearSlot(cmd, sizeof(PackedCommand));
    cmd->method = method;
    cmd->context = self;
    cmd->data = data;
    cmd->rect = copy;
    cmd->index = index;
    cmd->enabled = enabled;
    Commit_1403DF1B0(sizeof(ExtendedCommand));
}

extern "C" void Dispatch_1403CDE30();
extern "C" void Play_1403D01B0(CommandBuffer*);

// @decomp va=0x1403ce620 symbol=MatQueueRect_96 status=cleaned name=CMatQueuedRenderContext::QueueRect subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_96(Context* self, const Data* input, const Rect* rect)
{
    QueueExtended(Dispatch_1403CDE30, Play_1403D01B0, self, input, rect, -1, 0);
}
