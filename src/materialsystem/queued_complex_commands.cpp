// @decomp-flags /Os
// CMatQueuedRenderContext multi-argument command queue enqueuers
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

extern "C" void Play_14026AAC0(CommandBuffer*);
extern "C" void Play_14026AB20(CommandBuffer*);
extern "C" char* Engine_StrDupAlloc(const char*);
extern "C" void Play_1402A0340(CommandBuffer*);
extern "C" void Play_1403B1E70(CommandBuffer*);
extern "C" void Play_1403B1EA0(CommandBuffer*);
extern "C" void Play_1403B1ED0(CommandBuffer*);
extern "C" void ComplexRender_1403B2030(void*, u16, u32);
extern "C" void ComplexRender_1403B2048(void*, u32, void*);
extern "C" void ComplexRender_1403B205C(void*, u16, void*);
extern "C" void ComplexRender_1403B2068(void*, void*, u32, void*, void*);
extern "C" void Play_1403B5220(CommandBuffer*);
extern "C" void Play_1403CB530(CommandBuffer*);
extern "C" void Play_1403CB560(CommandBuffer*);
extern "C" void Play_1403CB700(CommandBuffer*);
extern "C" void Play_1403CB770(CommandBuffer*);
extern "C" void Play_1403CB7E0(CommandBuffer*);
extern "C" void Play_1403CB820(CommandBuffer*);
extern "C" void Play_1403CB980(CommandBuffer*);
extern "C" void ComplexRender_1403CC2B4(void*, void*, int);
extern "C" void ComplexRender_1403CC2E4(void*, float, float);
extern "C" void ComplexRender_1403CC380(void*, void*, u32);
extern "C" void ComplexRender_1403CC38C(void*, u32, u32, u32);
extern "C" void ComplexRender_1403CC398(void*, float, float);
extern "C" void ComplexRender_1403CC3A4(void*, u32, void*);
extern "C" void ComplexRender_1403CC3B0(void*, void*, u16);
extern "C" void ComplexRender_1403CC408(void*, void*, void*);
extern "C" void ComplexRender_1403CC4C0(void*, float, float, float, float);
extern "C" void ComplexRender_1403CC4CC(void*, u32, u32);
extern "C" void ComplexRender_1403CC550(void*, u32, void*, u32, void*, u32);
extern "C" void ComplexRender_1403CC58C(void*, void*, u16);
extern "C" void ComplexRender_1403CC5A4(void*, u32, void*);
extern "C" void ComplexRender_1403CC620(void*, u32, u32, u32, u32);
extern "C" void ComplexRender_1403CC62C(void*, void*, void*);
extern "C" void Play_1403D0450(CommandBuffer*);
extern "C" void Play_1403D0500(CommandBuffer*);
extern "C" void ComplexRender_1403D0580(void*, void*, void*, u32);
extern "C" void ComplexRender_1403D05A4(void*, u32, void*);
extern "C" void ComplexRender_1403D05BC(void*, u32, void*);
extern "C" void Update_1403D27C0(Context* self, u32 a, void* b);
extern "C" void Flush_1403DF090();
extern "C" void ComplexRender_140405070(void*, void*, void*, u32, u32);
extern "C" void ComplexRender_140405470(void*, void*, void*);

