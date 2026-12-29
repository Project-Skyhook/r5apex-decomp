// Source Engine codecs/miles script compiler: parses top-level expressions.
#include <new>
#include <intrin.h>
#include "tier0/platform.h"


namespace
{
struct Parser
{
    int state, token;
    void* arena;
    u8 reserved[16];
    u8 lexer[0x230];
    unsigned allocator;
    int* scopes;
    unsigned depth;
    unsigned capacity;
    u8 reserved2[0x125];
    bool allowAssignment;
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
extern "C" Node* ParseConditional_141071010(Parser*);
extern "C" Node* ParseAssignment_141070D00(Parser*, Node*, bool);
extern "C" int* Resize_14108D990(int*, unsigned, unsigned, unsigned);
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

// @decomp va=0x141070de0 symbol=Miles_ParseExpression_141070DE0 status=cleaned name=Miles_ParseExpression subsys=audio_and_miles
extern "C" __declspec(noinline) Node* Miles_ParseExpression_141070DE0(Parser* parser)
{
    if (parser->capacity <= parser->depth)
    {
        unsigned capacity = parser->depth * 2 ? parser->depth * 2 : 4;
        parser->scopes = Resize_14108D990(parser->scopes, parser->capacity * 4,
                                         capacity * 4, parser->allocator);
        parser->capacity = capacity;
    }
    unsigned index;
    _addcarry_u32(0, parser->depth, 0, &index);
    int* scopes;
    _addcarry_u64(0, u64(parser->scopes), 0, (u64*)&scopes);
    ++parser->depth;
    scopes[index] = 0;
    Node* node = ParseConditional_141071010(parser);
    switch (parser->token)
    {
    case 0x119:
    case '=':
    case 0x121:
    case 0x122:
    case 0x13d:
    case 0x13e:
    case 0x13f:
        if (parser->allowAssignment)
            node = ParseAssignment_141070D00(parser, node, true);
        break;
    case '?':
    {
        Node* test = node;
        node = NewNode_141087610(parser->arena, 0x1e, 3);
        node->first = test;
        parser->token = NextToken_14108B7B0(parser->lexer);
        node->second = Miles_ParseExpression_141070DE0(parser);
        Expect(parser, ':');
        node->third = Miles_ParseExpression_141070DE0(parser);
        break;
    }
    }
    --parser->depth;
    return node;
}
