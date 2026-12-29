// Source Engine vscript (codecs/miles): Miles_ParseScoped implementation.
#include <new>
#include "tier0/platform.h"


namespace
{
struct Parser
{
    u8 reserved[0x250];
    int allocator;
    u32* scopes;
    u32 count, capacity;
};
extern "C" u32* Resize_14108D990(u32*, u32, u32, int);
extern "C" void* Parse_141070DE0(Parser*);
extern "C" void* Emit_141070D00(Parser*, void*, bool);
}

// @decomp va=0x141070f60 symbol=Miles_ParseScoped_141070F60 status=cleaned name=Miles_ParseScoped subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* Miles_ParseScoped_141070F60(Parser* self)
{
    if (self->capacity <= self->count)
    {
        u32 capacity = self->count * 2 ? self->count * 2 : 4;
        self->scopes = Resize_14108D990(self->scopes, self->capacity * 4, capacity * 4, self->allocator);
        self->capacity = capacity;
    }
    new (&self->scopes[self->count++]) u32(0);
    void* expr = Parse_141070DE0(self);
    void* result = Emit_141070D00(self, expr, false);
    --self->count;
    return result;
}
