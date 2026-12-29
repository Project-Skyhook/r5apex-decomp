// Source Engine networksystem: parses delta-encoded client event payloads from net buffers.
#include "tier0/platform.h"
#include <string.h>

namespace EventDelta
{
struct Reader
{
    const char* name;
    bool overflow;
    s64 bits, bytes;
    unsigned word;
    int available;
    const byte* current;
    const byte* end;
    const byte* start;
};

struct FieldIterator
{
    Reader* reader;
    bool finished;
    int previous;
};

struct Property
{
    int type;
    int offset;
};

struct RecvTable;
struct Decoder
{
    byte pad[0x18];
    void** sendProps;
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

struct Context
{
    byte pad[56];
    Property* prop;
    int reserved;
    int object, element;
    byte* base;
    byte* data;
    void* sendProp;
    Reader* reader;
};

struct TypeFunctions
{
    void* reserved[2];
    void (*decode)(Context*);
    void* reserved2;
    void (*decodeZero)(Context*);
    void* reserved3;
};

extern "C" void Seek_140479E60(Reader*, int);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void BindChildTables_140214170(Binding*, int, RecvTable*, byte*);
extern "C" int NextField_140214680(FieldIterator*);
extern "C" TypeFunctions g_TypeFunctions_141716FE0[];
}
using namespace EventDelta;

// @decomp va=0x1402c2ca0 symbol=CL_ParseEventDelta_1402C2CA0 status=cleaned name=CL_ParseEventDelta subsys=network
extern "C" DECOMP_NOINLINE void CL_ParseEventDelta_1402C2CA0(const byte* raw, byte* destination, RecvTable* table, int size)
{
    Reader reader;
    reader.name = "CL_ParseEventDelta->fromBuf";
    s64 length = size;
    reader.bits = length * 8;
    reader.end = raw + size;
    reader.start = raw;
    reader.current = raw;
    reader.bytes = length;
    reader.overflow = false;
    if (raw)
        Seek_140479E60(&reader, 0);

    Decoder* decoder = table->decoder;
    if (!decoder)
        Error_140464C60("RecvTable_DecodeZeros: table '%s' missing a decoder.", table->name);

    Binding bindings[318];
    memset(bindings, 0, sizeof(bindings));
    BindChildTables_140214170(bindings, -1, table, destination);
    Context ctx;
    for (int i = 0; i < decoder->count; ++i)
    {
        Property* prop = decoder->props[i];
        byte* base = bindings[decoder->tables[i]->index].address;
        ctx.base = base;
        ctx.data = base + prop->offset;
        ctx.prop = prop;
        ctx.sendProp = decoder->sendProps[i];
        ctx.reader = nullptr;
        ctx.object = -1;
        ctx.element = 0;
        g_TypeFunctions_141716FE0[prop->type].decodeZero(&ctx);
    }

    decoder = table->decoder;
    memset(bindings, 0, sizeof(bindings));
    BindChildTables_140214170(bindings, -1, table, destination);
    FieldIterator fields;
    fields.reader = &reader;
    fields.finished = false;
    fields.previous = -1;
    ctx.reader = &reader;
    ctx.object = -1;
    ctx.element = 0;
    for (int i = NextField_140214680(&fields); i != 0xffff; i = NextField_140214680(&fields))
    {
        Property* prop = decoder->props[i];
        byte* base = bindings[decoder->tables[i]->index].address;
        ctx.base = base;
        ctx.data = base + prop->offset;
        ctx.prop = prop;
        ctx.sendProp = decoder->sendProps[i];
        g_TypeFunctions_141716FE0[prop->type].decode(&ctx);
    }
}
