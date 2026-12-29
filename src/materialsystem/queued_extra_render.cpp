// @decomp-flags /Os
// Queued render context draw/state command enqueuers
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

extern "C" void Play_140223ED0(CommandBuffer*);
extern "C" void Render_1403ABD80(void*, u32);

// @decomp va=0x1403b1be0 symbol=QueueRenderCommand_3B1BE0 status=cleaned name=QueueRenderCommand subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueRenderCommand_3B1BE0(void* self, void* object, u32 arg0)
{
    struct Command
    {
        decltype(&Render_1403ABD80) execute;
        void* object;
        u32 arg0;
    };
    auto* cmd = Reserve<Command>(Play_140223ED0);
    ClearSlot(cmd, offsetof(Command, arg0));
    cmd->execute = Render_1403ABD80;
    cmd->object = object;
    cmd->arg0 = arg0;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Play_1403B5220(CommandBuffer*);
extern "C" void Render_1403B4710(void*, void*, void*);

// @decomp va=0x1403b46a0 symbol=QueueRenderCommand_3B46A0 status=cleaned name=CMaterialGlue::vfunc_95 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueRenderCommand_3B46A0(void* self, void* arg0, void* arg1)
{
    struct Command
    {
        decltype(&Render_1403B4710) execute;
        void* object;
        void* arg0;
        void* arg1;
    };
    auto* cmd = Reserve<Command>(Play_1403B5220);
    cmd->execute = Render_1403B4710;
    cmd->object = self;
    cmd->arg0 = arg0;
    cmd->arg1 = arg1;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Play_1401E9C20(CommandBuffer*);
extern "C" void Render_1403CC290(void*, void*);

// @decomp va=0x1403b7360 symbol=QueueRenderCommand_3B7360 status=cleaned name=CMatQueuedRenderContext::vfunc_17 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueRenderCommand_3B7360(Context* self, void* arg0)
{
    struct Command
    {
        decltype(&Render_1403CC290) execute;
        void* object;
        void* arg0;
    };
    void* object = self->immediate;
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 0x50) = arg0;
    auto* cmd = Reserve<Command>(Play_1401E9C20);
    cmd->execute = Render_1403CC290;
    cmd->object = object;
    cmd->arg0 = arg0;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Play_1403CB500(CommandBuffer*);
extern "C" u8 g_MaterialSystem_14187AA40;
extern "C" void RenderFlag_1403CC598(void*, u8);

// @decomp va=0x1403b9780 symbol=QueueRenderCommand_3B9780 status=cleaned name=CMatQueuedRenderContext::vfunc_166 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueRenderCommand_3B9780(void* self, u8 arg0)
{
    struct Command
    {
        decltype(&RenderFlag_1403CC598) execute;
        void* object;
        u8 arg0;
    };
    auto* cmd = Reserve<Command>(Play_1403CB500);
    ClearSlot(cmd, offsetof(Command, arg0));
    cmd->execute = RenderFlag_1403CC598;
    cmd->object = &g_MaterialSystem_14187AA40;
    u64 expanded;
    _addcarry_u64(0, arg0, 0, &expanded);
    cmd->arg0 = static_cast<u8>(expanded);
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Play_1403CB8D0(CommandBuffer*);
extern "C" void RenderValues_1403CC3D0(void*, int, float);

// @decomp va=0x1403b9830 symbol=QueueRenderCommand_3B9830 status=cleaned name=CMatQueuedRenderContext::vfunc_172 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueRenderCommand_3B9830(void* self, int arg0, float arg1)
{
    struct Command
    {
        decltype(&RenderValues_1403CC3D0) execute;
        void* object;
        int arg0;
        float arg1;
    };
    auto* cmd = Reserve<Command>(Play_1403CB8D0);
    cmd->execute = RenderValues_1403CC3D0;
    cmd->object = &g_MaterialSystem_14187AA40;
    cmd->arg0 = arg0;
    cmd->arg1 = arg1;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Play_1403B1DE0(CommandBuffer*);
extern "C" void Render_1403CC638(void*, float);

// @decomp va=0x1403b9890 symbol=QueueRenderCommand_3B9890 status=cleaned name=CMatQueuedRenderContext::vfunc_173 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void QueueRenderCommand_3B9890(void* self, float arg0)
{
    struct Command
    {
        decltype(&Render_1403CC638) execute;
        void* object;
        float arg0;
    };
    auto* cmd = Reserve<Command>(Play_1403B1DE0);
    ClearSlot(cmd, offsetof(Command, arg0));
    cmd->execute = Render_1403CC638;
    cmd->object = &g_MaterialSystem_14187AA40;
    cmd->arg0 = arg0;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Play_1403AB1E0(CommandBuffer*);
extern "C" void Render_14041DFE0(float);

// @decomp va=0x1403c63e0 symbol=QueueRenderCommand_3C63E0 status=cleaned name=CMaterialSystem::vfunc_161 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueRenderCommand_3C63E0(void* self, float arg0)
{
    struct Command
    {
        decltype(&Render_14041DFE0) execute;
        float arg0;
    };
    auto* cmd = Reserve<Command>(Play_1403AB1E0);
    ClearSlot(cmd, offsetof(Command, arg0));
    cmd->execute = Render_14041DFE0;
    cmd->arg0 = arg0;
    Commit_1403DF1B0(sizeof(Command));
}
extern "C" void Play_1402A0370(CommandBuffer*);
extern "C" int g_QueuedCount_1671FCFFC;
extern "C" void Render_1403D0604(void*);

// @decomp va=0x1403cd7a0 symbol=QueueRenderCommand_3CD7A0 status=cleaned name=CMatQueuedRenderContext::vfunc_82 subsys=rendering
extern "C" DECOMP_NOINLINE void QueueRenderCommand_3CD7A0(Context* self)
{
    struct Command
    {
        decltype(&Render_1403D0604) execute;
        void* object;
    };
    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1402A0370);
    cmd->execute = Render_1403D0604;
    cmd->object = object;
    Commit_1403DF1B0(sizeof(Command));
    --g_QueuedCount_1671FCFFC;
}
extern "C" u8 g_RenderObject_1635A70B0;
extern "C" void* CreateQuery_1403DDC70();
extern "C" void Render_1403DDD10(void*, void*);

// @decomp va=0x1403cf110 symbol=QueueRenderCommand_3CF110 status=cleaned name=CMatQueuedRenderContext::vfunc_114 subsys=rendering
extern "C" DECOMP_NOINLINE void* QueueRenderCommand_3CF110(void* self)
{
    struct Command
    {
        decltype(&Render_1403DDD10) execute;
        void* object;
        void* arg0;
    };
    void* arg0 = CreateQuery_1403DDC70();
    auto* cmd = Reserve<Command>(Play_1401E9C20);
    cmd->execute = Render_1403DDD10;
    cmd->object = &g_RenderObject_1635A70B0;
    cmd->arg0 = arg0;
    Commit_1403DF1B0(sizeof(Command));
    return arg0;
}
extern "C" void Render_1403DDD80(void*, void*);

// @decomp va=0x1403cf170 symbol=QueueRenderCommand_3CF170 status=cleaned name=CMatQueuedRenderContext::vfunc_118 subsys=rendering
extern "C" DECOMP_NOINLINE int QueueRenderCommand_3CF170(void* self, void* arg0)
{
    struct Command
    {
        decltype(&Render_1403DDD80) execute;
        void* object;
        void* arg0;
    };
    auto* cmd = Reserve<Command>(Play_1401E9C20);
    cmd->execute = Render_1403DDD80;
    cmd->object = &g_RenderObject_1635A70B0;
    cmd->arg0 = arg0;
    Commit_1403DF1B0(sizeof(Command));
    return *reinterpret_cast<int*>(static_cast<u8*>(arg0) + 0x20);
}
