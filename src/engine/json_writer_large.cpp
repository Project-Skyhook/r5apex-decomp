// Source Engine: Streaming JSON writer methods for opening objects and emitting int64/int32 values.

#include "tier0/platform.h"

namespace
{
struct Stream
{
    char* begin;
    char* end;
    char* cursor;

    FORCEINLINE void put(char c)
    {
        if (cursor < end)
        {
            *cursor = c;
            ++cursor;
        }
    }
};
struct Level
{
    u64 count;
    bool array;
};
struct Stack
{
    void* allocator;
    void* owner;
    Level* begin;
    Level* top;
    Level* end;
};
struct Writer
{
    Stream* out;
    Stack stack;
    u64 reserved;
    int precision;
    bool root;

    FORCEINLINE void prefix()
    {
        if (stack.top != stack.begin)
        {
            Level* level = stack.top - 1;
            if (level->count)
            {
                if (level->array)
                    out->put(',');
                else
                    out->put((level->count & 1) == 0 ? ',' : ':');
            }
            ++level->count;
        }
        else
            root = true;
    }
};
}

extern "C" void Grow_1401F33A0(Stack*);
extern "C" char* WriteU64_1401F36E0(u64, char*);
extern "C" char* WriteU32_1401F3490(u32, char*);

// @decomp va=0x1401f5a20 symbol=JsonWriter_StartObject status=cleaned name=JsonWriter_StartObject subsys=engine_core
extern "C" DECOMP_NOINLINE bool JsonWriter_StartObject(Writer* self)
{
    self->prefix();
    Stack& stack = self->stack;
    if (stack.top + 1 > stack.end)
        Grow_1401F33A0(&stack);
    Level* level = stack.top++;
    level->count = 0;
    level->array = false;
    self->out->put('{');
    return true;
}

// @decomp va=0x1401f5ae0 symbol=JsonWriter_Int64 status=cleaned name=JsonWriter_Int64 subsys=engine_core
extern "C" DECOMP_NOINLINE bool JsonWriter_Int64(Writer* self, s64 value)
{
    self->prefix();
    char buffer[21];
    char* p = buffer;
    u64 magnitude = u64(value);
    if (value < 0)
    {
        *p++ = '-';
        magnitude = ~magnitude + 1;
    }
    char* end = WriteU64_1401F36E0(magnitude, p);
    for (char* q = buffer; q != end; ++q)
        self->out->put(*q);
    return true;
}

// @decomp va=0x1401f5bd0 symbol=JsonWriter_Int32 status=cleaned name=JsonWriter_Int32 subsys=engine_core
extern "C" DECOMP_NOINLINE bool JsonWriter_Int32(Writer* self, s32 value)
{
    self->prefix();
    char buffer[11];
    char* p = buffer;
    u32 magnitude = u32(value);
    if (value < 0)
    {
        *p++ = '-';
        magnitude = ~magnitude + 1;
    }
    char* end = WriteU32_1401F3490(magnitude, p);
    for (char* q = buffer; q != end; ++q)
        self->out->put(*q);
    return true;
}
