// Source Engine codecs/miles script compiler: parses conditional 'if' statements.
#include "tier0/platform.h"


namespace
{
struct Parser
{
    int state, token;
    u8* arena;
    u8 reserved[16];
    u8 lexer[1];
};
struct Node
{
    u8 reserved[40];
    int kind, op;
    Node* first;
    Node* second;
    Node* third;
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

extern "C" Node* ParseWith_141070BD0(Parser*, Node* (*)(Parser*));
extern "C" Node* Statement_14106FC50(Parser*);
extern "C" void EndStatement_1410694C0(Parser*);
extern "C" void EnterScope_1410884A0(void*);
extern "C" Node Empty_1423CAF48;

static FORCEINLINE void LeaveScope(u8* arena)
{
    int index = (*reinterpret_cast<int*>(arena + 0x1904))--;
    *reinterpret_cast<int*>(arena + 0x1800) = reinterpret_cast<int*>(arena + 0x1800)[index];
    *reinterpret_cast<int*>(arena + 0x3e10) = reinterpret_cast<int*>(arena + 0x1880)[index];
}
}

// @decomp va=0x141074ea0 symbol=Miles_ParseIf_141074EA0 status=cleaned name=Miles_ParseIf subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseIf_141074EA0(Parser* parser)
{
    Node* node = NewNode_141087610(parser->arena, 0x21, 3);
    parser->token = NextToken_14108B7B0(parser->lexer);
    Expect(parser, '(');
    node->first = ParseWith_141070BD0(parser, ParseExpression_141070DE0);
    Expect(parser, ')');
    EnterScope_1410884A0(parser->arena);
    node->second = Statement_14106FC50(parser);
    LeaveScope(parser->arena);

    if (parser->token != '}' && parser->token != 0x111)
        EndStatement_1410694C0(parser);
    if (parser->token == 0x111)
    {
        parser->token = NextToken_14108B7B0(parser->lexer);
        EnterScope_1410884A0(parser->arena);
        node->third = Statement_14106FC50(parser);
        EndStatement_1410694C0(parser);
        LeaveScope(parser->arena);
    }
    else
        node->third = &Empty_1423CAF48;
    return node;
}
