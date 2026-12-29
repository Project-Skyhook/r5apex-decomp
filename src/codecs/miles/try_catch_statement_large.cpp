// Source Engine codecs/miles script compiler: parses try/catch exception statements.
#include "tier0/platform.h"


namespace
{
struct Parser
{
    int state, token;
    u8* arena;
    u8 reserved[16];
    u8 lexer[0x18];
    int line, column;
    u8 pad[8];
    const char* text;
    u8 gap[0x340];
    struct VM { u8 reserved[0x60]; u8* shared; }* vm;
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

struct Name { u64 tag, object; };
struct Identifier { Name name; int line, column; };
extern "C" Node* Statement_14106FC50(Parser*);
extern "C" Name* Intern_141086AA0(void*, Name*, const char*, int);
extern "C" int Declare_141088040(void*, Identifier*, void*, int);
extern "C" const char ExpectedName_1415B6830[];
}

// @decomp va=0x141077500 symbol=Miles_ParseTryCatch_141077500 status=cleaned name=Miles_ParseTryCatch subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseTryCatch_141077500(Parser* parser)
{
    Node* node = NewNode_141087610(parser->arena, 0x2c, 3);
    parser->token = NextToken_14108B7B0(parser->lexer);
    node->first = Statement_14106FC50(parser);
    Expect(parser, 0x126);
    Expect(parser, '(');
    node->second = NewNode_141087610(parser->arena, 0xe, 0);
    if (parser->token != 0x102 && parser->token != 0x136)
    {
        char actual[128];
        Error_141068FB0(parser, ExpectedName_1415B6830, CurrentName_141069130(parser, actual));
    }

    Identifier id;
    id.name = *Intern_141086AA0(parser->arena, &id.name, parser->text, -1);
    id.line = parser->line;
    id.column = parser->column;
    parser->token = NextToken_14108B7B0(parser->lexer);
    node->second->kind = Declare_141088040(parser->arena, &id,
                                      *reinterpret_cast<void**>(parser->vm->shared + 0x4008), 0);
    Expect(parser, ')');
    node->third = Statement_14106FC50(parser);
    return node;
}
