// @decomp-flags /EHsc /fp:precise
// Miles string formatting and Squirrel statement terminator helper

#include "tier0/platform.h"
#include <stdarg.h>

extern s32 Miles_Vsnprintf(char* dst, u64 size, const char* fmt, va_list ap);
extern void Miles_ClampUtf8Str(char* dst, s32 len);
extern s32 SQLexer_Lex(void* lexer);
extern void SQCompiler_HandlePreproc(void* comp);
__declspec(noreturn) extern void SQCompiler_Error(void* comp, const char* msg);

// Formats a printf-style message into a 1024-byte buffer, truncating safely on overflow.
// @decomp va=0x14105ce00 symbol=Miles_Format1024 status=cleaned name=Miles_Format1024 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE char* Miles_Format1024(char* buf, const char* fmt, ...)
{
    va_list ap;
    buf[0] = '\0';
    va_start(ap, fmt);
    s32 n = Miles_Vsnprintf(buf, 0x400, fmt, ap);
    if (n < 0 || static_cast<u64>(n) >= 0x400)
    {
        buf[0x3FF] = '\0';
        Miles_ClampUtf8Str(buf, 0x3FF);
    }
    return buf;
}

struct SQCompiler
{
    u32 _f00;         // +0x00
    s32 _tok;         // +0x04
    void* _fs;        // +0x08
    u8 _pad10[0x10];
    u8 _lexer[0x10];  // +0x20
    s32 _prevNewline; // +0x30
};

// Consumes an optional semicolon (and any following preprocessor directives) or
// requires a preceding newline / EOF / closing brace to terminate a statement.
// @decomp va=0x1410694c0 symbol=SQCompiler_ExpectEndOfStmt status=cleaned name=SQCompiler::ExpectEndOfStmt subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQCompiler_ExpectEndOfStmt(SQCompiler* self)
{
    s32 tok = self->_tok;
    if (tok == ';')
    {
        self->_tok = SQLexer_Lex(self->_lexer);
        while (self->_tok >= 0x160 && self->_tok <= 0x164)
            SQCompiler_HandlePreproc(self);
    }
    else if (self->_prevNewline == 0 && tok != 0 && tok != '}')
    {
        SQCompiler_Error(self, "end of statement expected (; or lf)");
    }
}
