// Source Engine codecs/miles script compiler: parses unary and binary call expressions.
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
    Node* first;
    Node* second;
};

extern "C" Node* NewNode_141087610(void*, int, int);
extern "C" int NextToken_14108B7B0(void*);
extern "C" Node* ParseExpression_141070DE0(Parser*);
extern "C" const char* CurrentName_141069130(Parser*, char*);
extern "C" const char* TokenName_141069040(Parser*, int, char*);
extern "C" const char UnexpectedToken_1415B6818[];
extern "C" __declspec(noreturn) void Error_141068FB0(Parser*, const char*, ...);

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

// @decomp va=0x141077980 symbol=Miles_ParseUnaryCall_141077980 status=cleaned name=Miles_ParseUnaryCall subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseUnaryCall_141077980(Parser* parser, int kind)
{
    Node* node = NewNode_141087610(parser->arena, 3, 1);
    node->kind = kind;
    node->op = 0;
    parser->token = NextToken_14108B7B0(parser->lexer);
    Expect(parser, '(');
    node->first = ParseExpression_141070DE0(parser);
    Expect(parser, ')');
    return node;
}

// @decomp va=0x141077a80 symbol=Miles_ParseBinaryCall_141077A80 status=cleaned name=Miles_ParseBinaryCall subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseBinaryCall_141077A80(Parser* parser, int kind)
{
    Node* node = NewNode_141087610(parser->arena, 3, 2);
    node->kind = kind;
    node->op = 0;
    parser->token = NextToken_14108B7B0(parser->lexer);
    Expect(parser, '(');
    node->first = ParseExpression_141070DE0(parser);
    Expect(parser, ',');
    node->second = ParseExpression_141070DE0(parser);
    Expect(parser, ')');
    return node;
}
