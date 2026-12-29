// CMatQueuedRenderContext byte-argument command queue enqueuers
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace QueuedByteCommands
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
}

using namespace QueuedByteCommands;

extern "C" void Play_1403CB500(CommandBuffer*);

static FORCEINLINE void QueueByte(Context* self, u8 value, void (*dispatch)(void*, u8))
{
    struct Command
    {
        decltype(dispatch) execute;
        void* object;
        u8 arg;
    };
    void* target = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB500);
    ClearSlot(cmd, offsetof(Command, arg));
    cmd->execute = dispatch;
    cmd->object = target;
    cmd->arg = value;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Dispatch_1403CC4B8(void*, u8);

// @decomp va=0x1403b72a0 symbol=MatQueueByte_14 status=cleaned name=CMatQueuedRenderContext::vfunc_14 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueByte_14(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403CC4B8);
}

extern "C" void Dispatch_1403CC270(void*, u8);

// @decomp va=0x1403b7300 symbol=MatQueueByte_15 status=cleaned name=CMatQueuedRenderContext::vfunc_15 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueByte_15(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403CC270);
}

extern "C" void Dispatch_1403CC544(void*, u8);

// @decomp va=0x1403b7670 symbol=MatQueueByte_24 status=cleaned name=CMatQueuedRenderContext::vfunc_24 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueByte_24(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403CC544);
}

extern "C" void Dispatch_1403CC4FC(void*, u8);

// @decomp va=0x1403b7970 symbol=MatQueueByte_113 status=cleaned name=CMatQueuedRenderContext::vfunc_113 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueByte_113(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403CC4FC);
}

extern "C" void Dispatch_1403CC5F4(void*, u8);

// @decomp va=0x1403b8d60 symbol=MatQueueByte_129 status=cleaned name=CMatQueuedRenderContext::vfunc_129 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueByte_129(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403CC5F4);
}

extern "C" void Dispatch_1403CC3C4(void*, u8);

// @decomp va=0x1403b9490 symbol=MatQueueByte_128 status=cleaned name=CMatQueuedRenderContext::vfunc_128 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueByte_128(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403CC3C4);
}

extern "C" void Dispatch_1403CC2CC(void*, u8);

// @decomp va=0x1403b9a60 symbol=MatQueueByte_178 status=cleaned name=CMatQueuedRenderContext::vfunc_178 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueByte_178(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403CC2CC);
}

extern "C" void Dispatch_1403D0658(void*, u8);

// @decomp va=0x1403cd380 symbol=MatQueueByte_69 status=cleaned name=CMatQueuedRenderContext::vfunc_69 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueByte_69(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403D0658);
}

extern "C" void Dispatch_1403D0538(void*, u8);

// @decomp va=0x1403cd3e0 symbol=MatQueueByte_71 status=cleaned name=CMatQueuedRenderContext::vfunc_71 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueByte_71(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403D0538);
}

extern "C" void Dispatch_1403D05E0(void*, u8);

// @decomp va=0x1403cd440 symbol=MatQueueByte_72 status=cleaned name=CMatQueuedRenderContext::vfunc_72 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueByte_72(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403D05E0);
}

extern "C" void Dispatch_1403D0550(void*, u8);

// @decomp va=0x1403cd4a0 symbol=MatQueueByte_75 status=cleaned name=CMatQueuedRenderContext::vfunc_75 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueByte_75(Context* self, u8 value)
{
    QueueByte(self, value, Dispatch_1403D0550);
}

extern "C" void Play_1403CB950(CommandBuffer*);
extern "C" void Dispatch_1403CC350(void*, int slot, u8 enabled);
extern "C" u8 Target_14187AA40[];

