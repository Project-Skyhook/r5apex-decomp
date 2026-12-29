// @decomp-flags /Os
// CMatQueuedRenderContext command queue recording helpers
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

static FORCEINLINE void Queue(Playback playback, void (*method)(void*), void* target)
{
    struct Command
    {
        decltype(method) execute;
        void* object;
    };
    auto* cmd = Reserve<Command>(playback);
    cmd->execute = method;
    cmd->object = target;
    Commit_1403DF1B0(sizeof(Command));
}

template<class T>
static FORCEINLINE void Queue(Playback playback, void (*method)(void*, T), void* target, T value)
{
    struct Command
    {
        decltype(method) execute;
        void* object;
        union { u64 storage; T arg; };
    };
    auto* cmd = Reserve<Command>(playback);
    if (sizeof(T) < sizeof(u64))
        std::memset(&cmd->storage, 0, sizeof(cmd->storage));
    cmd->execute = method;
    cmd->object = target;
    cmd->arg = value;
    Commit_1403DF1B0(sizeof(Command));
}
}

using namespace QueuedRender;

extern "C" void Play_1401E9C20(CommandBuffer*);
extern "C" void Play_140223ED0(CommandBuffer*);
extern "C" void Play_1402A0370(CommandBuffer*);
extern "C" void Play_1403B1DE0(CommandBuffer*);
extern "C" void Render_1403B2024(void*, void*);
extern "C" void Render_1403B203C(void*, void*);
extern "C" void Render_1403B2050(void*, void*);
extern "C" void Render_1403B205C(void*, void*);
extern "C" void Render_1403B2074(void*, void*);
extern "C" void Render_1403CC218(void*);
extern "C" void Render_1403CC224(void*);
extern "C" void Render_1403CC244(void*);
extern "C" void Render_1403CC250(void*);
extern "C" void Render_1403CC264(void*);
extern "C" void Render_1403CC278(void*);
extern "C" void Render_1403CC284(void*);
extern "C" void Render_1403CC2A8(void*, void*);
extern "C" void Render_1403CC2C0(void*, u32);
extern "C" void Render_1403CC314(void*, float);
extern "C" void Render_1403CC320(void*, float);
extern "C" void Render_1403CC32C(void*);
extern "C" void Render_1403CC338(void*, void*);
extern "C" void Render_1403CC344(void*, u32);
extern "C" void Render_1403CC350(void*);
extern "C" void Render_1403CC35C(void*, void*);
extern "C" void Render_1403CC374(void*, void*);
extern "C" void Render_1403CC3B8(void*);
extern "C" void Render_1403CC3D0(void*);
extern "C" void Render_1403CC3D8(void*);
extern "C" void Render_1403CC3F0(void*, void*);
extern "C" void Render_1403CC3FC(void*);
extern "C" void Render_1403CC41C(void*);
extern "C" void Render_1403CC428(void*);
extern "C" void Render_1403CC434(void*, void*);
extern "C" void Render_1403CC44C(void*);
extern "C" void Render_1403CC464(void*);
extern "C" void Render_1403CC470(void*);
extern "C" void Render_1403CC4AC(void*);
extern "C" void Render_1403CC4E4(void*, void*);
extern "C" void Render_1403CC520(void*, u32);
extern "C" void Render_1403CC52C(void*, u32);
extern "C" void Render_1403CC568(void*, u32);
extern "C" void Render_1403CC598(void*, float);
extern "C" void Render_1403CC5B0(void*, void*);
extern "C" void Render_1403CC5BC(void*, void*);
extern "C" void Render_1403CC5C8(void*, u32);
extern "C" void Render_1403CC5D4(void*, u32);
extern "C" void Render_1403CC5E0(void*, void*);
extern "C" void Render_1403CC5E8(void*);
extern "C" void Render_1403CC600(void*, void*);
extern "C" void Render_1403D0598(void*, u32);
extern "C" void Render_1403D05D4(void*);
extern "C" void Render_1403D0634(void*);
extern "C" void Render_1403D064C(void*, u32);

