// Source Engine codecs/miles script compiler: parses relational comparison expressions.
#include <intrin.h>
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

extern "C" Node* Shift_141071650(Parser*);

static FORCEINLINE Node* NewOperator(Parser* parser, int kind)
{
    Node* node = NewNode_141087610(parser->arena, 3, 2);
    node->kind = kind;
    node->op = 0;
    return node;
}

static FORCEINLINE Node* Compare(Parser* parser, Node* left, Node* node, int op)
{
    node->first = left;
    parser->token = NextToken_14108B7B0(parser->lexer);
    node->second = Shift_141071650(parser);
    _WriteBarrier();
    node->op = op;
    return node;
}
}

// @decomp va=0x141071380 symbol=Miles_ParseComparison_141071380 status=cleaned name=Miles_ParseComparison subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseComparison_141071380(Parser* parser)
{
    Node* left = Shift_141071650(parser);
    for (;;)
    {
        Node* node;
        switch (parser->token)
        {
        case 0x108: node = NewOperator(parser, 0x10); break;
        case '>':   node = NewOperator(parser, 0x2b); break;
        case '<':   left = Compare(parser, left, NewOperator(parser, 0x2b), 3); continue;
        case 0x10b: left = Compare(parser, left, NewOperator(parser, 0x2b), 2); continue;
        case 0x10a: left = Compare(parser, left, NewOperator(parser, 0x2b), 4); continue;
        case 0x109: node = NewOperator(parser, 0x11); break;
        default: return left;
        }
        left = Compare(parser, left, node, 0);
    }
}
