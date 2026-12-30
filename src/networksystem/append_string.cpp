#include "tier0/platform.h"
#include <stdarg.h>

namespace
{
struct Buffer
{
    byte pad00[0x1598];
    u32 used;
    char data[0x2008];
};
struct Context
{
    byte pad00[0x18];
    Buffer* buffer;
};
extern "C" int Format_1402292C0(char*, size_t, const char*, va_list);
}

// @decomp va=0x1402fb460 symbol=Network_AppendString status=cleaned subsys=network
extern "C" DECOMP_NOINLINE const char* Network_AppendString(Context* ctx, const char* format, ...)
{
    Buffer* buffer = ctx->buffer;
    u32 remaining = 0x2008 - buffer->used;
    char* dst = buffer->data + buffer->used;
    if (remaining <= 1)
        return "***";
    va_list args;
    va_start(args, format);
    u32 length = Format_1402292C0(dst, remaining, format, args);
    va_end(args);
    if (length >= remaining)
        return "***";
    buffer->used += length + 1;
    return dst;
}