// @decomp va=0x1403b6f90 symbol=MatQueue_1403B6F90 status=cleaned name=CMatQueuedRenderContext::vfunc_190 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B6F90(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC3D8, self->immediate);
}

// @decomp va=0x1403b7250 symbol=MatQueue_1403B7250 status=cleaned name=CMatQueuedRenderContext::vfunc_13 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7250(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC250, self->immediate);
}

// @decomp va=0x1403b7490 symbol=MatQueue_1403B7490 status=cleaned name=CMatQueuedRenderContext::vfunc_4 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7490(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC3D0, self->immediate);
}

// @decomp va=0x1403b7c40 symbol=MatQueue_1403B7C40 status=cleaned name=CMatQueuedRenderContext::vfunc_41 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7C40(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC44C, self->immediate);
}

// @decomp va=0x1403b7c90 symbol=MatQueue_1403B7C90 status=cleaned name=CMatQueuedRenderContext::vfunc_42 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7C90(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC224, self->immediate);
}

// @decomp va=0x1403b7ce0 symbol=MatQueue_1403B7CE0 status=cleaned name=CMatQueuedRenderContext::vfunc_43 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7CE0(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC470, self->immediate);
}

// @decomp va=0x1403b7d30 symbol=MatQueue_1403B7D30 status=cleaned name=CMatQueuedRenderContext::vfunc_44 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7D30(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC244, self->immediate);
}

// @decomp va=0x1403b7d80 symbol=MatQueue_1403B7D80 status=cleaned name=CMatQueuedRenderContext::vfunc_45 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7D80(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC4AC, self->immediate);
}

// @decomp va=0x1403b7dd0 symbol=MatQueue_1403B7DD0 status=cleaned name=CMatQueuedRenderContext::vfunc_46 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7DD0(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC264, self->immediate);
}

// @decomp va=0x1403b7e90 symbol=MatQueue_1403B7E90 status=cleaned name=CMatQueuedRenderContext::vfunc_48 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7E90(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC284, self->immediate);
}

// @decomp va=0x1403b8620 symbol=MatQueue_1403B8620 status=cleaned name=CMatQueuedRenderContext::vfunc_68 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8620(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC3FC, self->immediate);
}

// @decomp va=0x1403b8670 symbol=MatQueue_1403B8670 status=cleaned name=CMatQueuedRenderContext::vfunc_70 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8670(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC428, self->immediate);
}

// @decomp va=0x1403b86c0 symbol=MatQueue_1403B86C0 status=cleaned name=CMatQueuedRenderContext::vfunc_73 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B86C0(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC218, self->immediate);
}

// @decomp va=0x1403b8710 symbol=MatQueue_1403B8710 status=cleaned name=CMatQueuedRenderContext::vfunc_74 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8710(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC464, self->immediate);
}

// @decomp va=0x1403b8910 symbol=MatQueue_1403B8910 status=cleaned name=CMatQueuedRenderContext::vfunc_110 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8910(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC278, self->immediate);
}

// @decomp va=0x1403b9060 symbol=MatQueue_1403B9060 status=cleaned name=CMatQueuedRenderContext::vfunc_151 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B9060(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC32C, self->immediate);
}

// @decomp va=0x1403b9130 symbol=MatQueue_1403B9130 status=cleaned name=CMatQueuedRenderContext::vfunc_163 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B9130(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC41C, self->immediate);
}

// @decomp va=0x1403b9b20 symbol=MatQueue_1403B9B20 status=cleaned name=CMatQueuedRenderContext::vfunc_159 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B9B20(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC3B8, self->immediate);
}

// @decomp va=0x1403b9b70 symbol=MatQueue_1403B9B70 status=cleaned name=CMatQueuedRenderContext::vfunc_160 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B9B70(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC5E8, self->immediate);
}

