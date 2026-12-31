#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Token
{
    u32 location;
    byte padding[10];
    s16 type;
};

struct Parser
{
    Token* token;
    const char* path;
    const char* text;
    byte padding[8];
    int errors;
};

extern "C" const char* RSON_ReportErrorLocation(const char*, const char*, u32);
extern "C" const char* FormatRsonError_140437C30(const char*, ...);
extern "C" void RSONLogWarning_1401EAF50(int, const char*, ...);
extern "C" byte g_WarnEnabled_14D403A2B;

static FORCEINLINE bool ReportIntegerError(Parser* parser, const char* format)
{
    const char* location = RSON_ReportErrorLocation(parser->path, parser->text, parser->token->location);
    const char* message = FormatRsonError_140437C30(format, location);
    Token* token = *reinterpret_cast<Token* volatile*>(&parser->token);
    const int invalid = _mm_cvtsi128_si32(_mm_cvtsi32_si128(-1));
    ++parser->errors;
    if (g_WarnEnabled_14D403A2B)
    {
        token->type = static_cast<s16>(invalid);
        RSONLogWarning_1401EAF50(5, "%s\n", message);
    }
    else
        token->type = static_cast<s16>(invalid);
    return false;
}
}

// @decomp va=0x140445410 symbol=ReportIntegerOverflow_140445410 status=cleaned name=sub_140445410 subsys=rendering
extern "C" DECOMP_NOINLINE bool ReportIntegerOverflow_140445410(Parser* parser)
{
    return ReportIntegerError(parser, "Integer overflow at %s.");
}

// @decomp va=0x140445470 symbol=ReportBadHexInteger_140445470 status=cleaned name=sub_140445470 subsys=rendering
extern "C" DECOMP_NOINLINE bool ReportBadHexInteger_140445470(Parser* parser)
{
    return ReportIntegerError(parser, "Bad hexadecimal int constant at %s.");
}
