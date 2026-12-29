// Source Engine tier1: Evaluate implementation.
#include <string.h>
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
extern "C" bool DefaultSymbol_140471D40(const char*);
extern "C" void DefaultError_1401B3280(const char*);
extern "C" bool MakeExpression_1404721B0(Evaluator*, Node*&);
extern "C" bool SimplifyNode_140472330(Evaluator*, Node*&);
extern "C" void FreeTree_140471E20(Evaluator*, Node*&);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void ClearTree(Evaluator* e, Node*& tree)
{
    if (tree)
    {
        FreeTree_140471E20(e, tree->left);
        FreeTree_140471E20(e, tree->right);
        Delete_14117FCF0(tree, sizeof(Node));
        tree = nullptr;
    }
}
}
using namespace Expression;

// @decomp va=0x1404723d0 symbol=Evaluate_1404723D0 status=cleaned name=Evaluate subsys=engine_core
extern "C" DECOMP_NOINLINE bool Evaluate_1404723D0(Evaluator* e, bool& result,
    const char* input, bool (*getSymbol)(const char*))
{
    char text[512];
    if (*input == '[')
    {
        ptrdiff_t length = strlen(input);
        Copy_1411BD6D0(text, input + 1, length);
        if (length > 0)
            text[length - 1] = 0;
        if (text[length - 2] == ']')
            text[length - 2] = 0;
        input = text;
    }
    e->expression = input;
    e->getSymbol = getSymbol ? getSymbol : DefaultSymbol_140471D40;
    e->syntaxError = DefaultError_1401B3280;
    e->root = nullptr;
    e->position = 0;
    e->token = 0;
    if (*input == ' ')
        while (input[++e->position] == ' ') {}
    e->token = e->expression[e->position++];
    bool valid = MakeExpression_1404721B0(e, e->root);
    if (valid)
        result = SimplifyNode_140472330(e, e->root);
    ClearTree(e, e->root);
    e->root = nullptr;
    return valid;
}
