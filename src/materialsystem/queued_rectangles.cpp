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


static FORCEINLINE void QueueBase(void (*dispatch)(), Playback play, Context* self, const Data* input, const Rect* rect)
{
    alignas(16) Data data = *input;
    Method method;
    method.call = dispatch;
    method.offset = 0;
    Rect* copy = CopyRect(rect);
    auto* cmd = Reserve<PackedCommand>(play);
    cmd->method = method;
    cmd->context = self;
    cmd->data = data;
    cmd->rect = copy;
    Commit_1403DF1B0(sizeof(PackedCommand));
}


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

extern "C" void Dispatch_1403CDE00();
extern "C" void Play_1403D0160(CommandBuffer*);

// @decomp va=0x1403ce560 symbol=MatQueueRect_95 status=cleaned name=CMatQueuedRenderContext::vfunc_95 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_95(Context* self, const Data* input, const Rect* rect)
{
    QueueBase(Dispatch_1403CDE00, Play_1403D0160, self, input, rect);
}

extern "C" void Dispatch_1403CDE30();
extern "C" void Play_1403D01B0(CommandBuffer*);

// @decomp va=0x1403ce6f0 symbol=MatQueueRect_97 status=cleaned name=CMatQueuedRenderContext::vfunc_97 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_97(Context* self, const Data* input, const Rect* rect, int index, u8 enabled)
{
    QueueExtended(Dispatch_1403CDE30, Play_1403D01B0, self, input, rect, index, enabled);
}

extern "C" void Dispatch_1403CDE70();

// @decomp va=0x1403ce7d0 symbol=MatQueueRect_98 status=cleaned name=CMatQueuedRenderContext::vfunc_98 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_98(Context* self, const Data* input, const Rect* rect)
{
    QueueBase(Dispatch_1403CDE70, Play_1403D0160, self, input, rect);
}

extern "C" void Dispatch_1403CDEA0();

// @decomp va=0x1403ce890 symbol=MatQueueRect_99 status=cleaned name=CMatQueuedRenderContext::vfunc_99 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_99(Context* self, const Data* input, const Rect* rect)
{
    QueueBase(Dispatch_1403CDEA0, Play_1403D0160, self, input, rect);
}

extern "C" void Dispatch_1403CDED0();

// @decomp va=0x1403cea30 symbol=MatQueueRect_101 status=cleaned name=CMatQueuedRenderContext::vfunc_101 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_101(Context* self, const Data* input, const Rect* rect, int index, u8 enabled)
{
    QueueExtended(Dispatch_1403CDED0, Play_1403D01B0, self, input, rect, index, enabled);
}

extern "C" void Dispatch_1403CDF10();

// @decomp va=0x1403ceb10 symbol=MatQueueRect_102 status=cleaned name=CMatQueuedRenderContext::vfunc_102 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_102(Context* self, const Data* input, const Rect* rect)
{
    QueueBase(Dispatch_1403CDF10, Play_1403D0160, self, input, rect);
}

extern "C" void Dispatch_1403CDF40();

// @decomp va=0x1403cebd0 symbol=MatQueueRect_103 status=cleaned name=CMatQueuedRenderContext::vfunc_103 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_103(Context* self, const Data* input, const Rect* rect)
{
    QueueBase(Dispatch_1403CDF40, Play_1403D0160, self, input, rect);
}

struct Vec3 { float xyz[3]; };
extern "C" void Play_1403D0050(CommandBuffer*);
extern "C" void Dispatch_1403CDD70();