// @decomp va=0x1403b99f0 symbol=MatQueueState_177 status=cleaned name=CMatQueuedRenderContext::vfunc_177 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueState_177(Context* self, int slot, u8 enabled)
{
    struct Command
    {
        decltype(&Dispatch_1403CC350) execute;
        void* object;
        int slot;
        u8 enabled;
    };
    auto* cmd = Reserve<Command>(Play_1403CB950);
    ClearSlot(cmd, offsetof(Command, slot));
    cmd->execute = Dispatch_1403CC350;
    cmd->object = Target_14187AA40;
    cmd->slot = slot;
    cmd->enabled = enabled;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Dispatch_1403CC3E4(void*, int slot, u8 enabled);

// @decomp va=0x1403b9bc0 symbol=MatQueueState_161 status=cleaned name=CMatQueuedRenderContext::vfunc_161 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueState_161(Context* self, int slot, u8 enabled)
{
    struct Command
    {
        decltype(&Dispatch_1403CC3E4) execute;
        void* object;
        int slot;
        u8 enabled;
    };
    void* target = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB950);
    ClearSlot(cmd, offsetof(Command, slot));
    cmd->execute = Dispatch_1403CC3E4;
    cmd->object = target;
    cmd->slot = slot;
    cmd->enabled = enabled;
    Commit_1403DF1B0(sizeof(Command));
}

struct Block { u32 values[8]; };
extern "C" void Play_1403CB7B0(CommandBuffer*);
extern "C" void Dispatch_1403CC2FC(void*, const Block* value);

// @decomp va=0x1403b8f60 symbol=MatQueueState_149 status=cleaned name=CMatQueuedRenderContext::vfunc_149 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueState_149(Context* self, const Block* value)
{
    struct Command
    {
        decltype(&Dispatch_1403CC2FC) execute;
        void* object;
        Block data;
    };
    alignas(16) Block copy = *value;
    void* target = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB7B0);
    cmd->execute = Dispatch_1403CC2FC;
    cmd->object = target;
    cmd->data = copy;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Dispatch_1403B2080(void*, u8 value);

// @decomp va=0x1403b9220 symbol=MatQueueState_123 status=cleaned name=CMatQueuedRenderContext::vfunc_123 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueState_123(Context* self, u8 value)
{
    struct Command
    {
        decltype(&Dispatch_1403B2080) execute;
        void* object;
        u8 arg;
    };
    self->reserved[0xf8] = (self->reserved[0xf8] & ~4) | (value << 2);
    void* target = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB500);
    ClearSlot(cmd, offsetof(Command, arg));
    cmd->execute = Dispatch_1403B2080;
    cmd->object = target;
    cmd->arg = value;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Play_1403CB740(CommandBuffer*);
extern "C" void Dispatch_1403CC4D8(void*, u8 a, u8 b);

// @decomp va=0x1403b8960 symbol=MatQueueState_111 status=cleaned name=CMatQueuedRenderContext::vfunc_111 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueState_111(Context* self, u8 a, u8 b)
{
    struct Command
    {
        decltype(&Dispatch_1403CC4D8) execute;
        void* object;
        u8 a, b;
    };
    void* target = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB740);
    ClearSlot(cmd, offsetof(Command, a));
    cmd->execute = Dispatch_1403CC4D8;
    cmd->object = target;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

struct Color { float rgba[4]; };
extern "C" Color* Allocate_1403DE730(u32, u32);
extern "C" void Play_1401E9C20(CommandBuffer*);
extern "C" void Dispatch_1403CC55C(void*, const Color* color);

// @decomp va=0x1403b8fd0 symbol=MatQueueState_150 status=cleaned name=CMatQueuedRenderContext::vfunc_150 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueueState_150(Context* self, const Color* color)
{
    struct Command
    {
        decltype(&Dispatch_1403CC55C) execute;
        void* object;
        Color* color;
    };
    Color* copy;
    if (color)
    {
        u32 alignment;
        _addcarry_u32(0, alignof(Color), 0, &alignment);
        copy = Allocate_1403DE730(alignment + sizeof(Color) - alignof(Color), alignment);
        *copy = *color;
    }
    else
        copy = nullptr;
    void* target = self->immediate;
    auto* cmd = Reserve<Command>(Play_1401E9C20);
    cmd->execute = Dispatch_1403CC55C;
    cmd->object = target;
    cmd->color = copy;
    Commit_1403DF1B0(sizeof(Command));
}

struct Payload { u64 data[10]; };
extern "C" Payload* AllocatePayload_1403DE730(u32, u32);
extern "C" void Dispatch_1403D05C8(void*, const Payload* payload);

