// Queued render command buffer global playback dispatchers
#include "tier0/platform.h"
#include <intrin.h>

namespace QueuedRender
{
struct CommandBuffer;
struct Vector3 { float x, y, z; };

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

// @decomp va=0x140458bc0 symbol=Play_140458BC0 status=cleaned name=MatQueue_PlayGlobal_PtrPtrU32PtrU32 subsys=engine_core
extern "C" DECOMP_NOINLINE void Play_140458BC0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, u32, void*, u32);
        void* arg1;
        void* arg2;
        u32 arg3;
        void* arg4;
        u32 arg5;
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x14054c420 symbol=Play_14054C420 status=cleaned name=MatQueue_PlayGlobal_FVecFVecU32F32 subsys=physics
extern "C" DECOMP_NOINLINE void Play_14054C420(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(const float*, const float*, u32, float);
        float arg1[4];
        float arg2[4];
        u32 arg3;
        float arg4;
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x14054c450 symbol=Play_14054C450 status=cleaned name=MatQueue_PlayGlobal_U32PtrU32F32 subsys=physics
extern "C" DECOMP_NOINLINE void Play_14054C450(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, void*, u32, float);
        u32 arg1;
        void* arg2;
        u32 arg3;
        float arg4;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x14054c480 symbol=Play_14054C480 status=cleaned name=MatQueue_PlayGlobal_PtrU32U32U32U32F32 subsys=physics
extern "C" DECOMP_NOINLINE void Play_14054C480(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, u32, u32, u32, float);
        void* arg1;
        u32 arg2;
        u32 arg3;
        u32 arg4;
        u32 arg5;
        float arg6;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x1406b4580 symbol=Play_1406B4580 status=cleaned name=MatQueue_PlayGlobal_U16U8 subsys=client_entities
extern "C" DECOMP_NOINLINE void Play_1406B4580(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u16, u8);
        u16 arg1;
        u8 arg2;
    };
    static_assert(sizeof(Command) == 0x10, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x14084a890 symbol=Play_14084A890 status=cleaned name=MatQueue_PlayGlobal_PtrVec3 subsys=client_entities
extern "C" DECOMP_NOINLINE void Play_14084A890(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, Vector3);
        void* arg1;
        Vector3 arg2;
    };
    static_assert(sizeof(Command) == 0x20, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x140aa89f0 symbol=Play_140AA89F0 status=cleaned name=MatQueue_PlayGlobal_PtrPtrU32Ptr subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Play_140AA89F0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, void*, u32, void*);
        void* arg1;
        void* arg2;
        u32 arg3;
        void* arg4;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x140b06a00 symbol=Play_140B06A00 status=cleaned name=MatQueue_PlayGlobal_U32U32U32U8 subsys=particles
extern "C" DECOMP_NOINLINE void Play_140B06A00(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u32, u32, u32, u8);
        u32 arg1;
        u32 arg2;
        u32 arg3;
        u8 arg4;
    };
    static_assert(sizeof(Command) == 0x18, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x140b06a30 symbol=Play_140B06A30 status=cleaned name=MatQueue_PlayGlobal_PtrU32PtrU32U32 subsys=particles
extern "C" DECOMP_NOINLINE void Play_140B06A30(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, void*, u32, u32);
        void* arg1;
        u32 arg2;
        void* arg3;
        u32 arg4;
        u32 arg5;
    };
    static_assert(sizeof(Command) == 0x28, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x140b06a70 symbol=Play_140B06A70 status=cleaned name=MatQueue_PlayGlobal_PtrU32PtrU32U32Ptr subsys=particles
extern "C" DECOMP_NOINLINE void Play_140B06A70(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(void*, u32, void*, u32, u32, void*);
        void* arg1;
        u32 arg2;
        void* arg3;
        u32 arg4;
        u32 arg5;
        void* arg6;
    };
    static_assert(sizeof(Command) == 0x30, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->arg1, cmd->arg2, cmd->arg3, cmd->arg4, cmd->arg5, cmd->arg6);
    reader->readOffset += sizeof(Command);
}
