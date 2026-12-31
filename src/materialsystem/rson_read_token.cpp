#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <stdarg.h>

namespace
{
struct Parser
{
    const char* cursor;
    const char* tokenStart;
    byte reserved[48];
    u32 flags;
};

struct Token
{
    u32 type;
    u32 reserved;
    char text[248];
};

extern "C" bool RSON_ReadUnquotedStr_M2(Parser*, Token*, const char*);
extern "C" u64* __local_stdio_printf_options_1401B5A00();
extern "C" int __stdio_common_vsprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);
}

struct RsonFormat { const char* text; };

// @decomp va=0x140443880 symbol=ReadTokenOrReportError_140443880 status=cleaned name=sub_140443880 subsys=rendering
extern "C" DECOMP_NOINLINE bool ReadTokenOrReportError_140443880(Parser* parser, Token* token, const char* cursor, RsonFormat format, ...)
{
    if (parser->flags & 0x100)
        return RSON_ReadUnquotedStr_M2(parser, token, cursor);
    const char* printable = format.text;
    va_list arguments;
    va_start(arguments, format);
    va_list copy = PointerOps::ThroughSimd(arguments);
    char* message = PointerOps::ThroughCarry(token->text);
    token->type = 0;
    __stdio_common_vsprintf_1411ABF48(*__local_stdio_printf_options_1401B5A00() | 1, message, sizeof(token->text), printable, nullptr, copy);
    va_end(arguments);
    return false;
}