// @decomp va=0x1403cd220 symbol=MatQueueState_66 status=cleaned name=CMatQueuedRenderContext::vfunc_66 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueState_66(Context* self, const Payload* payload)
{
    struct Command
    {
        decltype(&Dispatch_1403D05C8) execute;
        void* object;
        Payload* payload;
    };
    Payload* copy;
    if (!payload)
        copy = nullptr;
    else
    {
        u32 alignment;
        _addcarry_u32(0, alignof(Payload), 0, &alignment);
        copy = AllocatePayload_1403DE730(alignment + sizeof(Payload) - alignof(Payload), alignment);
        *copy = *payload;
    }
    void* target = self->immediate;
    auto* cmd = Reserve<Command>(Play_1401E9C20);
    cmd->execute = Dispatch_1403D05C8;
    cmd->object = target;
    cmd->payload = copy;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" void Dispatch_1403D0640(void*, const Payload* payload);

// @decomp va=0x1403cd2d0 symbol=MatQueueState_67 status=cleaned name=CMatQueuedRenderContext::vfunc_67 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueState_67(Context* self, const Payload* payload)
{
    struct Command
    {
        decltype(&Dispatch_1403D0640) execute;
        void* object;
        Payload* payload;
    };
    Payload* copy;
    if (!payload)
        copy = nullptr;
    else
    {
        u32 alignment;
        _addcarry_u32(0, alignof(Payload), 0, &alignment);
        copy = AllocatePayload_1403DE730(alignment + sizeof(Payload) - alignof(Payload), alignment);
        *copy = *payload;
    }
    void* target = self->immediate;
    auto* cmd = Reserve<Command>(Play_1401E9C20);
    cmd->execute = Dispatch_1403D0640;
    cmd->object = target;
    cmd->payload = copy;
    Commit_1403DF1B0(sizeof(Command));
}

struct Record { float data[10]; };
extern "C" Record* AllocateRecords_1403DE730(u32, u32);
extern "C" void Copy_14119E100(void*, const void*, size_t);
extern "C" void Play_14026AAC0(CommandBuffer*);
extern "C" void Dispatch_1403D058C(void*, u32 count, const Record* records);

// @decomp va=0x1403cd000 symbol=MatQueueState_21 status=cleaned name=CMatQueuedRenderContext::vfunc_21 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueState_21(Context* self, u32 count, const Record* records)
{
    struct Command
    {
        decltype(&Dispatch_1403D058C) execute;
        void* object;
        u32 count;
        Record* data;
    };
    Record* copy;
    if (records && count)
    {
        copy = AllocateRecords_1403DE730(count * sizeof(Record), alignof(Record));
        Copy_14119E100(copy, records, count * sizeof(Record));
    }
    else
        copy = nullptr;
    void* target = self->immediate;
    auto* cmd = Reserve<Command>(Play_14026AAC0);
    ClearSlot(cmd, offsetof(Command, count));
    cmd->execute = Dispatch_1403D058C;
    cmd->object = target;
    cmd->count = count;
    cmd->data = copy;
    Commit_1403DF1B0(sizeof(Command));
}

extern "C" u8* AllocateBytes_1403DE730(u32, u32);
extern "C" void Play_1402A0310(CommandBuffer*);
extern "C" void Dispatch_1403D0544(void*, int slot, const u8* input, u32 length);

// @decomp va=0x1403cee50 symbol=MatQueueState_106 status=cleaned name=CMatQueuedRenderContext::vfunc_106 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueueState_106(Context* self, int slot, const u8* input, u32 length)
{
    struct Command
    {
        decltype(&Dispatch_1403D0544) execute;
        void* object;
        int slot;
        u8* data;
        u32 length;
    };
    u8* copy;
    if (input && length)
    {
        copy = AllocateBytes_1403DE730(length, 1);
        Copy_14119E100(copy, input, length);
    }
    else
        copy = nullptr;
    void* target = self->immediate;
    auto* cmd = Reserve<Command>(Play_1402A0310);
    ClearSlot(cmd, offsetof(Command, slot));
    ClearSlot(cmd, offsetof(Command, length));
    cmd->execute = Dispatch_1403D0544;
    cmd->object = target;
    cmd->slot = slot;
    cmd->data = copy;
    cmd->length = length;
    Commit_1403DF1B0(sizeof(Command));
}
