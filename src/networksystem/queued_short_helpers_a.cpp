// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"
#include <intrin.h>

namespace QueuedPlayback
{
struct QueuedVector { float x, y, z; };
struct Matrix { float m[3][4]; };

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

// @decomp va=0x140337d80 symbol=IssueQueuedCall_140337D80 status=cleaned name=sub_140337d80 subsys=network
extern "C" DECOMP_NOINLINE void IssueQueuedCall_140337D80(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(const QueuedVector&, float, u32, u32, u32, bool);
        QueuedVector arg0;
        float arg1;
        u32 arg2;
        u32 arg3;
        u32 arg4;
        bool arg5;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2, command->arg3, command->arg4, command->arg5);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x140337dc0 symbol=IssueQueuedCall_140337DC0 status=cleaned name=sub_140337dc0 subsys=network
extern "C" DECOMP_NOINLINE void IssueQueuedCall_140337DC0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(const Matrix&, const QueuedVector&, const QueuedVector&, u32, bool);
        Matrix arg0;
        QueuedVector arg1;
        QueuedVector arg2;
        u32 arg3;
        bool arg4;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2, command->arg3, command->arg4);
    buffer->readOffset += sizeof(Command);
}

// @decomp va=0x140337e00 symbol=IssueQueuedCall_140337E00 status=cleaned name=sub_140337e00 subsys=network
extern "C" DECOMP_NOINLINE void IssueQueuedCall_140337E00(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(const QueuedVector&, const QueuedVector&, u32, bool);
        QueuedVector arg0;
        QueuedVector arg1;
        u32 arg2;
        bool arg3;
    };
    auto* command = Current<Command>(buffer);
    command->execute(command->arg0, command->arg1, command->arg2, command->arg3);
    buffer->readOffset += sizeof(Command);
}
