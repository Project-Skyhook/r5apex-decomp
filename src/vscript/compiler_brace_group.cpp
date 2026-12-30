#include "tier0/platform.h"

namespace
{
struct Parser
{
    int state;
    int token;
    u8 padding[0x18];
    u8 lexer[1];
};
struct Node;
extern "C" int NextToken_14108B7B0(void*);
extern "C" Node* ParseDelimited_141074450(Parser*, int, int, int);
extern "C" const char* SQCompiler_CurrentTokenName(Parser*, char*);
extern "C" const char* SQCompiler_TokenIdToName(Parser*, int, char*);
extern "C" __declspec(noreturn) void SQCompiler_Error(Parser*, const char*, ...);
}

static FORCEINLINE void ExpectedBrace(Parser* parser)
{
    char actual[128];
    char expected[128];
    SQCompiler_Error(parser, "expected %s, found %s", SQCompiler_TokenIdToName(parser, '{', expected), SQCompiler_CurrentTokenName(parser, actual));
}

// @decomp va=0x1410778f0 symbol=SQCompiler_ParseBraceGroup_1410778F0 status=cleaned name=SQCompiler::ParseBraceGroup subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* SQCompiler_ParseBraceGroup_1410778F0(Parser* parser)
{
    if (parser->token == '{')
    {
        parser->token = NextToken_14108B7B0(parser->lexer);
        return ParseDelimited_141074450(parser, 10, ';', '}');
    }

    ExpectedBrace(parser);
}
