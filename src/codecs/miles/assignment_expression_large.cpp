// Source Engine vscript (codecs/miles): Miles_ParseAssignment implementation.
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
}

// @decomp va=0x141070d00 symbol=Miles_ParseAssignment_141070D00 status=cleaned name=Miles_ParseAssignment subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseAssignment_141070D00(Parser* parser, Node* left, bool wrap)
{
    Node* node;
    switch (parser->token)
    {
    case 0x119:
        node = NewNode_141087610(parser->arena, 0x1c, 2);
        break;
    case '=':
        node = NewNode_141087610(parser->arena, 0x1b, 2);
        break;
    case 0x121:
    case 0x122:
    case 0x13d:
    case 0x13e:
    case 0x13f:
        node = NewNode_141087610(parser->arena, 0x1d, 2);
        node->kind = parser->token;
        break;
    default:
        return left;
    }
    parser->token = NextToken_14108B7B0(parser->lexer);
    node->first = left;
    node->second = ParseExpression_141070DE0(parser);
    if (wrap)
    {
        Node* assignment = node;
        node = NewNode_141087610(parser->arena, 0x31, 1);
        node->first = assignment;
    }
    return node;
}
