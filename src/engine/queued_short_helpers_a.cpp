// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"
#include <intrin.h>

namespace QueuedPlayback
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
    u32 readOffset;
};

template<class Command>
static FORCEINLINE Command* Current(CommandBuffer* buffer)
{
    u64 address;
    _addcarry_u64(0, buffer->readOffset, reinterpret_cast<u64>(buffer->data), &address);
    return reinterpret_cast<Command*>(address);
}
}

using namespace QueuedPlayback;

// @decomp va=0x1401e9c20 symbol=IssueQueuedCall_1401E9C20 status=cleaned name=sub_1401e9c20 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_1401E9C20(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u64, u64);
        u64 arg0;
        u64 arg1;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x140223eb0 symbol=IssueQueuedCall_140223EB0 status=cleaned name=sub_140223eb0 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_140223EB0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(s32);
        s32 arg0;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x140223ed0 symbol=IssueQueuedCall_140223ED0 status=cleaned name=sub_140223ed0 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_140223ED0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u64, s32);
        u64 arg0;
        s32 arg1;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x14026aa50 symbol=IssueQueuedCall_14026AA50 status=cleaned name=__RT_MT_IssueQueuedCall_Global<void,void (__cdecl*)(void)> subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_14026AA50(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)();
    };
    auto* command = Current<Command>(buffer);
    command->execute();
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x14026aa90 symbol=IssueQueuedCall_14026AA90 status=cleaned name=sub_14026aa90 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_14026AA90(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(s32, s32, s32);
        s32 arg0;
        s32 arg1;
        s32 arg2;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x14026aac0 symbol=IssueQueuedCall_14026AAC0 status=cleaned name=sub_14026aac0 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_14026AAC0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u64, s32, u64);
        u64 arg0;
        s32 arg1;
        u64 arg2;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x14026aaf0 symbol=IssueQueuedCall_14026AAF0 status=cleaned name=sub_14026aaf0 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_14026AAF0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u64, u64, s32, s32);
        u64 arg0;
        u64 arg1;
        s32 arg2;
        s32 arg3;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2, command->arg3);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x14026ab20 symbol=IssueQueuedCall_14026AB20 status=cleaned name=sub_14026ab20 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_14026AB20(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u64, s32, s32);
        u64 arg0;
        s32 arg1;
        s32 arg2;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x14029fc10 symbol=IssueQueuedCall_14029FC10 status=cleaned name=sub_14029fc10 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_14029FC10(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u16);
        u16 arg0;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x14029fc30 symbol=IssueQueuedCall_14029FC30 status=cleaned name=sub_14029fc30 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_14029FC30(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u8, u64, s32);
        u8 arg0;
        u64 arg1;
        s32 arg2;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x1402a0310 symbol=IssueQueuedCall_1402A0310 status=cleaned name=sub_1402a0310 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_1402A0310(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u64, s32, u64, s32);
        u64 arg0;
        s32 arg1;
        u64 arg2;
        s32 arg3;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2, command->arg3);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x1402a0340 symbol=IssueQueuedCall_1402A0340 status=cleaned name=sub_1402a0340 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_1402A0340(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u64, u64, s32);
        u64 arg0;
        u64 arg1;
        s32 arg2;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x1402a0370 symbol=IssueQueuedCall_1402A0370 status=cleaned name=sub_1402a0370 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_1402A0370(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(u64);
        u64 arg0;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x1402a08e0 symbol=IssueQueuedCall_1402A08E0 status=cleaned name=sub_1402a08e0 subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_1402A08E0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(s32, u64, s32);
        s32 arg0;
        u64 arg1;
        s32 arg2;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x1402a1120 symbol=IssueQueuedCall_1402A1120 status=cleaned name=__RT_MT_IssueQueuedCall_Global<void,void (__cdecl*)(int,int,bool,bool),int,int,bool,bool> subsys=engine_core
extern "C" DECOMP_NOINLINE void IssueQueuedCall_1402A1120(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(s32, s32, bool, bool);
        s32 arg0;
        s32 arg1;
        bool arg2;
        bool arg3;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2, command->arg3);
    buffer->readOffset += sizeof(Command);
}
