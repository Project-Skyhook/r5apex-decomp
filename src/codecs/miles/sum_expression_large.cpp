// Source Engine vscript (codecs/miles): Miles_ParseSum implementation.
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
extern "C" Node* Product_141071840(Parser*);

static FORCEINLINE Node* NewOperator(Parser* parser, int kind)
{
    Node* node = NewNode_141087610(parser->arena, 3, 2);
    node->kind = kind;
    node->op = 0;
    return node;
}
}

// @decomp va=0x141071790 symbol=Miles_ParseSum_141071790 status=cleaned name=Miles_ParseSum subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseSum_141071790(Parser* parser)
{
    Node* left = Product_141071840(parser);
    for (;;)
    {
        Node* node;
        switch (parser->token)
        {
        case '+':
            node = NewOperator(parser, 0x43);
            node->first = left;
            parser->token = NextToken_14108B7B0(parser->lexer);
            break;
        case '-':
            node = NewOperator(parser, 0x44);
            node->first = left;
            parser->token = NextToken_14108B7B0(parser->lexer);
            break;
        default:
            return left;
        }
        node->second = Product_141071840(parser);
        node->op = 0;
        left = node;
    }
}
