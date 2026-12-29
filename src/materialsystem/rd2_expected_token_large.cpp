// Source Engine materialsystem: ExpectedToken implementation.
#include "tier0/platform.h"

#include <string.h>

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
            while (*parser->cursor)
                ++parser->cursor;
        }
    }
    return false;
}
extern "C" void Format_140330E00(char*, const char*, ...);
extern "C" void Format_1403F4910(char*, const char*, ...);
}

// @decomp va=0x140444710 symbol=ExpectedToken_140444710 status=cleaned name=ExpectedToken subsys=rendering
extern "C" DECOMP_NOINLINE bool ExpectedToken_140444710(Input* input, const char* expected)
{
    char message[1024], found[64];
    unsigned length = static_cast<unsigned>(input->end - input->begin);
    if (length < sizeof(found))
    {
        memcpy(found, input->begin, length);
        found[length] = 0;
    }
    if (length + 1 <= sizeof(found))
        Format_140330E00(message, "Expected %s, but found %s.\n", expected, found);
    else
        Format_140330E00(message, "Expected %s, but didn't find it.\n", expected);
    return Report(input->parser, message);
}
