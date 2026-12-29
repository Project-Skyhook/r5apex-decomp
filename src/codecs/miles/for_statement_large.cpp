// Source Engine codecs/miles script compiler: parses 'for' loop statements.
#include "tier0/platform.h"


namespace
{
struct Parser
{
    int state, token;
    u8* arena;
    u8 reserved[16];
    u8 lexer[0x36b];
    bool strict, typed;
    struct VM { u8 pad[0x60]; u8* shared; }* vm;
};
struct Node
{
    int type;
    u8 reserved[36];
    int kind, op;
    Node* first;
    Node* second;
    Node* third;
    Node* fourth;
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
struct Type { int kind, pad, tag; };
struct Record { u8 bytes[16]; };
extern "C" Type* ReadType_14106C9A0(Parser*, Record**, int*, int, bool, bool, bool);
extern "C" Type* Resolve_140B351F0(void*, Type*);
extern "C" Node* ParseDecl_141074B70(Parser*, Type*);
extern "C" Node* ParseScoped_141070F60(Parser*);
extern "C" const char RequiresType_1415B70A0[];
extern "C" void EnterScope_1410884A0(void*);
extern "C" Node Empty_1423CAF48;

static FORCEINLINE void LeaveScope(u8* arena)
{
    int index = (*reinterpret_cast<int*>(arena + 0x1904))--;
    *reinterpret_cast<int*>(arena + 0x1800) = reinterpret_cast<int*>(arena + 0x1800)[index];
    *reinterpret_cast<int*>(arena + 0x3e10) = reinterpret_cast<int*>(arena + 0x1880)[index];
}
}

// @decomp va=0x141075080 symbol=Miles_ParseFor_141075080 status=cleaned name=Miles_ParseFor subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseFor_141075080(Parser* parser)
{
    Node* node = NewNode_141087610(parser->arena, 0x24, 4);
    parser->token = NextToken_14108B7B0(parser->lexer);
    EnterScope_1410884A0(parser->arena);
    Expect(parser, '(');
    Type* type = nullptr;
    switch (parser->token)
    {
    case ';':
        node->first = &Empty_1423CAF48;
        break;
    case 0x11b:
        if (parser->strict)
            Error_141068FB0(parser, RequiresType_1415B70A0);
        parser->typed = false;
        // Fall through to parse a declaration with the default type.
    case 0x16c:
        parser->token = NextToken_14108B7B0(parser->lexer);
        node->first = ParseDecl_141074B70(parser, *reinterpret_cast<Type**>(parser->vm->shared + 0x4008));
        break;
    case 0x102:
    case 0x167: case 0x168: case 0x169: case 0x16a: case 0x16b:
    case 0x16d: case 0x16e: case 0x16f: case 0x170: case 0x176:
    {
        Record records[64];
        Record* cursor = records;
        int available = 64;
        type = ReadType_14106C9A0(parser, &cursor, &available, 0, false, true, false);
        if (type)
        {
            type = Resolve_140B351F0(parser->vm->shared, type);
            if (type && (type->kind || type->tag))
            {
                node->first = ParseDecl_141074B70(parser, type);
                break;
            }
        }
    }
    // Fall through if the token did not resolve to a type.
    default:
        node->first = ParseScoped_141070F60(parser);
    }

    Expect(parser, ';');
    if (parser->token == ';')
    {
        node->type = 0x27;
        node->second = &Empty_1423CAF48;
    }
    else
        node->second = ParseWith_141070BD0(parser, ParseExpression_141070DE0);
    Expect(parser, ';');
    node->third = parser->token == ')' ? &Empty_1423CAF48 : ParseWith_141070BD0(parser, ParseScoped_141070F60);
    Expect(parser, ')');
    EnterScope_1410884A0(parser->arena);
    node->fourth = Statement_14106FC50(parser);
    LeaveScope(parser->arena);
    LeaveScope(parser->arena);
    return node;
}
