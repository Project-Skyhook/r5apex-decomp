// Source Engine codecs/miles script compiler: parses product, logical AND, and logical OR expressions.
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
extern "C" Node* ParseUnary_141071920(Parser*);
extern "C" Node* ParseOr_1410711A0(Parser*);
static FORCEINLINE Node* OperatorNode(Parser* parser, int kind)
{
    Node* node = NewNode_141087610(parser->arena, 3, 2);
    node->kind = kind;
    node->op = 0;
    return node;
}
}
using namespace Expressions;

// @decomp va=0x141071840 symbol=ParseProduct_141071840 status=cleaned name=ParseProduct subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* ParseProduct_141071840(Parser* parser)
{
    Node* left = ParseUnary_141071920(parser);
    for (;;)
    {
        Node* node;
        switch (parser->token)
        {
        case '*':
            node = OperatorNode(parser, 69);
            node->left = left;
            parser->token = NextToken_14108B7B0(parser->lexer);
            node->right = ParseUnary_141071920(parser);
            node->op = 0;
            left = node;
            break;
        case '/':
            node = OperatorNode(parser, 70);
            node->left = left;
            parser->token = NextToken_14108B7B0(parser->lexer);
            node->right = ParseUnary_141071920(parser);
            node->op = 0;
            left = node;
            break;
        case '%':
            node = OperatorNode(parser, 71);
            node->left = left;
            parser->token = NextToken_14108B7B0(parser->lexer);
            node->right = ParseUnary_141071920(parser);
            node->op = 0;
            left = node;
            break;
        default: return left;
        }
    }
}

// @decomp va=0x1410710a0 symbol=ParseLogicalAnd_1410710A0 status=cleaned name=ParseLogicalAnd subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* ParseLogicalAnd_1410710A0(Parser* parser)
{
    Node* left = ParseOr_1410711A0(parser);
    for (;;)
    {
        Node* node;
        switch (parser->token)
        {
        case 0x118:
            node = OperatorNode(parser, 44);
            node->left = left;
            parser->token = NextToken_14108B7B0(parser->lexer);
            node->right = ParseOr_1410711A0(parser);
            node->op = 0;
            left = node;
            break;
        case 0x137:
            node = OperatorNode(parser, 45);
            node->left = left;
            parser->token = NextToken_14108B7B0(parser->lexer);
            node->right = ParseOr_1410711A0(parser);
            node->op = 0;
            left = node;
            break;
        case 0x10e:
        {
            Node* old = left;
            left = NewNode_141087610(parser->arena, 31, 2);
            left->left = old;
            parser->token = NextToken_14108B7B0(parser->lexer);
            left->right = ParseLogicalAnd_1410710A0(parser);
            break;
        }
        default: return left;
        }
    }
}

// @decomp va=0x141071010 symbol=ParseLogicalOr_141071010 status=cleaned name=ParseLogicalOr subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* ParseLogicalOr_141071010(Parser* parser)
{
    Node* left = ParseLogicalAnd_1410710A0(parser);
    while (parser->token == 0x10f)
    {
        Node* old = left;
        left = NewNode_141087610(parser->arena, 32, 2);
        left->left = old;
        parser->token = NextToken_14108B7B0(parser->lexer);
        left->right = ParseLogicalOr_141071010(parser);
    }
    return left;
}
