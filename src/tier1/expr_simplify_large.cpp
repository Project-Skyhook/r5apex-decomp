// Source Engine tier1: SimplifyNode implementation.
#include "tier0/platform.h"

namespace Expression
{
enum Kind { Conditional, Not, Constant };

struct Node
{
    Node* left;
    Node* right;
    Kind kind;
    union { char op; bool value; };
};

struct Evaluator
{
    Node* root;
    char token;
    const char* expression;
    int position;
    char identifier[128];
    bool (*getSymbol)(const char*);
    void (*syntaxError)(const char*);

    FORCEINLINE void NextToken()
    {
        while (expression[position] == ' ')
            ++position;
        token = expression[position++];
    }
};
}
using namespace Expression;

// @decomp va=0x140472330 symbol=SimplifyNode_140472330 status=cleaned name=SimplifyNode subsys=engine_core
extern "C" DECOMP_NOINLINE bool SimplifyNode_140472330(Evaluator* e, Node*& tree)
{
    if (!tree)
        return false;
    bool left = SimplifyNode_140472330(e, tree->left);
    bool right = SimplifyNode_140472330(e, tree->right);
    switch (tree->kind)
    {
    case Not:
        tree->value = !right;
        break;
    case Conditional:
        if (tree->op == '&')
            tree->value = left && right;
        else
            tree->value = left || right;
        break;
    default:
        break;
    }
    tree->kind = Constant;
    return tree->value;
}
