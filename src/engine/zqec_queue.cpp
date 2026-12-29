// Engine studio render context: queues commands onto the render command buffer.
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
extern "C" void ReadCommand_140458BC0(CommandBuffer *);
extern "C" void Execute_1401B3280(void *, int);
extern "C" void Execute_140450BE0(void *, void *, int, void *, int);
extern "C" byte g_Context_1641E4330[];

// @decomp va=0x140458520 symbol=QueueStudioCommand_140458520 status=cleaned name=CStudioRenderContext::vfunc_32 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_140458520(void *, int index)
{
    if (IsQueued_14C1DF2F8())
    {
        struct Command
        {
            void (*execute)(void *, int);
            void *context;
            int index, pad;
        };
        CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_140223ED0, sizeof(Command), 7);
        Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
        memset(cmd, 0, sizeof(*cmd));
        cmd->execute = Execute_1401B3280;
        cmd->context = g_Context_1641E4330;
        cmd->index = index;
        EndCommand_14C1DF328(sizeof(Command));
    }
}

// @decomp va=0x140458430 symbol=QueueStudioCommand_140458430 status=cleaned name=CStudioRenderContext::vfunc_26 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_140458430(void *, void *a, int i, void *b, int j)
{
    struct Command
    {
        void (*execute)(void *, void *, int, void *, int);
        void *context;
        void *a;
        int i, pad;
        void *b;
        int j, pad2;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_140458BC0, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = Execute_140450BE0;
    cmd->context = g_Context_1641E4330;
    cmd->a = a;
    cmd->i = i;
    cmd->b = b;
    cmd->j = j;
    EndCommand_14C1DF328(sizeof(Command));
}

extern "C" void ExecuteObjectCommand_140458C70(CommandBuffer *);
extern "C" void Execute_1404510A0(void *, int, void *, void *, void *, int, int);

// @decomp va=0x140458780 symbol=QueueStudioCommand_140458780 status=cleaned name=CStudioRenderContext::vfunc_34 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_140458780(void *, int index, void *a, void *b, void *c, int first, int count)
{
    if (!IsQueued_14C1DF2F8())
    {
        Execute_1404510A0(g_Context_1641E4330, index, a, b, c, first, count);
        return;
    }

    struct Command
    {
        void (*execute)(void *, int, void *, void *, void *, int, int);
        void *context;
        int index;
        void *a, *b, *c;
        int first, count;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ExecuteObjectCommand_140458C70, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = Execute_1404510A0;
    cmd->context = g_Context_1641E4330;
    cmd->index = index;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    cmd->first = first;
    cmd->count = count;
    EndCommand_14C1DF328(sizeof(Command));
}

extern "C" void ReadCommand_1402A0370(CommandBuffer *);
extern "C" void Execute_14044FC50(void *);

// @decomp va=0x1404584c0 symbol=QueueStudioCommand_1404584C0 status=cleaned name=CStudioRenderContext::vfunc_31 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_1404584C0(void *)
{
    if (!IsQueued_14C1DF2F8())
    {
        Execute_14044FC50(g_Context_1641E4330);
        return;
    }

    struct Command
    {
        void (*execute)(void *);
        void *context;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_1402A0370, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    cmd->execute = Execute_14044FC50;
    cmd->context = g_Context_1641E4330;
    EndCommand_14C1DF328(sizeof(Command));
}
