// @decomp-flags /Os
// Queued render context and material system flush-on-enqueue helpers
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace QueuedRender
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
    CommandBuffer* buffer = Reserve_1403DE660(playback, sizeof(Command), alignof(Command) - 1);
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

using namespace QueuedRender;

extern "C" void Play_1402A0370(CommandBuffer*);
extern "C" void Flush_1403DF090();
extern "C" void Render_1403E8D70(void*);

// @decomp va=0x1403bc940 symbol=QueueAndFlush_3BC940 status=cleaned name=CMaterialSystem::vfunc_9 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueAndFlush_3BC940(Context* self, void* value)
{
    struct Command
    {
        decltype(&Render_1403E8D70) execute;
        void* arg;
    };
    auto* cmd = Reserve<Command>(Play_1402A0370);
    cmd->execute = Render_1403E8D70;
    cmd->arg = value;
    Commit_1403DF1B0(sizeof(Command));
    Flush_1403DF090();
}
extern "C" void Render_1404081F0(void*);

// @decomp va=0x1403cefe0 symbol=QueueAndFlush_3CEFE0 status=cleaned name=CMatQueuedRenderContext::vfunc_78 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueAndFlush_3CEFE0(Context* self, void* value)
{
    struct Command
    {
        decltype(&Render_1404081F0) execute;
        void* arg;
    };
    auto* cmd = Reserve<Command>(Play_1402A0370);
    cmd->execute = Render_1404081F0;
    cmd->arg = value;
    Commit_1403DF1B0(sizeof(Command));
    Flush_1403DF090();
}
extern "C" void Render_140408430(void*);

// @decomp va=0x1403cf0c0 symbol=QueueAndFlush_3CF0C0 status=cleaned name=CMatQueuedRenderContext::vfunc_80 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueAndFlush_3CF0C0(Context* self, void* value)
{
    struct Command
    {
        decltype(&Render_140408430) execute;
        void* arg;
    };
    auto* cmd = Reserve<Command>(Play_1402A0370);
    cmd->execute = Render_140408430;
    cmd->arg = value;
    Commit_1403DF1B0(sizeof(Command));
    Flush_1403DF090();
}
extern "C" void Play_140223ED0(CommandBuffer*);
extern "C" void Render_1403CC508(void*, u32);

// @decomp va=0x1403b7540 symbol=QueueCachedValue_3B7540 status=cleaned name=CMatQueuedRenderContext::vfunc_20 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueCachedValue_3B7540(Context* self, u32 value)
{
    struct Command
    {
        decltype(&Render_1403CC508) execute;
        void* object;
        u32 arg;
    };
    void* object = self->immediate;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x20) = value;
    auto* cmd = Reserve<Command>(Play_140223ED0);
    ClearSlot(cmd, offsetof(Command, arg));
    cmd->execute = Render_1403CC508;
    cmd->object = object;
    cmd->arg = value;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Render_1403D05EC(void*, u32);

// @decomp va=0x1403cd1a0 symbol=QueueCachedValue_3CD1A0 status=cleaned name=CMatQueuedRenderContext::vfunc_76 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueCachedValue_3CD1A0(Context* self, u32 value)
{
    struct Command
    {
        decltype(&Render_1403D05EC) execute;
        void* object;
        u32 arg;
    };
    void* object = self->immediate;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x10c) = value;
    auto* cmd = Reserve<Command>(Play_140223ED0);
    ClearSlot(cmd, offsetof(Command, arg));
    cmd->execute = Render_1403D05EC;
    cmd->object = object;
    cmd->arg = value;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Render_1403CC574(void*);
extern "C" u8 g_MaterialSystem_14187AA40;

// @decomp va=0x1403b97e0 symbol=QueueGlobalObject_3B97E0 status=cleaned name=CMatQueuedRenderContext::vfunc_176 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueGlobalObject_3B97E0(Context* self)
{
    struct Command
    {
        decltype(&Render_1403CC574) execute;
        void* arg;
    };
    auto* cmd = Reserve<Command>(Play_1402A0370);
    cmd->execute = Render_1403CC574;
    cmd->arg = &g_MaterialSystem_14187AA40;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Render_1403B201C(void*);

// @decomp va=0x1403b99a0 symbol=QueueGlobalObject_3B99A0 status=cleaned name=CMatQueuedRenderContext::vfunc_175 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueGlobalObject_3B99A0(Context* self)
{
    struct Command
    {
        decltype(&Render_1403B201C) execute;
        void* arg;
    };
    auto* cmd = Reserve<Command>(Play_1402A0370);
    cmd->execute = Render_1403B201C;
    cmd->arg = &g_MaterialSystem_14187AA40;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Play_140223EB0(CommandBuffer*);
extern "C" void Render_1403F07D0(u32);

// @decomp va=0x1403c6760 symbol=QueueMaterialValue_3C6760 status=cleaned name=CMaterialSystem::vfunc_178 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueMaterialValue_3C6760(Context* self, u32 value)
{
    struct Command
    {
        decltype(&Render_1403F07D0) execute;
        u32 arg;
    };
    auto* cmd = Reserve<Command>(Play_140223EB0);
    ClearSlot(cmd, offsetof(Command, arg));
    cmd->execute = Render_1403F07D0;
    cmd->arg = value;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Render_140414280(u32);

// @decomp va=0x1403cadc0 symbol=QueueMaterialValue_3CADC0 status=cleaned name=QueueMaterialValue subsys=rendering
extern "C" DECOMP_NOINLINE void QueueMaterialValue_3CADC0(Context* self, u32 value)
{
    struct Command
    {
        decltype(&Render_140414280) execute;
        u32 arg;
    };
    auto* cmd = Reserve<Command>(Play_140223EB0);
    ClearSlot(cmd, offsetof(Command, arg));
    cmd->execute = Render_140414280;
    cmd->arg = value;
    Commit_1403DF1B0(sizeof(Command));
}
