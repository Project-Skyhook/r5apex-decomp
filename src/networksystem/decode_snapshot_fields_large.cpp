// Source Engine networksystem: decodes entity snapshot delta fields via RecvTable decoders.
#include "tier0/platform.h"
#include <string.h>

namespace SnapshotDelta
{
struct SendProp
{
    int type, flags;
    byte pad[16];
    SendProp* element;
};

struct Property
{
    int type, offset, indirect;
    byte pad[8];
    int flags;
    byte reserved[32];
    Property* element;
    byte pad2[24];
    int stride;
};

struct RecvTable;
struct Decoder
{
    byte pad[0x18];
    SendProp** sendProps;
    byte reserved[0x4080 - 0x20];
    Property** props;
    byte pad2[16];
    int count;
    RecvTable** tables;
};

struct RecvTable
{
    int index;
    byte pad[0x4bc];
    Decoder* decoder;
    const char* name;
};

struct Binding
{
    bool active;
    byte* address;
    RecvTable* table;
};

struct State
{
    byte pad[48];
    int tick;
};

struct Stream
{
    byte* data;
    unsigned size, position;

    int First()
    {
        unsigned at = position;
        position += 2;
        return *reinterpret_cast<unsigned short*>(data + at);
    }

    unsigned short Next()
    {
        unsigned short index = *reinterpret_cast<unsigned short*>(data + position);
        position += 2;
        return index;
    }
};

struct Variant
{
    int integer;
    byte value[12];
    int type;
    byte reserved[4];
};

struct Context
{
    Variant initial;
    byte pad[8];
    Variant decoded;
    Property* prop;
    int element, object, tick;
    byte* base;
    byte* data;
    SendProp* sendProp;
    void* reader;
};

struct TypeFunctions
{
    void* reserved;
    void (*proxy)(Context*);
    void* other[4];
};

struct Entity;
struct EntityMethods
{
    void* pad[8];
    void (*notify)(Entity*, int);
    void* pad2[7];
    byte** (*buffers)(Entity*);
    void* pad3[2];
    byte* (*address)(Entity*);
};

struct Entity
{
    EntityMethods* methods;
};

extern "C" void Error_140464C60(const char*, ...);
extern "C" void BindChildTables_140214170(Binding*, int, RecvTable*, byte*);
extern "C" TypeFunctions g_TypeFunctions_141716FE0[];
extern "C" void Skip_1402BC4F0(Stream*, int, SendProp*);
extern "C" void Read_14021B0E0(Stream*, Variant*, bool, int);
extern "C" unsigned g_ArraysDecoded_14B37773C;
}
using namespace SnapshotDelta;

// @decomp va=0x1402bcad0 symbol=DecodeSnapshotFields_1402BCAD0 status=cleaned name=DecodeSnapshotFields subsys=network
extern "C" DECOMP_NOINLINE int DecodeSnapshotFields_1402BCAD0(State* state, Stream* stream, RecvTable* table, int object,
    Entity* entity, void*, void*, int bufferIndex, int mask, bool notify, int flags, bool skip)
{
    byte* destination = entity->methods->address(entity);
    Decoder* decoder = table->decoder;
    if (!decoder)
        Error_140464C60("RecvTable_Decode: table '%s' missing a decoder.", table->name);

    Binding bindings[318];
    memset(bindings, 0, sizeof(bindings));
    BindChildTables_140214170(bindings, object, table, destination);
    int count = decoder->count;
    Context ctx;
    ctx.tick = state->tick;
    ctx.reader = nullptr;
    ctx.object = object;
    byte** buffers = entity->methods->buffers(entity);
    byte* buffer;
    switch (bufferIndex)
    {
    case 0: buffer = buffers[1]; break;
    case 1: buffer = buffers[2]; break;
    case 2: buffer = buffers[0]; break;
    default: buffer = nullptr; break;
    }

    int processed = 0;
    for (int i = stream->First(); i < count; i = stream->Next())
    {
        Property* prop = decoder->props[i];
        SendProp* send = decoder->sendProps[i];
        int buffered = prop->flags & 16;
        if (!buffered)
        {
            if (mask && !(mask & prop->flags))
            {
                Skip_1402BC4F0(stream, i, send);
                continue;
            }
            if ((prop->flags & 2) && skip)
            {
                Skip_1402BC4F0(stream, i, send);
                continue;
            }
        }
        if (notify && processed == 0)
            entity->methods->notify(entity, flags);

        int type = prop->type;
        RecvTable* owner = decoder->tables[i];
        ctx.initial.type = type;
        ctx.decoded.type = type;
        Read_14021B0E0(stream, &ctx.decoded, true, send->flags);
        ctx.base = bindings[owner->index].address;
        ctx.element = 0;
        if (buffered)
        {
            byte* address = buffer;
            if (prop->indirect)
                address = *reinterpret_cast<byte**>(buffer + prop->indirect);
            ctx.data = address + prop->offset;
        }
        else
            ctx.data = ctx.base + prop->offset;
        ctx.prop = prop;
        ctx.sendProp = send;
        g_TypeFunctions_141716FE0[type].proxy(&ctx);
        ++processed;
        if (type == 5)
        {
            Context child;
            int n = ctx.decoded.integer;
            int stride = prop->stride;
            child.base = ctx.base;
            child.prop = ctx.prop;
            child.sendProp = ctx.sendProp;
            child.reader = ctx.reader;
            child.object = ctx.object;
            child.element = ctx.element;
            child.tick = ctx.tick;
            child.data = ctx.data;
            Property* element = prop->element;
            SendProp* inner = send->element;
            child.initial.type = child.decoded.type = inner->type;
            child.prop = element;
            child.sendProp = inner;
            child.data += element->offset;
            int elemType = element->type;
            for (int j = 0; j < n; ++j)
            {
                Read_14021B0E0(stream, &child.decoded, true, inner->flags);
                child.element = j;
                g_TypeFunctions_141716FE0[elemType].proxy(&child);
                child.data += stride;
                ++processed;
            }
        }
        ++g_ArraysDecoded_14B37773C;
    }
    return processed;
}
