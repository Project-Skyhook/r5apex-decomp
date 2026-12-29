// Engine core: queued render command buffer dispatchers.
#include "tier0/platform.h"

namespace
{
struct CommandStream
{
    void *pad;
    byte *data;
    u32 writePosition, readPosition;
};

struct AlignedCommand
{
    void (*execute)(void *, const void *, const void *, void *, int);
    void *context;
    byte data[0x70], params[0x150];
    void *object;
    int flags;
};

struct DataCommand
{
    void (*execute)(void *, const void *, int, void *, int, int);
    void *context;
    byte data[0x150];
    int index;
    void *object;
    int first, count;
};

struct VectorCommand
{
    void (*execute)(void *, int, u16, void *, const float *, const float *, const float *, void *, float, int);
    void *context;
    int index;
    u16 handle;
    void *object;
    float a[3], b[3], c[3];
    void *user;
    float scale;
    int flags;
};

struct ObjectCommand
{
    void (*execute)(void *, int, void *, void *, void *, int, int);
    void *context;
    int index;
    void *a, *b, *c;
    int first, count;
};
}

// @decomp va=0x140458b70 symbol=ExecuteDataCommand_140458B70 status=cleaned name=ExecuteDataCommand subsys=engine_core
extern "C" NOINLINE void ExecuteDataCommand_140458B70(CommandStream *stream)
{
    DataCommand *cmd = reinterpret_cast<DataCommand *>(stream->data + stream->readPosition);
    cmd->execute(cmd->context, cmd->data, cmd->index, cmd->object, cmd->first, cmd->count);
    stream->readPosition += sizeof(*cmd);
}

// @decomp va=0x140458c00 symbol=ExecuteVectorCommand_140458C00 status=cleaned name=ExecuteVectorCommand subsys=engine_core
extern "C" NOINLINE void ExecuteVectorCommand_140458C00(CommandStream *stream)
{
    VectorCommand *cmd = reinterpret_cast<VectorCommand *>(stream->data + stream->readPosition);
    cmd->execute(cmd->context, cmd->index, cmd->handle, cmd->object, cmd->a, cmd->b, cmd->c,
                 cmd->user, cmd->scale, cmd->flags);
    stream->readPosition += sizeof(*cmd);
}

// @decomp va=0x140458c70 symbol=ExecuteObjectCommand_140458C70 status=cleaned name=ExecuteObjectCommand subsys=engine_core
extern "C" NOINLINE void ExecuteObjectCommand_140458C70(CommandStream *stream)
{
    ObjectCommand *cmd = reinterpret_cast<ObjectCommand *>(stream->data + stream->readPosition);
    cmd->execute(cmd->context, cmd->index, cmd->a, cmd->b, cmd->c, cmd->first, cmd->count);
    stream->readPosition += sizeof(*cmd);
}

// @decomp va=0x140458b10 symbol=ExecuteAlignedCommand_140458B10 status=cleaned name=ExecuteAlignedCommand subsys=engine_core
extern "C" NOINLINE void ExecuteAlignedCommand_140458B10(CommandStream *stream)
{
    byte *data = stream->data + stream->readPosition;
    size_t padding = -reinterpret_cast<uintp>(data) & 15;
    AlignedCommand *cmd = reinterpret_cast<AlignedCommand *>(data + padding);
    cmd->execute(cmd->context, cmd->data, cmd->params, cmd->object, cmd->flags);
    stream->readPosition += padding + sizeof(*cmd);
}
