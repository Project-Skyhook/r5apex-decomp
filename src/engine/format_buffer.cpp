#include "tier0/platform.h"
#include <stdarg.h>

struct FormatBuffer;
using ResetFormatBuffer = void (*)(FormatBuffer*);
struct FormatBuffer
{
    ResetFormatBuffer* methods;
    bool allowTruncate;
    char text[0x800];
    size_t length;
};

extern "C" ResetFormatBuffer g_FormatBufferMethods_14132B858[];
extern "C" void FormatBounded_1401FD7E0(char*, s64, bool, const char*, va_list);
struct FormatText { const char* text; };

// @decomp va=0x140269040 symbol=FmtBuf800_Ctor status=cleaned name=FmtBuf800_Ctor subsys=engine_core
extern "C" DECOMP_NOINLINE FormatBuffer* FmtBuf800_Ctor(FormatBuffer* self, FormatText format, ...)
{
    const char* pattern = format.text;
    va_list args;
    va_start(args, format);
    self->methods = g_FormatBufferMethods_14132B858;
    g_FormatBufferMethods_14132B858[0](self);
    FormatBounded_1401FD7E0(self->text, sizeof(self->text), self->allowTruncate, pattern, args);
    size_t length = static_cast<size_t>(-1);
    do
    {
        ++length;
    }
    while (self->text[length] != 0);
    self->length = length;
    va_end(args);
    return self;
}