// @decomp va=0x1403b1c40 symbol=MatQueue_1403B1C40 status=cleaned name=sub_1403b1c40 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B1C40(void*, void* target, u16 a, void* b)
{
    struct Command
    {
        decltype(&ComplexRender_1403B205C) execute;
        void* object;
        u16 a;
        void* b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = target;
    auto* cmd = Reserve<Command>(Play_1403B1E70);
    ClearSlot(cmd, offsetof(Command, a));
    cmd->execute = ComplexRender_1403B205C;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b1cb0 symbol=MatQueue_1403B1CB0 status=cleaned name=sub_1403b1cb0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B1CB0(void*, void* target, u16 a, u32 b)
{
    struct Command
    {
        decltype(&ComplexRender_1403B2030) execute;
        void* object;
        u16 a;
        u32 b;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    void* object = target;
    auto* cmd = Reserve<Command>(Play_1403B1EA0);
    ClearSlot(cmd, offsetof(Command, a));
    cmd->execute = ComplexRender_1403B2030;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b1d20 symbol=MatQueue_1403B1D20 status=cleaned name=sub_1403b1d20 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B1D20(void*, void* target, u16 a, float b)
{
    struct Command
    {
        decltype(&ComplexRender_1403B2068) execute;
        void* object;
        u16 a;
        float b;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    void* object = target;
    auto* cmd = Reserve<Command>(Play_1403B1ED0);
    ClearSlot(cmd, offsetof(Command, a));
    cmd->execute = ComplexRender_1403B2068;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b7080 symbol=MatQueue_1403B7080 status=cleaned name=CMatQueuedRenderContext::vfunc_10 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7080(Context* self, u32 a, void* b)
{
    struct Command
    {
        decltype(&ComplexRender_1403B2048) execute;
        void* object;
        u32 a;
        void* b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    Update_1403D27C0(self, a, b);
    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_14026AAC0);
    ClearSlot(cmd, offsetof(Command, a));
    cmd->execute = ComplexRender_1403B2048;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b73c0 symbol=MatQueue_1403B73C0 status=cleaned name=CMatQueuedRenderContext::vfunc_2 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B73C0(Context* self, void* a, u16 b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC3B0) execute;
        void* object;
        void* a;
        u16 b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB530);
    ClearSlot(cmd, offsetof(Command, b));
    cmd->execute = ComplexRender_1403CC3B0;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b7600 symbol=MatQueue_1403B7600 status=cleaned name=CMatQueuedRenderContext::vfunc_23 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7600(Context* self, float a, float b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC2E4) execute;
        void* object;
        float a;
        float b;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB560);
    cmd->execute = ComplexRender_1403CC2E4;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b7820 symbol=MatQueue_1403B7820 status=cleaned name=CMatQueuedRenderContext::vfunc_31 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7820(Context* self, void* a, u32 b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC380) execute;
        void* object;
        void* a;
        u32 b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1402A0340);
    ClearSlot(cmd, offsetof(Command, b));
    cmd->execute = ComplexRender_1403CC380;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b7890 symbol=MatQueue_1403B7890 status=cleaned name=CMatQueuedRenderContext::vfunc_32 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7890(Context* self, u32 a, void* b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC5A4) execute;
        void* object;
        u32 a;
        void* b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_14026AAC0);
    ClearSlot(cmd, offsetof(Command, a));
    cmd->execute = ComplexRender_1403CC5A4;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b7900 symbol=MatQueue_1403B7900 status=cleaned name=CMatQueuedRenderContext::vfunc_33 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7900(Context* self, u32 a, void* b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC3A4) execute;
        void* object;
        u32 a;
        void* b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_14026AAC0);
    ClearSlot(cmd, offsetof(Command, a));
    cmd->execute = ComplexRender_1403CC3A4;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b7a30 symbol=MatQueue_1403B7A30 status=cleaned name=CMatQueuedRenderContext::vfunc_37 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7A30(Context* self, void* a, void* b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC408) execute;
        void* object;
        void* a;
        void* b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403B5220);
    cmd->execute = ComplexRender_1403CC408;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b7aa0 symbol=MatQueue_1403B7AA0 status=cleaned name=CMatQueuedRenderContext::vfunc_38 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7AA0(Context* self, void* a, void* b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC62C) execute;
        void* object;
        void* a;
        void* b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403B5220);
    cmd->execute = ComplexRender_1403CC62C;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b7e20 symbol=MatQueue_1403B7E20 status=cleaned name=CMatQueuedRenderContext::vfunc_47 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7E20(Context* self, u32 a, u32 b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC4CC) execute;
        void* object;
        u32 a;
        u32 b;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_14026AB20);
    cmd->execute = ComplexRender_1403CC4CC;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b7f40 symbol=MatQueue_1403B7F40 status=cleaned name=CMatQueuedRenderContext::vfunc_50 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B7F40(Context* self, void* a, int b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC2B4) execute;
        void* object;
        void* a;
        int b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    reinterpret_cast<void**>(self->reserved + 0x30)[b] = a;
    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1402A0340);
    ClearSlot(cmd, offsetof(Command, b));
    cmd->execute = ComplexRender_1403CC2B4;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b84e0 symbol=MatQueue_1403B84E0 status=cleaned name=CMatQueuedRenderContext::vfunc_61 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B84E0(Context* self, void* a, u16 b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC58C) execute;
        void* object;
        void* a;
        u16 b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB530);
    ClearSlot(cmd, offsetof(Command, b));
    cmd->execute = ComplexRender_1403CC58C;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b8550 symbol=MatQueue_1403B8550 status=cleaned name=CMatQueuedRenderContext::vfunc_64 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8550(Context* self, float a, float b)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC398) execute;
        void* object;
        float a;
        float b;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB560);
    cmd->execute = ComplexRender_1403CC398;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b8880 symbol=MatQueue_1403B8880 status=cleaned name=CMatQueuedRenderContext::vfunc_109 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8880(Context* self, float a, float b, float c, float d)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC4C0) execute;
        void* object;
        float a;
        float b;
        float c;
        float d;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB700);
    cmd->execute = ComplexRender_1403CC4C0;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    cmd->d = d;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b8bb0 symbol=MatQueue_1403B8BB0 status=cleaned name=CMatQueuedRenderContext::vfunc_119 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B8BB0(Context* self, void* a, u32 b, void* c, void* d)
{
    struct Command
    {
        decltype(&ComplexRender_1403B2068) execute;
        void* object;
        void* a;
        u32 b;
        void* c;
        void* d;
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB770);
    ClearSlot(cmd, offsetof(Command, b));
    cmd->execute = ComplexRender_1403B2068;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    cmd->d = d;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b90b0 symbol=MatQueue_1403B90B0 status=cleaned name=CMatQueuedRenderContext::vfunc_162 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B90B0(Context* self, u32 a, u32 b, u32 c, u32 d)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC620) execute;
        void* object;
        u32 a;
        u32 b;
        u32 c;
        u32 d;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB7E0);
    cmd->execute = ComplexRender_1403CC620;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    cmd->d = d;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b9180 symbol=MatQueue_1403B9180 status=cleaned name=CMatQueuedRenderContext::vfunc_181 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B9180(Context* self, u32 a, void* b, u32 c, void* d, u32 e)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC550) execute;
        void* object;
        u32 a;
        void* b;
        u32 c;
        void* d;
        u32 e;
    };
    static_assert(sizeof(Command) == 0x38, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB820);
    ClearSlot(cmd, offsetof(Command, a));
    ClearSlot(cmd, offsetof(Command, c));
    ClearSlot(cmd, offsetof(Command, e));
    cmd->execute = ComplexRender_1403CC550;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    cmd->d = d;
    cmd->e = e;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403b9c30 symbol=MatQueue_1403B9C30 status=cleaned name=CMatQueuedRenderContext::vfunc_188 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatQueue_1403B9C30(Context* self, u32 a, u32 b, u32 c)
{
    struct Command
    {
        decltype(&ComplexRender_1403CC38C) execute;
        void* object;
        u32 a;
        u32 b;
        u32 c;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403CB980);
    ClearSlot(cmd, offsetof(Command, a));
    ClearSlot(cmd, offsetof(Command, c));
    cmd->execute = ComplexRender_1403CC38C;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403cf520 symbol=MatQueue_1403CF520 status=cleaned name=CMatQueuedRenderContext::vfunc_145 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueue_1403CF520(Context* self, void* a, void* b, u32 c)
{
    struct Command
    {
        decltype(&ComplexRender_1403D0580) execute;
        void* object;
        void* a;
        void* b;
        u32 c;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_1403D0450);
    ClearSlot(cmd, offsetof(Command, c));
    cmd->execute = ComplexRender_1403D0580;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403cf930 symbol=MatQueue_1403CF930 status=cleaned name=CMatQueuedRenderContext::vfunc_155 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueue_1403CF930(Context* self, u32 a, const char* text)
{
    struct Command
    {
        decltype(&ComplexRender_1403D05A4) execute;
        void* object;
        u32 a;
        void* b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    char* b = Engine_StrDupAlloc(text);
    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_14026AAC0);
    ClearSlot(cmd, offsetof(Command, a));
    cmd->execute = ComplexRender_1403D05A4;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403cfa00 symbol=MatQueue_1403CFA00 status=cleaned name=CMatQueuedRenderContext::vfunc_157 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueue_1403CFA00(Context* self, u32 a, const char* text)
{
    struct Command
    {
        decltype(&ComplexRender_1403D05BC) execute;
        void* object;
        u32 a;
        void* b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    char* b = Engine_StrDupAlloc(text);
    void* object = self->immediate;
    auto* cmd = Reserve<Command>(Play_14026AAC0);
    ClearSlot(cmd, offsetof(Command, a));
    cmd->execute = ComplexRender_1403D05BC;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
}

// @decomp va=0x1403cfcd0 symbol=MatQueue_1403CFCD0 status=cleaned name=CMatQueuedRenderContext::vfunc_131 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueue_1403CFCD0(void*, void* target, void* a, void* b, u32 c, u32 d)
{
    struct Command
    {
        decltype(&ComplexRender_140405070) execute;
        void* object;
        void* a;
        void* b;
        u32 c;
        u32 d;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    void* object = target;
    auto* cmd = Reserve<Command>(Play_1403D0500);
    cmd->execute = ComplexRender_140405070;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    cmd->d = d;
    Commit_1403DF1B0(sizeof(Command));
    Flush_1403DF090();
}

// @decomp va=0x1403cfdb0 symbol=MatQueue_1403CFDB0 status=cleaned name=CMatQueuedRenderContext::vfunc_133 subsys=rendering
extern "C" DECOMP_NOINLINE void MatQueue_1403CFDB0(void*, void* target, void* a, void* b)
{
    struct Command
    {
        decltype(&ComplexRender_140405470) execute;
        void* object;
        void* a;
        void* b;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    void* object = target;
    auto* cmd = Reserve<Command>(Play_1403B5220);
    cmd->execute = ComplexRender_140405470;
    cmd->object = object;
    cmd->a = a;
    cmd->b = b;
    Commit_1403DF1B0(sizeof(Command));
    Flush_1403DF090();
}
