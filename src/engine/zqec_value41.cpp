#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Stream { const char* cursor; char* output; const char* start; };
struct Reader { byte pad[48]; int error; size_t offset; };
struct Value { u64 data; union { u64 bits; struct { u32 count; u16 high; u16 type; }; }; };
struct Stack { void* allocator; void* owner; Value* begin; Value* top; Value* end; };
struct Document { byte pad[32]; Stack stack; };
}
extern "C" void Grow_1401F33A0(Stack*);
extern "C" void ParseString_1401F20F0(Reader*, Stream*, Document*, bool);
extern "C" void ParseObject_1401F2390(Reader*, Stream*, Document*);
extern "C" void ParseArray_1401F2620(Reader*, Stream*, Document*);
extern "C" void ParseNumber_1401F2810(Reader*, Stream*, Document*);
extern "C" bool PushBool_1401F31A0(Document*, bool);

static FORCEINLINE bool Consume(Stream* src, const char*& cur, char c)
{
    if (*cur != c)
        return false;
    src->cursor = ++cur;
    return true;
}

static FORCEINLINE void Error(Reader* reader, int code, size_t offset)
{
    reader->error = code;
    _WriteBarrier();
    reader->offset = offset;
}

// @decomp va=0x1401f1ec0 symbol=ParseValue_1401F1EC0 status=matched name=sub_1401f1ec0 subsys=engine_core
extern "C" void ParseValue_1401F1EC0(Reader* reader, Stream* src, Document* doc)
{
    switch (*src->cursor)
    {
    case 'n':
    {
        const char* cur = ++src->cursor;
        if (Consume(src, cur, 'u') && Consume(src, cur, 'l') && Consume(src, cur, 'l'))
        {
            Stack& stack = doc->stack;
            if (stack.top + 1 > stack.end)
                Grow_1401F33A0(&stack);
            Value* value = stack.top++;
            memset(value, 0, sizeof(*value));
            value->type = 0;
        }
        else
            Error(reader, 3, cur - src->start);
        break;
    }
    case 't':
    {
        const char* cur = ++src->cursor;
        if (Consume(src, cur, 'r') && Consume(src, cur, 'u') && Consume(src, cur, 'e'))
        {
            if (!PushBool_1401F31A0(doc, true))
                Error(reader, 16, src->cursor - src->start);
        }
        else
            Error(reader, 3, cur - src->start);
        break;
    }
    case 'f':
    {
        const char* cur = ++src->cursor;
        if (Consume(src, cur, 'a') && Consume(src, cur, 'l') && Consume(src, cur, 's') && Consume(src, cur, 'e'))
        {
            if (!PushBool_1401F31A0(doc, false))
                Error(reader, 16, src->cursor - src->start);
        }
        else
            Error(reader, 3, cur - src->start);
        break;
    }
    case '"': ParseString_1401F20F0(reader, src, doc, false); break;
    case '{': ParseObject_1401F2390(reader, src, doc); break;
    case '[': ParseArray_1401F2620(reader, src, doc); break;
    default: ParseNumber_1401F2810(reader, src, doc); break;
    }
}
