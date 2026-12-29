// Removes a Squirrel debugger breakpoint or sends an XML error if not found.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Tree
{
    void* head;
    size_t count;
};
struct Server
{
    byte pad[0xa0c];
    int depth;
    byte padA10[0x48];
    Tree points;
    byte padA68[0xf14 - 0xa68];
    char buffer[1024];
    unsigned used;
};
extern "C" const char g_CRLF_141334918[3];
extern "C" void** Find_140B29930(Tree*, void**, const void*);
extern "C" void** Erase_140B29A10(Tree*, void**, void*);
extern "C" bool SQDbgServer_BlockingSend(Server*, const char*, int);
extern "C" void StartElement_140B29370(Server*, const char*);
extern "C" void SetAttribute_140B294A0(Server*, const char*, const char*);
extern "C" void SQDbgServer_EndElem_140B296E0(Server*, const char*);

static FORCEINLINE bool Flush(Server* self)
{
    if (self->used)
    {
        if (!SQDbgServer_BlockingSend(self, self->buffer, self->used))
            return false;
        self->used = 0;
    }
    return true;
}

template<size_t N>
static FORCEINLINE void Write(Server* self, const char (&text)[N])
{
    const unsigned length = N - 1;
    if (self->used + length > sizeof(self->buffer))
    {
        if (!Flush(self))
            return;
        if (self->used + length > sizeof(self->buffer))
        {
            SQDbgServer_BlockingSend(self, text, length);
            return;
        }
    }
    memcpy(self->buffer + self->used, text, length);
    self->used += length;
}
}

// @decomp va=0x140b286b0 symbol=RemoveBreakpoint_140B286B0 status=cleaned name=RemoveBreakpoint subsys=particles
extern "C" DECOMP_NOINLINE void RemoveBreakpoint_140B286B0(Server* self, const void* key)
{
    void* item;
    Find_140B29930(&self->points, &item, key);
    if (item == self->points.head)
    {
        self->depth = -1;
        Write(self, "<?xml version='1.0' encoding='utf-8'?>");
        StartElement_140B29370(self, "error");
        SetAttribute_140B294A0(self, "desc", "the breakpoint doesn't exist");
        SQDbgServer_EndElem_140B296E0(self, "error");
        Write(self, g_CRLF_141334918);
        Flush(self);
    }
    else
        Erase_140B29A10(&self->points, &item, item);
}
