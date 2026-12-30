// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Parser
{
    const char* cursor;
    byte reserved[56];
    unsigned flags;
    byte state[28];
    int errors;
    int stopped;
};

struct Input
{
    const char* end;
    const char* begin;
    Parser* parser;
};

struct Token
{
    unsigned kind, length;
    char text[248];
};

static FORCEINLINE bool Report(Parser* parser, const char*)
{
    if (!parser->stopped)
    {
        ++parser->errors;
        if (parser->flags & 16)
        {
            parser->stopped = 1;
            if (*parser->cursor)
                do { ++parser->cursor; } while (*parser->cursor);
        }
    }
    return false;
}
extern "C" char* FormatString_1024_1403F4910(char*, const char*, ...);
}

// @decomp va=0x140444620 symbol=TokenError_140444620 status=cleaned name=TokenError subsys=rendering
extern "C" DECOMP_NOINLINE bool TokenError_140444620(Input* input, const Token* token)
{
    unsigned kind = token->kind;
    switch (kind)
    {
    default:
        return Report(input->parser, "Unexpected token");
    case 1:
        return Report(input->parser, "Unexpected end of file");
    case 0:
        break;
    }
    char message[1024];
    FormatString_1024_1403F4910(message, "%s\n", token->text);
    return Report(input->parser, message);
}
