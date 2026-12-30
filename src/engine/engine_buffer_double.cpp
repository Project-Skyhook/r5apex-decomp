#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Entry
{
    double number;
    union
    {
        u64 flags;
        struct { byte reserved[6]; u16 type; };
    };
};
struct Buffer
{
    byte reserved[0x18];
    Entry* cursor;
    Entry* end;
};
struct Writer
{
    byte reserved[0x20];
    Buffer buffer;
};
extern "C" void Grow_1401F33A0(Buffer*);
}

// @decomp va=0x1401f3140 symbol=EngineBuffer_WriteDouble status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineBuffer_WriteDouble(Writer* self, double value)
{
    Buffer* buffer = &self->buffer;
    if (buffer->cursor + 1 > buffer->end)
        Grow_1401F33A0(buffer);
    Entry* entry = buffer->cursor++;
    memset(entry, 0, sizeof(Entry));
    entry->type = 0x216;
    entry->number = value;
    return true;
}
