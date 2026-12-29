// Source Engine codecs/miles script compiler: collapses associative operator AST nodes.
#include "tier0/platform.h"


namespace
{
struct Parser { u8 reserved[8]; void* arena; };
struct Node
{
    int kind, location, count;
    u8 pad[28];
    int op, mode;
    Node* children[1];
};
extern "C" Node* NewNode_141087610(void*, int, int);
extern "C" __declspec(noreturn) void Error_141068FD0(Parser*, Node*, const char*, ...);
extern "C" const char TooDeep_1415B7DA0[], TooMany_1415B7D80[];
}

// @decomp va=0x141079bb0 symbol=Miles_CollapseAssociativeOp_141079BB0 status=cleaned name=SQCompiler::CollapseAssociativeOpNode subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_CollapseAssociativeOp_141079BB0(Parser* parser, Node* node)
{
    bool nested = false;
    int child = 0;
    if (child < node->count)
    {
        Node** cursor = node->children;
        do
        {
            Node* item = *cursor;
            if (item->kind == node->kind && item->op == node->op)
            {
                nested = true;
                break;
            }
            ++child;
            ++cursor;
        } while (child < node->count);
    }
    if (!nested)
        return node;

    int count = 0;
    Node* pending[32];
    Node* terms[32];
    int top = 0;
    pending[top++] = node;
    while (top > 0)
    {
        Node* item = pending[--top];
        if (item->kind == node->kind && item->op == node->op && item->mode == node->mode)
        {
            for (int i = item->count - 1; i >= 0; --i)
            {
                if (top >= 32)
                    Error_141068FD0(parser, node, TooDeep_1415B7DA0, node->op);
                pending[top++] = item->children[i];
            }
        }
        else
        {
            if (count >= 32)
                Error_141068FD0(parser, node, TooMany_1415B7D80, node->op);
            terms[count++] = item;
        }
    }
    Node* result = NewNode_141087610(parser->arena, node->kind, count);
    result->op = node->op;
    result->mode = node->mode;
    result->location = node->location;
    for (int i = 0; i < count; ++i)
        result->children[i] = terms[i];
    return result;
}