// @decomp va=0x1403cd150 symbol=MatQueue_1403CD150 status=cleaned name=CMatQueuedRenderContext::vfunc_29 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueue_1403CD150(Context* self)
{
    Queue(Play_1402A0370, Render_1403CC350, self->immediate);
}

// @decomp va=0x1403cf9b0 symbol=MatQueue_1403CF9B0 status=cleaned name=CMatQueuedRenderContext::vfunc_156 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueue_1403CF9B0(Context* self)
{
    Queue(Play_1402A0370, Render_1403D0634, self->immediate);
}

// @decomp va=0x1403cfae0 symbol=MatQueue_1403CFAE0 status=cleaned name=CMatQueuedRenderContext::vfunc_194 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueue_1403CFAE0(Context* self)
{
    Queue(Play_1402A0370, Render_1403D05D4, self->immediate);
}

// @decomp va=0x1403b7430 symbol=MatQueue_1403B7430 status=cleaned name=CMatQueuedRenderContext::vfunc_3 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7430(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC5E0, self->immediate, value);
}

// @decomp va=0x1403b74e0 symbol=MatQueue_1403B74E0 status=cleaned name=CMatQueuedRenderContext::vfunc_5 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B74E0(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC600, self->immediate, value);
}

// @decomp va=0x1403b7b10 symbol=MatQueue_1403B7B10 status=cleaned name=CMatQueuedRenderContext::vfunc_39 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7B10(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC434, self->immediate, value);
}

// @decomp va=0x1403b7ee0 symbol=MatQueue_1403B7EE0 status=cleaned name=CMatQueuedRenderContext::vfunc_49 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7EE0(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC4E4, self->immediate, value);
}

// @decomp va=0x1403b89d0 symbol=MatQueue_1403B89D0 status=cleaned name=CMatQueuedRenderContext::vfunc_112 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B89D0(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC2A8, self->immediate, value);
}

// @decomp va=0x1403b8a30 symbol=MatQueue_1403B8A30 status=cleaned name=CMatQueuedRenderContext::vfunc_115 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8A30(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403B2050, self->immediate, value);
}

// @decomp va=0x1403b8a90 symbol=MatQueue_1403B8A90 status=cleaned name=CMatQueuedRenderContext::vfunc_116 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8A90(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403B2024, self->immediate, value);
}

// @decomp va=0x1403b8af0 symbol=MatQueue_1403B8AF0 status=cleaned name=CMatQueuedRenderContext::vfunc_117 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8AF0(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403B205C, self->immediate, value);
}

// @decomp va=0x1403b8b50 symbol=MatQueue_1403B8B50 status=cleaned name=CMatQueuedRenderContext::vfunc_130 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8B50(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC3F0, self->immediate, value);
}

// @decomp va=0x1403b8c40 symbol=MatQueue_1403B8C40 status=cleaned name=CMatQueuedRenderContext::vfunc_120 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8C40(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC338, self->immediate, value);
}

// @decomp va=0x1403b8ca0 symbol=MatQueue_1403B8CA0 status=cleaned name=CMatQueuedRenderContext::vfunc_121 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8CA0(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403B2074, self->immediate, value);
}

// @decomp va=0x1403b8d00 symbol=MatQueue_1403B8D00 status=cleaned name=CMatQueuedRenderContext::vfunc_122 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8D00(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC35C, self->immediate, value);
}

// @decomp va=0x1403b9290 symbol=MatQueue_1403B9290 status=cleaned name=CMatQueuedRenderContext::vfunc_124 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B9290(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC374, self->immediate, value);
}

// @decomp va=0x1403b93d0 symbol=MatQueue_1403B93D0 status=cleaned name=CMatQueuedRenderContext::vfunc_126 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B93D0(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403B203C, self->immediate, value);
}

