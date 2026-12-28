// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"
#include <intrin.h>

namespace QueuedRender
{
struct CommandBuffer;
struct TextureAsset;

// Playback reads the cursor immediately after the producer write offset.
struct ReadView
{
    void* reserved;
    u8* data;
    u32 writeOffset;
    u32 readOffset;

    // Use the low 64 bits of the unsigned address sum.
    FORCEINLINE u64 Current() const
    {
        u64 address;
        _addcarry_u64(0, readOffset, reinterpret_cast<u64>(data), &address);
        return address;
    }
};
}

using namespace QueuedRender;

// @decomp va=0x1403ab1b0 symbol=Play_1403AB1B0 status=matched name=sub_1403ab1b0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403AB1B0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, void*, void*);
        u32 arg1;
        void* arg2;
        void* arg3;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403ab1e0 symbol=Play_1403AB1E0 status=matched name=__RT_MT_IssueQueuedCall_Global<void,void (__cdecl*)(float),float> subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403AB1E0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(float);
        float arg1;
    };
    static_assert(sizeof(Command) == 0x10, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403ab210 symbol=Play_1403AB210 status=matched name=sub_1403ab210 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403AB210(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, float);
        u32 arg1;
        float arg2;
    };
    static_assert(sizeof(Command) == 0x10, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403ab240 symbol=Play_1403AB240 status=matched name=sub_1403ab240 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403AB240(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u8);
        u8 arg1;
    };
    static_assert(sizeof(Command) == 0x10, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1de0 symbol=Play_1403B1DE0 status=matched name=__RT_MT_IssueQueuedCall_Global<void,void (__cdecl*)(TextureAsset * __ptr64,float),TextureAsset * __ptr64,float> subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1DE0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(TextureAsset*, float);
        TextureAsset* arg1;
        float arg2;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1e10 symbol=Play_1403B1E10 status=matched name=sub_1403b1e10 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1E10(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, float, float, float);
        void* arg1;
        float arg2;
        float arg3;
        float arg4;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1e40 symbol=Play_1403B1E40 status=matched name=sub_1403b1e40 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1E40(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u16);
        void* arg1;
        u16 arg2;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1e70 symbol=Play_1403B1E70 status=matched name=sub_1403b1e70 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1E70(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u16, void*);
        void* arg1;
        u16 arg2;
        void* arg3;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1ea0 symbol=Play_1403B1EA0 status=matched name=sub_1403b1ea0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1EA0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u16, u32);
        void* arg1;
        u16 arg2;
        u32 arg3;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1ed0 symbol=Play_1403B1ED0 status=matched name=sub_1403b1ed0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1ED0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u16, float);
        void* arg1;
        u16 arg2;
        float arg3;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1f00 symbol=Play_1403B1F00 status=matched name=sub_1403b1f00 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1F00(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u16, float, float);
        void* arg1;
        u16 arg2;
        float arg3;
        float arg4;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1f30 symbol=Play_1403B1F30 status=matched name=sub_1403b1f30 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1F30(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u16, float, float, float);
        void* arg1;
        u16 arg2;
        float arg3;
        float arg4;
        float arg5;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1f70 symbol=Play_1403B1F70 status=matched name=sub_1403b1f70 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1F70(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u16, float, float, float, float);
        void* arg1;
        u16 arg2;
        float arg3;
        float arg4;
        float arg5;
        float arg6;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1fc0 symbol=Play_1403B1FC0 status=matched name=sub_1403b1fc0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1FC0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u16, const float*);
        void* arg1;
        u16 arg2;
        float matrix[16];
    };
    static_assert(sizeof(Command) == 0x58, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->matrix);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b1ff0 symbol=Play_1403B1FF0 status=matched name=sub_1403b1ff0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B1FF0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u8*, void*, u32);
        int offset;
        u8* base;
        void* arg2;
        u32 arg3;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->base + cmd->offset, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1403b5220 symbol=Play_1403B5220 status=matched name=sub_1403b5220 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Play_1403B5220(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, void*);
        void* arg1;
        void* arg2;
        void* arg3;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3);
    reader->readOffset += sizeof(Command);
}
