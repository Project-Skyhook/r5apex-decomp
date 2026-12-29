// @decomp-flags /fp:precise
// Source Engine codecs/miles script compiler: parses compile-time static assertion statements.
#include "tier0/platform.h"


namespace
{
struct Parser
{
    int state, token;
    u8* arena;
    u8 reserved[16];
    u8 lexer[0x370];
    void* vm;
};
struct Type { int kind; u32 pad; u32 tag; };
struct Value
{
    u64 tag;
    union { int integer; float number; const char* string; };
};
struct Node
{
    int type;
    u8 reserved[12];
    Type* descriptor;
    Value value;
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

static FORCEINLINE bool CanFail(Type* type)
{
    if (type->kind)
        return type->kind == 4 || type->kind == 5;
    if (!type->tag || type->tag == 0x0a400000)
        return true;
    return u8(type->tag >> 24) & 1;
}

extern "C" Node Empty_1423CAF48;
extern "C" Node* Evaluate_1410799D0(Parser*, Node*, Node*);
extern "C" Node* FindError_141076760(Parser*, Node*);
extern "C" const char* TypeName_140B2D120(Type*);
extern "C" void Init_140B1D1A0(Value*);
extern "C" void Stringify_14109AED0(void*, Value*, Value*);
extern "C" __declspec(noreturn) void NodeError_141068FD0(Parser*, Node*, const char*, ...);
extern "C" const char ExpectedConstant_1415B76F8[];
extern "C" const char AlwaysTrue_1415B7920[];
extern "C" const char FailedWithText_1415B7900[];
extern "C" const char InvalidMessage_1415B7730[];
extern "C" const char Failed_1415B7718[];
}

// @decomp va=0x141076510 symbol=Miles_ParseStaticAssert_141076510 status=cleaned name=Miles_ParseStaticAssert subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ParseStaticAssert_141076510(Parser* parser)
{
    parser->token = NextToken_14108B7B0(parser->lexer);
    Expect(parser, '(');
    *reinterpret_cast<u8*>(parser) = 0;
    Node* condition = ParseExpression_141070DE0(parser);
    condition = Evaluate_1410799D0(parser, condition, &Empty_1423CAF48);
    if (condition->type != 5)
    {
        Node* location = FindError_141076760(parser, condition);
        if (!location)
            location = condition;
        NodeError_141068FD0(parser, location, ExpectedConstant_1415B76F8);
    }
    Type* type = condition->descriptor;
    if (!CanFail(type))
        Error_141068FB0(parser, AlwaysTrue_1415B7920, TypeName_140B2D120(type));

    Node* message = nullptr;
    if (parser->token == ',')
    {
        parser->token = NextToken_14108B7B0(parser->lexer);
        message = ParseExpression_141070DE0(parser);
    }
    Expect(parser, ')');

    u32 tag = u32(condition->value.tag);
    if (tag & 0xb ? condition->value.integer != 0 :
                    tag != 0x05000004 || condition->value.number != 0.0f)
        return;

    if (message)
    {
        Node* text = Evaluate_1410799D0(parser, message, &Empty_1423CAF48);
        if (text->type == 5)
        {
            Value value;
            Init_140B1D1A0(&value);
            Stringify_14109AED0(parser->vm, &text->value, &value);
            Error_141068FB0(parser, FailedWithText_1415B7900, value.string + 0x40);
        }
        Error_141068FB0(parser, InvalidMessage_1415B7730);
    }
    Error_141068FB0(parser, Failed_1415B7718);
}