// @decomp va=0x1403b9ac0 symbol=MatQueue_1403B9AC0 status=cleaned name=CMatQueuedRenderContext::vfunc_158 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B9AC0(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC5BC, self->immediate, value);
}

// @decomp va=0x1403b9cc0 symbol=MatQueue_1403B9CC0 status=cleaned name=CMatQueuedRenderContext::vfunc_189 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B9CC0(Context* self, void* value)
{
    Queue(Play_1401E9C20, Render_1403CC5B0, self->immediate, value);
}

// @decomp va=0x1403b75a0 symbol=MatQueue_1403B75A0 status=cleaned name=CMatQueuedRenderContext::vfunc_22 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B75A0(Context* self, u32 value)
{
    Queue(Play_140223ED0, Render_1403CC52C, self->immediate, value);
}

// @decomp va=0x1403b7fc0 symbol=MatQueue_1403B7FC0 status=cleaned name=CMatQueuedRenderContext::vfunc_52 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7FC0(Context* self, u32 value)
{
    Queue(Play_140223ED0, Render_1403CC2C0, self->immediate, value);
}

// @decomp va=0x1403b8020 symbol=MatQueue_1403B8020 status=cleaned name=CMatQueuedRenderContext::vfunc_53 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8020(Context* self, u32 value)
{
    Queue(Play_140223ED0, Render_1403CC520, self->immediate, value);
}

// @decomp va=0x1403b82b0 symbol=MatQueue_1403B82B0 status=cleaned name=CMatQueuedRenderContext::vfunc_57 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B82B0(Context* self, u32 value)
{
    Queue(Play_140223ED0, Render_1403CC568, self->immediate, value);
}

// @decomp va=0x1403b8310 symbol=MatQueue_1403B8310 status=cleaned name=CMatQueuedRenderContext::vfunc_58 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8310(Context* self, u32 value)
{
    Queue(Play_140223ED0, Render_1403CC344, self->immediate, value);
}

// @decomp va=0x1403b85c0 symbol=MatQueue_1403B85C0 status=cleaned name=CMatQueuedRenderContext::vfunc_65 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B85C0(Context* self, u32 value)
{
    Queue(Play_140223ED0, Render_1403CC5D4, self->immediate, value);
}

// @decomp va=0x1403b9430 symbol=MatQueue_1403B9430 status=cleaned name=CMatQueuedRenderContext::vfunc_127 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B9430(Context* self, u32 value)
{
    Queue(Play_140223ED0, Render_1403CC5C8, self->immediate, value);
}

// @decomp va=0x1403cf680 symbol=MatQueue_1403CF680 status=cleaned name=CMatQueuedRenderContext::vfunc_147 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueue_1403CF680(Context* self, u32 value)
{
    Queue(Play_140223ED0, Render_1403D0598, self->immediate, value);
}

// @decomp va=0x1403cfa80 symbol=MatQueue_1403CFA80 status=cleaned name=CMatQueuedRenderContext::vfunc_193 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueue_1403CFA80(Context* self, u32 value)
{
    Queue(Play_140223ED0, Render_1403D064C, self->immediate, value);
}

// @decomp va=0x1403b76d0 symbol=MatQueue_1403B76D0 status=cleaned name=CMatQueuedRenderContext::vfunc_25 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B76D0(Context* self, float value)
{
    Queue(Play_1403B1DE0, Render_1403CC314, self->immediate, value);
}

// @decomp va=0x1403b77c0 symbol=MatQueue_1403B77C0 status=cleaned name=CMatQueuedRenderContext::vfunc_30 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B77C0(Context* self, float value)
{
    Queue(Play_1403B1DE0, Render_1403CC598, self->immediate, value);
}

// @decomp va=0x1403b94f0 symbol=MatQueue_1403B94F0 status=cleaned name=CMatQueuedRenderContext::vfunc_182 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B94F0(Context* self, float value)
{
    Queue(Play_1403B1DE0, Render_1403CC320, self->immediate, value);
}
