// Source Engine vscript (codecs/miles): ParseShift implementation.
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
extern "C" Node* ParseProduct_141071840(Parser*);
extern "C" Node* ParseSum_141071790(Parser*);
static FORCEINLINE Node* OperatorNode(Parser* parser, int kind)
{
    Node* node = NewNode_141087610(parser->arena, 3, 2);
    node->kind = kind;
    node->op = 0;
    return node;
}
}
using namespace Expressions;


// @decomp va=0x141071650 symbol=ParseShift_141071650 status=cleaned name=ParseShift subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* ParseShift_141071650(Parser* parser)
{
    Node* left = ParseSum_141071790(parser);
    for (;;)
    {
        Node* node;
        switch (parser->token)
        {
        case 0x128:
            node = OperatorNode(parser, 19);
            node->left = left;
            parser->token = NextToken_14108B7B0(parser->lexer);
            node->right = ParseSum_141071790(parser);
            node->op = 4;
            left = node;
            break;
        case 0x129:
            node = OperatorNode(parser, 19);
            node->left = left;
            parser->token = NextToken_14108B7B0(parser->lexer);
            node->right = ParseSum_141071790(parser);
            node->op = 5;
            left = node;
            break;
        case 0x132:
            node = OperatorNode(parser, 19);
            node->left = left;
            parser->token = NextToken_14108B7B0(parser->lexer);
            node->right = ParseSum_141071790(parser);
            node->op = 6;
            left = node;
            break;
        default: return left;
        }
    }
}
