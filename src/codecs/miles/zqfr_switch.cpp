// Parse a switch statement with case and default sections.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Parser
{
    int state, token;
    u8* arena;
    u8 reserved[16];
    u8 lexer[0x18];
    int line, column;
    u8 gap[8];
    const char* text;
    u8 pad[0x340];
    struct VM { u8 pad[0x60]; u8* shared; }* vm;
};

struct Node
{
    int type, location;
    u8 reserved[40];
    Node* children[1];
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

static FORCEINLINE void LeaveScope(u8* arena)
{
    int index = (*reinterpret_cast<int*>(arena + 0x1904))--;
    *reinterpret_cast<int*>(arena + 0x1800) = reinterpret_cast<int*>(arena + 0x1800)[index];
    *reinterpret_cast<int*>(arena + 0x3e10) = reinterpret_cast<int*>(arena + 0x1880)[index];
}

extern "C" Node* Read_141070BD0(Parser*, Node*(*)(Parser*));
extern "C" void Directive_1410791A0(Parser*);
extern "C" void EnterScope_1410884A0(void*);
extern "C" Node* Statements_14106FA90(Parser*);
extern "C" void Report_141084F60(void*, const char*, ...);
extern "C" const char TooManyScopes_1415B9A50[], TooManyCases_1415B7A70[];

static FORCEINLINE void EnterScope(u8* arena)
{
    auto& depth = *reinterpret_cast<int*>(arena + 0x1904);
    if (depth >= 32)
        Report_141084F60(arena, TooManyScopes_1415B9A50);
    reinterpret_cast<int*>(arena + 0x1804)[depth] = *reinterpret_cast<int*>(arena + 0x1800);
    reinterpret_cast<int*>(arena + 0x1884)[depth] = *reinterpret_cast<int*>(arena + 0x3e10);
    ++depth;
}

static FORCEINLINE void Directives(Parser* parser)
{
    int token = parser->token;
    while (token >= 0x160 && token <= 0x164)
    {
        Directive_1410791A0(parser);
        token = parser->token;
    }
}
}

// @decomp va=0x141075890 symbol=ParseSwitch_141075890 status=cleaned name=ParseSwitch subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* ParseSwitch_141075890(Parser* input)
{
    // Keep the parser address in a separate local across lexer calls.
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(input), 0, &address);
    Parser* parser = reinterpret_cast<Parser*>(address);
    int location = parser->line | (parser->column << 22);
    parser->token = NextToken_14108B7B0(parser->lexer);
    Expect(parser, '(');
    Node* nodes[256];
    nodes[0] = Read_141070BD0(parser, ParseExpression_141070DE0);
    int count = 1;
    Expect(parser, ')');
    EnterScope_1410884A0(parser->arena);
    Expect(parser, '{');
    Directives(parser);
    while (parser->token == 0x12c)
    {
        parser->token = NextToken_14108B7B0(parser->lexer);
        if (count >= 256)
            Error_141068FB0(parser, TooManyCases_1415B7A70);
        Node* arm = NewNode_141087610(parser->arena, 0x29, 2);
        nodes[count] = arm;
        arm->children[0] = ParseExpression_141070DE0(parser);
        Expect(parser, ':');
        EnterScope(parser->arena);
        arm->children[1] = Statements_14106FA90(parser);
        ++count;
        LeaveScope(parser->arena);
        Directives(parser);
    }
    if (parser->token == 0x12d)
    {
        parser->token = NextToken_14108B7B0(parser->lexer);
        if (count >= 256)
            Error_141068FB0(parser, TooManyCases_1415B7A70);
        Node* arm = NewNode_141087610(parser->arena, 0x2a, 1);
        nodes[count] = arm;
        Expect(parser, ':');
        EnterScope_1410884A0(parser->arena);
        arm->children[0] = Statements_14106FA90(parser);
        ++count;
        LeaveScope(parser->arena);
    }
    Expect(parser, '}');
    LeaveScope(parser->arena);
    Node* result = NewNode_141087610(parser->arena, 0x28, count);
    result->location = location;
    for (int i = 0; i < count; ++i)
        result->children[i] = nodes[i];
    return result;
}
