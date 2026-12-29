// Source Engine vscript (codecs/miles): Miles_ParseCallArguments implementation.
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"


namespace
{
struct Parser
{
    int state, token;
    void* arena;
    u8 reserved[16];
    u8 lexer[1];
};
struct Node
{
    u8 reserved[40];
    int kind, op;
    Node* children[1];
};

extern "C" Node* NewNode_141087610(void*, int, int);
extern "C" int NextToken_14108B7B0(void*);
extern "C" Node* ParseExpression_141070DE0(Parser*);
extern "C" const char* CurrentName_141069130(Parser*, char*);
extern "C" const char* TokenName_141069040(Parser*, int, char*);
extern "C" const char UnexpectedToken_1415B6818[];
extern "C" __declspec(noreturn) void Error_141068FB0(Parser*, const char*, ...);

extern "C" const char MissingArgument_1415B7A30[], TooManyArguments_1415B7A50[];

static FORCEINLINE void Expect(Parser* parser, int token)
{
    if (parser->token != token)
    {
        char actual[128], expected[128];
        Error_141068FB0(parser, UnexpectedToken_1415B6818,
                        TokenName_141069040(parser, token, expected),
                        CurrentName_141069130(parser, actual));
    }
    parser->token = NextToken_14108B7B0(parser->lexer);
}
}

// @decomp va=0x141074320 symbol=Miles_ParseCallArguments_141074320 status=cleaned name=Miles_ParseCallArguments subsys=audio_and_miles
extern "C" __declspec(noinline) Node* Miles_ParseCallArguments_141074320(Parser* parser, Node* function)
{
    Node* arguments[256];
    int count = 0;
    _addcarry_u64(0, u64(parser), 0, (u64*)&parser);
    while (parser->token != ')')
    {
        if (count >= 256)
            Error_141068FB0(parser, TooManyArguments_1415B7A50);
        arguments[count++] = ParseExpression_141070DE0(parser);
        if (parser->token != ',')
            break;
        parser->token = NextToken_14108B7B0(parser->lexer);
        if (parser->token == ')')
            Error_141068FB0(parser, MissingArgument_1415B7A30);
    }
    Node* node = NewNode_141087610(parser->arena, 24, count + 1);
    Expect(parser, ')');
    node->children[0] = function;
    for (int i = 0; i < count; ++i)
        node->children[i + 1] = arguments[i];
    return node;
}