// @decomp va=0x1403ce270 symbol=MatQueueRect_92 status=cleaned name=CMatQueuedRenderContext::vfunc_92 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_92(Context* self, void* target, int slot, const Vec3* value, const Rect* rect)
{
    struct Command
    {
        Method method;
        Context* context;
        void* target;
        int slot;
        Vec3 value;
        Rect* rect;
    };

    Method method;
    method.call = Dispatch_1403CDD70;
    method.offset = 0;
    Vec3 data = *value;
    Rect* copy = CopyRect(rect);
    auto* cmd = Reserve<Command>(Play_1403D0050);
    cmd->method = method;
    cmd->context = self;
    cmd->target = target;
    cmd->slot = slot;
    cmd->value = data;
    cmd->rect = copy;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Dispatch_1403CDED0();
extern "C" void Play_1403D01B0(CommandBuffer*);

// @decomp va=0x1403ce950 symbol=MatQueueRect_100 status=cleaned name=CMatQueuedRenderContext::vfunc_100 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_100(Context* self, const Data* input, const Rect* rect)
{
    Method method;
    method.call = Dispatch_1403CDED0;
    method.offset = 0;
    alignas(16) Data data = *input;
    Rect* copy;
    if (!rect)
        copy = nullptr;
    else
    {
        u32 alignment;
        _addcarry_u32(0, alignof(Rect), 0, &alignment);
        copy = AllocateRect_1403DE730(alignment + sizeof(Rect) - alignof(Rect), alignment);
        copy->x = rect->x;
        copy->y = rect->y;
        copy->w = rect->w;
        copy->h = rect->h;
    }
    struct Indexed : PackedCommand { int index, enabled; };
    auto* cmd = Reserve<Indexed>(Play_1403D01B0);
    cmd->method = method;
    cmd->context = self;
    cmd->data = data;
    cmd->rect = copy;
    cmd->index = -1;
    cmd->enabled = 0;
    Commit_1403DF1B0(sizeof(Indexed));
}

extern "C" void Play_1403D0260(CommandBuffer*);
extern "C" void Dispatch_1403CDFA0();

// @decomp va=0x1403ced80 symbol=MatQueueRect_105 status=cleaned name=CMatQueuedRenderContext::vfunc_105 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_105(Context* self, int x, int y, int z, u8 enabled, const Rect* rect)
{
    struct Command
    {
        Method method;
        Context* context;
        int x, y, z;
        u8 enabled;
        Rect* rect;
    };

    Method method;
    method.call = Dispatch_1403CDFA0;
    method.offset = 0;
    Rect* copy = CopyRect(rect);
    auto* cmd = Reserve<Command>(Play_1403D0260);
    ClearSlot(cmd, offsetof(Command, x));
    ClearSlot(cmd, offsetof(Command, z));
    cmd->method = method;
    cmd->context = self;
    cmd->x = x;
    cmd->y = y;
    cmd->z = z;
    cmd->enabled = enabled;
    cmd->rect = copy;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Play_1403D0110(CommandBuffer*);
extern "C" void Dispatch_1403CDDE0();

// @decomp va=0x1403ce4c0 symbol=MatQueueRect_94 status=cleaned name=CMatQueuedRenderContext::vfunc_94 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_94(Context* self, void* target, int slot, const Vec3* value)
{
    struct Command
    {
        Method method;
        Context* context;
        void* target;
        int slot;
        Vec3 value;
    };

    Method method;
    method.call = Dispatch_1403CDDE0;
    method.offset = 0;
    Vec3 data = *value;
    auto* cmd = Reserve<Command>(Play_1403D0110);
    cmd->method = method;
    cmd->context = self;
    cmd->target = target;
    cmd->slot = slot;
    cmd->value = data;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Dispatch_1403CDF70();
extern "C" void Play_1403D0210(CommandBuffer*);

// @decomp va=0x1403cec90 symbol=MatQueueRect_104 status=cleaned name=CMatQueuedRenderContext::vfunc_104 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueRect_104(Context* self, void* source, int slot, void* target,
    int width, int height, const Rect* rect, int index)
{
    struct Parameters
    {
        int index, slot;
        void* source;
        void* target;
        int width, height;
        Rect* rect;
    };
    struct Command
    {
        Method method;
        Context* context;
        Parameters params;
    };
    Parameters params;
    params.index = index;
    params.source = source;
    params.slot = slot;
    params.target = target;
    params.width = width;
    params.height = height;
    if (!rect)
        params.rect = nullptr;
    else
    {
        u32 alignment;
        _addcarry_u32(0, alignof(Rect), 0, &alignment);
        Rect* copy = AllocateRect_1403DE730(alignment + sizeof(Rect) - alignof(Rect), alignment);
        params.rect = copy;
        copy->x = rect->x;
        copy->y = rect->y;
        copy->w = rect->w;
        copy->h = rect->h;
    }
    Method method;
    method.call = Dispatch_1403CDF70;
    method.offset = 0;
    auto* cmd = Reserve<Command>(Play_1403D0210);
    cmd->method = method;
    cmd->context = self;
    cmd->params = params;
    Commit_1403DF1B0(sizeof(Command));
}
