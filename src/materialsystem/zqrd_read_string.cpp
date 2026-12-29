// Rendering: parses and allocates an owned string from a span.
#include "tier0/platform.h"

#include <intrin.h>
#include <string.h>

namespace
{
struct Allocator
{
    void* (*Allocate)(Allocator*, size_t, size_t);
    void (*Free)(Allocator*, void*);
};

struct Parser
{
    byte reserved[32];
    Allocator* allocator;
};

struct Span
{
    byte reserved[4];
    u32 end;
    byte padding[8];
    u32 begin;
};

struct TextHeader
{
    Allocator* allocator;
    long references;
    u32 length;
};

extern "C" bool ReadStringSpan_140445D10(Parser*, const Span*, char*);
}

// @decomp va=0x140446060 symbol=ReadOwnedString_140446060 status=cleaned name=ReadOwnedString subsys=rendering
extern "C" DECOMP_NOINLINE char** ReadOwnedString_140446060(char** out, Parser* parser, const Span* span)
{
    const size_t length = static_cast<u32>(span->end - span->begin);
    Allocator* allocator = parser->allocator;
    *out = nullptr;
    auto* header = static_cast<TextHeader*>(allocator->Allocate(allocator, length + sizeof(TextHeader) + 1, 8));
    char* text = reinterpret_cast<char*>(header + 1);
    header->allocator = allocator;
    header->references = 1;
    header->length = static_cast<u32>(length);
    *out = text;
    if (!ReadStringSpan_140445D10(parser, span, text))
    {
        if (!*out)
            return out;
        header = reinterpret_cast<TextHeader*>(*out) - 1;
        if (_InterlockedExchangeAdd(&header->references, -1) == 1)
            header->allocator->Free(header->allocator, header);
        *out = nullptr;
    }
    else
    {
        text = *out;
        reinterpret_cast<TextHeader*>(text)[-1].length = static_cast<u32>(strlen(text));
    }
    return out;
}
