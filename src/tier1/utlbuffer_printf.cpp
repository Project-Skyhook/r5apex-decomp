#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Buffer
{
    byte* volatile data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
};
}
#include <intrin.h>
#include <stdarg.h>

extern "C" u64* COM_GetPrintMessageBuffer();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);
extern "C" char* FindChar_14119E744(char*, int);
extern "C" void Put_14047EC90(Buffer*, const void*, ptrdiff_t);
extern "C" void PutTabs_1401C7E70(Buffer*);

static FORCEINLINE byte LastByte(Buffer* b)
{
    ptrdiff_t pos = b->put - b->offset;
    _ReadBarrier();
    return (pos + b->data)[-1];
}

// @decomp va=0x14047eea0 symbol=Printf_14047EEA0 status=cleaned name=CUtlBuffer::Printf subsys=engine_core
extern "C" DECOMP_NOINLINE void Printf_14047EEA0(Buffer* b, const char* fmt, ...)
{
    char text[2048];
    va_list args;
    va_start(args, fmt);
    const char* format = fmt;
    auto arguments = args;
    const auto options = *COM_GetPrintMessageBuffer() | 1;
    int result = Vsnprintf_1411ABF48(options, text, sizeof(text), format, nullptr, arguments);
    int written = result < 0 ? -1 : result;
    va_end(args);
    if (unsigned(written) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;

    char* start = text;
    if (!(b->flags & 1))
    {
        Put_14047EC90(b, text, strlen(text) + 1);
        return;
    }
    if (!(b->flags & 16) && b->tabs > 0)
    {
        if (b->put && LastByte(b) == '\n')
            PutTabs_1401C7E70(b);
        while (char* end = FindChar_14119E744(start, '\n'))
        {
            Put_14047EC90(b, start, int(end - start) + 1);
            start = end + 1;
            if (!*start)
                break;
            PutTabs_1401C7E70(b);
        }
    }
    size_t n = strlen(start);
    if (n)
        Put_14047EC90(b, start, n);
}
