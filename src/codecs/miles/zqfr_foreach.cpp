// Parse a foreach statement with an optional index variable.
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
    int type;
    u8 reserved[36];
    int indexSlot, op;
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

extern "C" Node* Statement_14106FC50(Parser*);
struct Type { int kind, pad, tag; };
struct Record { u8 bytes[16]; };
extern "C" Type* ReadType_14106C9A0(Parser*, Record**, int*, int, bool, bool, bool);
extern "C" Type* Resolve_140B351F0(void*, Type*);
extern "C" void EnterScope_1410884A0(void*);
struct Name { u64 tag, object; };
struct Identifier { Name name; union { struct { int line, column; }; double position; }; };
extern "C" Name* Intern_141086AA0(void*, Name*, const char*, int);
extern "C" const char ExpectedName_1415B6830[];
extern "C" int AddLocal_141088040(void*, Identifier*, Type*, bool);

static FORCEINLINE Type* ParseType(Parser* parser, Record* records, Record*& cursor, int& available)
{
    cursor = records;
    available = 64;
    Type* type = ReadType_14106C9A0(parser, &cursor, &available, 0, false, false, false);
    if (!type)
        return nullptr;
    return Resolve_140B351F0(parser->vm->shared, type);
}

static FORCEINLINE void RequireName(Parser* parser)
{
    if (parser->token != 0x102 && parser->token != 0x136)
    {
        char actual[128];
        Error_141068FB0(parser, ExpectedName_1415B6830, CurrentName_141069130(parser, actual));
    }
}

static FORCEINLINE void LeaveScope(u8* arena)
{
    int index = (*reinterpret_cast<int*>(arena + 0x1904))--;
    *reinterpret_cast<int*>(arena + 0x1800) = reinterpret_cast<int*>(arena + 0x1800)[index];
    *reinterpret_cast<int*>(arena + 0x3e10) = reinterpret_cast<int*>(arena + 0x1880)[index];
}
}

// @decomp va=0x141075400 symbol=Miles_ParseForeach_141075400 status=cleaned name=Miles_ParseForeach subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseForeach_141075400(Parser* parser)
{
    Node* node = NewNode_141087610(parser->arena, 0x25, 2);
    parser->token = NextToken_14108B7B0(parser->lexer);
    EnterScope_1410884A0(parser->arena);
    Expect(parser, '(');

    Record records[2][64];
    Record* cursor;
    int available;
    Type* valueType = ParseType(parser, records[0], cursor, available);
    RequireName(parser);
    Identifier value, key;
    Name name;
    Name* first = Intern_141086AA0(parser->arena, &name, parser->text, -1);
    int line = parser->line;
    int column = parser->column;
    value.line = line;
    name = *first;
    value.column = column;
    value.name = name;
    parser->token = NextToken_14108B7B0(parser->lexer);

    Type* keyType;
    bool implicit;
    if (parser->token == ',')
    {
        // The first identifier becomes the index. Preserve its source location.
        __m128d copy = _mm_loadu_pd(reinterpret_cast<const double*>(&name));
        _mm_storeu_pd(reinterpret_cast<double*>(&key.name), copy);
        keyType = valueType;
        copy = _mm_move_sd(_mm_setzero_pd(), _mm_load_sd(&value.position));
        _mm_store_sd(&key.position, copy);
        parser->token = NextToken_14108B7B0(parser->lexer);
        valueType = ParseType(parser, records[1], cursor, available);
        RequireName(parser);
        value.name = *Intern_141086AA0(parser->arena, &name, parser->text, -1);
        value.line = parser->line;
        value.column = parser->column;
        parser->token = NextToken_14108B7B0(parser->lexer);
        implicit = false;
    }
    else
    {
        keyType = nullptr;
        Name* index = Intern_141086AA0(parser->arena, &name, "@INDEX@", -1);
        key.line = line;
        key.column = column;
        key.name = *index;
        implicit = true;
    }
    Expect(parser, 0x118);
    node->first = ParseExpression_141070DE0(parser);
    Expect(parser, ')');
    node->indexSlot = AddLocal_141088040(parser->arena, &key, keyType, implicit);
    AddLocal_141088040(parser->arena, &value, valueType, false);
    key.name = *Intern_141086AA0(parser->arena, &name, "@ITERATOR@", -1);
    key.line = value.line;
    key.column = value.column;
    AddLocal_141088040(parser->arena, &key, *reinterpret_cast<Type**>(parser->vm->shared + 0x4008), true);
    EnterScope_1410884A0(parser->arena);
    node->second = Statement_14106FC50(parser);
    LeaveScope(parser->arena);
    LeaveScope(parser->arena);
    return node;
}
