// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Stream { const char* cursor; char* output; const char* start; };
struct Reader { byte pad[48]; int error; size_t offset; };
struct Value { u64 data; union { u64 bits; struct { u32 count; u16 high; u16 type; }; }; };
struct Stack { void* allocator; void* owner; Value* begin; Value* top; Value* end; };
struct Document { byte pad[32]; Stack stack; };
}
extern "C" void Grow_1401F33A0(Stack*);
extern "C" void ParseValue_1401F1EC0(Reader*, Stream*, Document*);
extern "C" bool FrameStack_Push32(Document*, unsigned);

extern "C" void ParseString_1401F20F0(Reader*, Stream*, Document*, bool);

static FORCEINLINE void SkipSpace(Stream& src)
{
    struct Local
    {
        Stream copy;
        Stream& original;
        ~Local() { original = copy; }
    } local = {src, src};
    Stream& copy = local.copy;
    while (*copy.cursor == ' ' || *copy.cursor == '\r' || *copy.cursor == '\n' || *copy.cursor == '\t')
        ++copy.cursor;
}

static DECOMP_NOINLINE void SkipSpace_1401F1E70(Reader*, Stream* src)
{
    SkipSpace(*src);
}

// @decomp va=0x1401f2390 symbol=ParseObject_1401F2390 status=matched name=sub_1401f2390 subsys=engine_core
extern "C" void ParseObject_1401F2390(Reader* reader, Stream* src, Document* doc)
{
    ++src->cursor;
    Stack& stack = doc->stack;
    if (stack.top + 1 > stack.end)
        Grow_1401F33A0(&stack);
    Value* value = stack.top++;
    memset(value, 0, sizeof(*value));
    value->type = 3;
    SkipSpace(*src);
    if (reader->error)
        return;
    if (*src->cursor == '}')
    {
        ++src->cursor;
        Value& result = stack.top[-1];
        result.type = 3;
        result.bits &= 0xffff000000000000ull;
        result.data = 0;
        return;
    }
    unsigned count = 0;
    for (;;)
    {
        if (reader->error)
            return;
        if (*src->cursor != '"')
        {
            size_t offset = src->cursor - src->start;
            reader->error = 4;
            reader->offset = offset;
            return;
        }
        ParseString_1401F20F0(reader, src, doc, true);
        if (reader->error)
            return;
        SkipSpace(*src);
        if (reader->error)
            return;
        if (*src->cursor != ':')
        {
            size_t offset = src->cursor - src->start;
            reader->error = 5;
            reader->offset = offset;
            return;
        }
        ++src->cursor;
        SkipSpace(*src);
        if (reader->error)
            return;
        ParseValue_1401F1EC0(reader, src, doc);
        if (reader->error)
            return;
        SkipSpace(*src);
        if (reader->error)
            return;
        ++count;
        char delim = *src->cursor;
        if (delim == ',')
        {
            ++src->cursor;
            SkipSpace_1401F1E70(reader, src);
        }
        else if (delim != '}')
        {
            size_t offset = src->cursor - src->start;
            reader->error = 6;
            reader->offset = offset;
            return;
        }
        else
        {
            ++src->cursor;
            if (!FrameStack_Push32(doc, count))
            {
                size_t offset = src->cursor - src->start;
                reader->error = 16;
                reader->offset = offset;
            }
            return;
        }
    }
}
