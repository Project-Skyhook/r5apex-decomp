// Source Engine codecs/miles script compiler: parses bitwise AND, XOR, and OR expressions.
#include "tier0/platform.h"

namespace Expressions
{
struct Parser
{
    int state, token;
    void* arena;
    u8 reserved[16];
    byte lexer[1];
};

struct Node
{
    u8 pad[40];
    int kind, op;
    Node* left;
    Node* right;
};

extern "C" int NextToken_14108B7B0(void*);
extern "C" Node* NewNode_141087610(void*, int, int);
extern "C" Node* ParseComparison_141071380(Parser*);
}
using namespace Expressions;

// @decomp va=0x1410712e0 symbol=ParseAnd_1410712E0 status=cleaned name=ParseAnd subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* ParseAnd_1410712E0(Parser* parser)
{
    Node* left = ParseComparison_141071380(parser);
    while (parser->token == '&')
    {
        Node* node = NewNode_141087610(parser->arena, 3, 2);
        node->kind = 19;
        node->op = 0;
        node->left = left;
        parser->token = NextToken_14108B7B0(parser->lexer);
        node->right = ParseComparison_141071380(parser);
        node->op = 0;
        left = node;
    }
    return left;
}

// @decomp va=0x141071240 symbol=ParseXor_141071240 status=cleaned name=ParseXor subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* ParseXor_141071240(Parser* parser)
{
    Node* left = ParseAnd_1410712E0(parser);
    while (parser->token == '^')
    {
        Node* node = NewNode_141087610(parser->arena, 3, 2);
        node->kind = 19;
        node->op = 0;
        node->left = left;
        parser->token = NextToken_14108B7B0(parser->lexer);
        node->right = ParseAnd_1410712E0(parser);
        node->op = 3;
        left = node;
    }
    return left;
}

// @decomp va=0x1410711a0 symbol=ParseOr_1410711A0 status=cleaned name=ParseOr subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* ParseOr_1410711A0(Parser* parser)
{
    Node* left = ParseXor_141071240(parser);
    while (parser->token == '|')
    {
        Node* node = NewNode_141087610(parser->arena, 3, 2);
        node->kind = 19;
        node->op = 0;
        node->left = left;
        parser->token = NextToken_14108B7B0(parser->lexer);
        node->right = ParseXor_141071240(parser);
        node->op = 2;
        left = node;
    }
    return left;
}
