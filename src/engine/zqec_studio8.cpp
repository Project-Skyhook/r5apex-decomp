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
extern "C" byte g_Context_1641E4330[];
extern "C" void ReadCommand_140458C00(CommandBuffer *);

struct StudioVector
{
    float x, y, z;

    FORCEINLINE void Set(const StudioVector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

extern "C" void Execute_1404505F0(void *, int, u16, void *, const StudioVector&, const StudioVector&, const StudioVector&, void *, float, int);

// @decomp va=0x140458590 symbol=QueueStudioCommand_140458590 status=matched name=CStudioRenderContext::vfunc_33 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_140458590(void *, int index, u16 handle, void *object,
    const StudioVector& a, const StudioVector& b, const StudioVector& c, void *data, float scale, int flags)
{
    if (!IsQueued_14C1DF2F8())
    {
        Execute_1404505F0(g_Context_1641E4330, index, handle, object, a, b, c, data, scale, flags);
        return;
    }

    struct Command
    {
        decltype(&Execute_1404505F0) execute;
        void *context;
        int index;
        u16 handle;
        void *object;
        StudioVector a, b, c;
        void *data;
        float scale;
        int flags;
    };
    StudioVector vc = c;
    StudioVector vb = b;
    StudioVector va = a;
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_140458C00, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = Execute_1404505F0;
    cmd->context = g_Context_1641E4330;
    cmd->index = index;
    cmd->handle = handle;
    cmd->object = object;
    cmd->a.Set(va);
    cmd->b.Set(vb);
    cmd->c.Set(vc);
    cmd->data = data;
    cmd->scale = scale;
    cmd->flags = flags;
    EndCommand_14C1DF328(sizeof(Command));
}
