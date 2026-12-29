// Source Engine codecs/miles script compiler: parses typed variable and parameter declarations.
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
    u8 gap[0x33a];
    bool flag, strict, typed;
    struct VM { u8 reserved[0x60]; u8* shared; }* vm;
};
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

struct Record { u8 bytes[16]; };
struct Type;
extern "C" Type* ReadType_14106C9A0(Parser*, Record**, int*, int, bool, bool, bool);
extern "C" Type* Resolve_140B351F0(void*, Type*);
extern "C" Name* Intern_141086AA0(void*, Name*, const char*, int);
extern "C" const char ExpectedName_1415B6830[];
extern "C" const char ExpectedType_1415B7470[];
extern "C" void ParseTyped_141076820(Parser*, Type*, int, int, bool);
extern "C" void ParseNamed_141076E20(Parser*, int, bool);
extern "C" void ParseFunction_141077D40(Parser*, Identifier*, Type*, int, void*);
extern "C" void ReadName_141069310(Parser*);
extern "C" void ParseDefinition_14106D9B0(Parser*, int, int, bool);
extern "C" void ParseVariable_14106C170(Parser*, Type*, int, bool);
}

// @decomp va=0x141076200 symbol=Miles_ParseDeclaration_141076200 status=cleaned name=Miles_ParseDeclaration subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ParseDeclaration_141076200(Parser* parser)
{
    int token = parser->token;
    if (token == 0x143 || token == 0x144)
        parser->token = NextToken_14108B7B0(parser->lexer);

    Record records[64];
    Record* cursor = records;
    int available = 64;
    Type* raw = ReadType_14106C9A0(parser, &cursor, &available, 0, false, true, true);
    Type* type = !raw ? nullptr : Resolve_140B351F0(parser->vm->shared, raw);
    if (token == 0x144)
    {
        if (!type)
            type = *reinterpret_cast<Type**>(parser->vm->shared + 0x4008);
        ParseTyped_141076820(parser, type, 0, 0, true);
    }
    else if (token == 0x143)
        ParseNamed_141076E20(parser, 0, true);
    else if (parser->token == 0x11d)
    {
        if (!type)
        {
            if (parser->strict)
            {
                char actual[128];
                Error_141068FB0(parser, ExpectedType_1415B7470, CurrentName_141069130(parser, actual));
            }
            parser->typed = false;
            type = *reinterpret_cast<Type**>(parser->vm->shared + 0x4008);
        }
        parser->flag = false;
        parser->token = NextToken_14108B7B0(parser->lexer);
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
        Expect(parser, '(');
        ParseFunction_141077D40(parser, &id, type, 0, 0);
    }
    else if (parser->token == 0x174)
    {
        parser->token = NextToken_14108B7B0(parser->lexer);
        ReadName_141069310(parser);
        ParseDefinition_14106D9B0(parser, 0, 0, true);
    }
    else
    {
        if (!type)
        {
            char actual[128];
            Error_141068FB0(parser, ExpectedType_1415B7470, CurrentName_141069130(parser, actual));
        }
        ParseVariable_14106C170(parser, type, 0, true);
    }
}
