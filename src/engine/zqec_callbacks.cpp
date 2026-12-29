// Engine core: queues studio render context callbacks onto the render command buffer.
#include "tier0/platform.h"
#include <string.h>

struct CommandBuffer
{
    void *pad;
    byte *data;
    u32 writePosition;
};

extern "C" int (*IsQueued_14C1DF2F8)();
extern "C" CommandBuffer *(*BeginCommand_14C1DF318)(void (*)(CommandBuffer *), u32, u32);
extern "C" void (*EndCommand_14C1DF328)(u32);
extern "C" void ReadCommand_140223ED0(CommandBuffer *);
extern "C" void ReadCommand_1402A08E0(CommandBuffer *);
extern "C" void ReadCommand_14026AA90(CommandBuffer *);
extern "C" void ReadCommand_1402A0370(CommandBuffer *);
extern "C" void Execute_14022BEE0(int, int, int);
extern "C" void Execute_1401B3280(void *);
extern "C" byte g_Context_1641E4330[];
extern "C" void (*FinishCommand_14C1DF348)(u32);

// @decomp va=0x140457960 symbol=QueueStudioCommand_140457960 status=cleaned name=CStudioRenderContext::vfunc_8 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_140457960(void *)
{
    if (IsQueued_14C1DF2F8())
    {
        struct Command
        {
            void (*execute)(void *);
            void *context;
        };
        CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_1402A0370, sizeof(Command), 7);
        Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
        cmd->execute = Execute_1401B3280;
        cmd->context = g_Context_1641E4330;
        EndCommand_14C1DF328(sizeof(Command));
    }
}

// @decomp va=0x14029a910 symbol=QueueCallback_14029A910 status=cleaned name=QueueCallback subsys=engine_core
extern "C" NOINLINE void QueueCallback_14029A910(void (*callback)(void *, int), void *data, int index)
{
    struct Command
    {
        void (*execute)(void *, int);
        void *data;
        int index;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_140223ED0, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = callback;
    cmd->data = data;
    cmd->index = index;
    EndCommand_14C1DF328(sizeof(Command));
}

// @decomp va=0x14029f170 symbol=QueueCallback_14029F170 status=cleaned name=QueueCallbackWithData subsys=engine_core
extern "C" NOINLINE void QueueCallback_14029F170(void (*callback)(int, void *, int), int index, void *data)
{
    struct Command
    {
        void (*execute)(int, void *, int);
        int index;
        void *data;
        int flags;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_1402A08E0, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = callback;
    cmd->index = index;
    cmd->data = data;
    cmd->flags = 0;
    FinishCommand_14C1DF348(sizeof(Command));
}

// @decomp va=0x140269b00 symbol=QueueTriple_140269B00 status=cleaned name=QueueTriple subsys=engine_core
extern "C" NOINLINE void QueueTriple_140269B00(void *, int a, int b, int c)
{
    struct Command
    {
        void (*execute)(int, int, int);
        int a, b, c;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_14026AA90, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = Execute_14022BEE0;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    EndCommand_14C1DF328(sizeof(Command));
}
