// Engine core: enqueues a flagged callback onto the queued render command buffer.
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
extern "C" void ReadCommand_14029FC30(CommandBuffer *);

// @decomp va=0x14029a890 symbol=QueueCallback_14029A890 status=cleaned name=QueueCallbackWithFlag subsys=engine_core
extern "C" NOINLINE void QueueCallback_14029A890(void (*callback)(byte, void *, int), byte flag, void *data, int index)
{
    struct Command
    {
        void (*execute)(byte, void *, int);
        byte flag;
        void *data;
        int index;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_14029FC30, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = callback;
    cmd->flag = flag;
    cmd->data = data;
    cmd->index = index;
    EndCommand_14C1DF328(sizeof(Command));
}
